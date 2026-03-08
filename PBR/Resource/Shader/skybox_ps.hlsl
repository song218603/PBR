TextureCube t0 : register(t0);                  //HDRCubeMapTexture
SamplerState samplerStateLC : register(s0);     //linear clamp
struct PSInput
{
    float4 position : SV_POSITION;
    float4 texcoord : TEXCOORD0;
    float4 normal : NORMAL;
};
float4 main(PSInput inPSInput) : SV_TARGET
{
    float3 hdrColor = t0.Sample(samplerStateLC, normalize(inPSInput.texcoord.xyz)).rgb;
    return float4(hdrColor, 1.0f);
}