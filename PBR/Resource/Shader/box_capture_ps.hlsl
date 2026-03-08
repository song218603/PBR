Texture2D t0 : register(t0);                        //HDRITexture
SamplerState samplerStateLC : register(s0);         //linear clamp
static const float PI = 3.141592;

struct PSInput
{
    float4 position : SV_POSITION;
    float4 texcoord : TEXCOORD0;
    float4 normal : NORMAL;
};

float2 CubeMapTexcoord2HDRITexcoord(float3 inTexcoord)
{
    float arcsiny = asin(inTexcoord.y);                     //v -> -PI/2 ~ PI/2
    arcsiny /= PI;                                          //-0.5~0.5
    arcsiny += 0.5;                                         //0.0f~1.0f
    arcsiny = 1.0 - arcsiny;
    float arctanzx = atan2(inTexcoord.z, inTexcoord.x);     //-PI~PI,u
    arctanzx /= PI;                                         //-1~1
    arctanzx *= 0.5;                                        //-0.5~0.5
    arctanzx += 0.5;                                        //0.0f~1.0f;
    return float2(arctanzx, arcsiny);
}

float4 main(PSInput inPSInput) : SV_TARGET
{
    float2 uv = CubeMapTexcoord2HDRITexcoord(normalize(inPSInput.texcoord.xyz));
    float3 hdrColor = t0.Sample(samplerStateLC, uv).rgb;
    return float4(hdrColor, 1.0f);
}