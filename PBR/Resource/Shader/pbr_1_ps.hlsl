struct PSInput
{
    float4 position : SV_POSITION;
    float4 texcoord : TEXCOORD0;
    float4 normal : NORMAL;
    float4 positionWS : TEXCOORD1;
    float3 tangent : TEXCOORD2;
    float3 binormal : TEXCOORD3;
};

cbuffer xx : register(b3)
{
    float4 CameraPosition;
    float4 Reserved[1023];
};

TextureCube DiffuseIrradianceCubeMap : register(t0);    //HDRCubeMapTexture
TextureCube PrefilteredColorCubeMap : register(t1);     //HDRCubeMapTexture
Texture2D BRDFLUT : register(t2);                       //HDRCubeMapTexture
Texture2D AlbedoTexture : register(t3);                 //HDRCubeMapTexture
Texture2D AOTexture : register(t4);                     //HDRCubeMapTexture
Texture2D EmissiveTexture : register(t5);               //HDRCubeMapTexture
Texture2D MetallicTexture : register(t6);               //HDRCubeMapTexture
Texture2D NormalTexture : register(t7);                 //HDRCubeMapTexture
Texture2D RoughnessTexture : register(t8);              //HDRCubeMapTexture
SamplerState samplerStateLC : register(s0);             //linear clamp
SamplerState samplerStateLR : register(s1);             //linear repeat
static const float PI = 3.141592;

float3 F(float3 inF0, float inHDotV)
{
    return inF0 + (float3(1.0f, 1.0f, 1.0f) - inF0) * pow(1 - inHDotV, 5.0);
}

float3 FresnelRoughness(float3 inF0, float inNDotV, float inRoughness)
{
    float temp = 1.0f - inRoughness;
    return inF0 + (max(float3(temp, temp, temp), inF0) - inF0) * pow(1 - inNDotV, 5.0);
}

float NDF(float3 inN, float3 inH, float inRoughness)
{
    float NDotH = max(0.0f, dot(inN, inH));
    float r4 = pow(inRoughness, 4.0);
    float A = pow(NDotH, 2.0);
    float B = r4 - 1.0f;
    float C = A * B + 1.0f;
    float D = pow(C, 2.0);
    float E = PI * D;
    return r4 / E;
}

float Geometry(float inNDotX, float inRoughness)
{
    float k = pow(inRoughness + 1.0, 2.0) / 8.0;
    return inNDotX / (inNDotX * (1 - k) + k);
}

float3 mix(float3 inStart, float3 inEnd, float inPercentage)
{
    return inStart * (float3(1.0, 1.0, 1.0) - inPercentage) + inEnd * inPercentage;
}

float3 GetNormal(PSInput inPSInput)
{
    float3 normalTS = NormalTexture.Sample(samplerStateLR, inPSInput.texcoord.xy).xyz;
    normalTS = normalize(normalTS * 2.0 - float3(1.0, 1.0, 1.0));
    float3 n = normalize(inPSInput.normal.xyz);
    float3x3 tangentToWorld=float3x3(
        inPSInput.tangent,
        inPSInput.binormal,
        n
    );
    float3 normalWS = mul(normalTS, tangentToWorld);
    return normalize(normalWS);
}

float4 main(PSInput inPSInput) : SV_TARGET
{
    float3 finalColor = float3(0.0f, 0.0f, 0.0f);
    float3 L = normalize(float3(1.0f, 1.0f, -1.0f));
    float3 N = GetNormal(inPSInput);
    float3 V = normalize(CameraPosition.xyz - inPSInput.positionWS.xyz);
    float3 H = normalize(L + V);
    float3 R = normalize(2.0 * dot(V, N) * N - V);//reflect
    float3 F0 = float3(0.04, 0.04, 0.04);
    float2 uv = inPSInput.texcoord.xy;
    float3 albedo = AlbedoTexture.Sample(samplerStateLR, uv).rgb;
    float roughness = RoughnessTexture.Sample(samplerStateLR, uv).r;
    if(roughness < 0.000001)
    {
        roughness = 0.01;
    }
    float metallic = MetallicTexture.Sample(samplerStateLR, uv).r;
    F0 = mix(F0, albedo, metallic);
    float NDotV = max(0.0f, dot(N, V));
    //diffuse + specular;
    {
        float NDotL = max(0.0f, dot(N, L));
        float HDotV = max(0.0f, dot(H, V));
        if(NDotL > 0.0f)
        {
            float3 Ks = F(F0, HDotV);
            float3 Kd = float3(1.0f, 1.0f, 1.0f) - Ks;
            Kd *= 1.0 - metallic;
            float D = NDF(N, H, roughness);
            float Gl = Geometry(NDotL, roughness);
            float Gv = Geometry(NDotV, roughness);
            float G = Gl * Gv;
            float3 diffuseColor = Kd * albedo / PI;
            float3 specularColor = (D * Ks * G) / (4 * NDotL * NDotV + 0.0001);
            finalColor += (diffuseColor + specularColor) * NDotL * float3(1.0, 1.0, 1.0) * 2.0;
        }
    }
    //ambient color
    {
        float3 Ks = FresnelRoughness(F0, NDotV, roughness);
        float3 Kd = float3(1.0, 1.0, 1.0) - Ks;
        Kd *= 1.0 - metallic;
        float3 diffuseLight = DiffuseIrradianceCubeMap.Sample(samplerStateLC, N).rgb;
        float3 ambientColor = Kd * diffuseLight * albedo;

        float2 brdf = BRDFLUT.Sample(samplerStateLC, float2(NDotV, roughness)).rg;
        float3 prefilteredColor = PrefilteredColorCubeMap.SampleLevel(samplerStateLC, R, roughness * 4.0).rgb;
        float3 ambientSpecularColor = prefilteredColor * (F0 * brdf.x + brdf.y);
        ambientColor += ambientSpecularColor;

        finalColor += ambientColor * AOTexture.Sample(samplerStateLR, uv).r;
    }
    return float4(finalColor + EmissiveTexture.Sample(samplerStateLR, uv).rgb, 1.0f);
}