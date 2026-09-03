Texture2D FontTexture : register(t0);
SamplerState FontSampler : register(s0);

struct PS_INPUT
{
    float4 Position : SV_POSITION;
    float2 UV       : TEXCOORD0;
};

float4 mainPS(PS_INPUT input) : SV_TARGET
{
    return FontTexture.Sample(FontSampler, input.UV);
}