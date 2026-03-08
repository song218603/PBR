TextureCube t0 : register(t0);                  //HDRCubeMapTexture
SamplerState samplerStateLC : register(s0);     //linear clamp

struct PSInput
{
    float4 position : SV_POSITION;
    float4 texcoord : TEXCOORD0;
    float4 normal : NORMAL;
};

static const float PI = 3.141592;

float4 main(PSInput inPSInput) : SV_TARGET
{
    float3 N = normalize(inPSInput.texcoord.xyz);   //Z
    float3 Y = float3(0.0, 1.0, 0.0);
    float3 X = normalize(cross(Y, N));
    Y = normalize(cross(N, X));

    float3 precomputedLightColor = float3(0.0f, 0.0f, 0.0f);
    float sampleCount = 0.0f;
    //2 PI -> phi
    float phiStep = 2 * PI / 1000.0;
    float thetaStep = 0.5 * PI / 250.0;
    for(float phi = 0.0; phi < 2.0 * PI; phi += phiStep)
    {
        for(float theta = 0.0f; theta < 0.5 * PI; theta += thetaStep)
        {
            float3 localL = float3(sin(theta) * cos(phi), sin(theta) * sin(phi), cos(theta));
            float3 L = localL.x * X + localL.y * Y + localL.z * N;
            precomputedLightColor += t0.Sample(samplerStateLC, L).rgb * cos(theta) * sin(theta);
            sampleCount++;
        }
    }
    precomputedLightColor = PI * precomputedLightColor / sampleCount;
    return float4(precomputedLightColor, 1.0f);
}