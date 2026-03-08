TextureCube t0 : register(t0);                  //HDRCubeMapTexture
SamplerState samplerStateLC : register(s0);     //linear clamp

struct PSInput
{
    float4 position : SV_POSITION;
    float4 texcoord : TEXCOORD0;
    float4 normal : NORMAL;
};

static const float PI = 3.141592;

cbuffer xx : register(b3)
{
    float4 Parameter;
    float4 Reserved[1023];
};

float RadicalInverse_VDC(uint inIndex)
{
    inIndex = (inIndex << 16u) | (inIndex >> 16u);
    inIndex = ((inIndex & 0x55555555u) << 1u) | ((inIndex & 0xAAAAAAAAu) >> 1u);
    inIndex = ((inIndex & 0x33333333u) << 2u) | ((inIndex & 0xCCCCCCCCu) >> 2u);
    inIndex = ((inIndex & 0x0F0F0F0Fu) << 4u) | ((inIndex & 0xF0F0F0F0u) >> 4u);
    inIndex = ((inIndex & 0x00FF00FFu) << 8u) | ((inIndex & 0xFF00FF00u) >> 8u);
    return float(inIndex) * 2.3283064365386963e-10; // 0x100000000
}

float2 HammersleyPoint(uint inIndex, uint inTotalSampleCount)
{
    return float2(float(inIndex) / float(inTotalSampleCount), RadicalInverse_VDC(inIndex));
}

float3 ImportanceSampleGGX(float2 inXi, float3 inN, float inRoughness)              //NDF
{
    //Xi -> spherical coordinate
    float r4 = pow(inRoughness, 4.0);
    float phi = 2.0 * PI * inXi.x;
    float cosTheta = sqrt(max(0.0, (1.0 - inXi.y) / (1.0 + (r4 - 1.0) * inXi.y)));  //D
    float sinTheta = sqrt(max(0.0, 1.0 - cosTheta * cosTheta));
    //spherical -> cartesian
    float3 H;
    H.x = sinTheta * cos(phi);
    H.y = sinTheta * sin(phi);
    H.z = cosTheta;
    //align to N
    float3 temp = abs(inN.z) < 0.999 ? float3(0.0,0.0,1.0) : float3(1.0,0.0,0.0);
    float3 X = normalize(cross(temp, inN));
    float3 Y = normalize(cross(inN, X));

    float3 HFinal = X * H.x + Y * H.y + inN * H.z;
    return normalize(HFinal);
}

float4 main(PSInput inPSInput) : SV_TARGET
{
    float3 prefilteredColor = float3(0.0f, 0.0f, 0.0f);
    float roughness = Parameter.x;
    float3 texcoord = normalize(inPSInput.texcoord.xyz);
    float3 N = texcoord;
    float3 V = N;
    float weight = 0.0f;
    const uint sampleCount = 1000u;
    for(uint i = 0u; i < sampleCount; i++)
    {
        float2 Xi = HammersleyPoint(i, sampleCount);
        float3 H = ImportanceSampleGGX(Xi, N, roughness);
        float3 L = normalize(2.0 * dot(V, H) * H - V);                  //reflect, L -> N -> R
        
        float NDotL = max(0.0, dot(N, L));
        if(NDotL > 0.0f)
        {
            prefilteredColor += t0.Sample(samplerStateLC, L).rgb * NDotL;
            weight += NDotL;
        }
    }

    prefilteredColor = prefilteredColor / weight;
    return float4(prefilteredColor, 1.0f);
}