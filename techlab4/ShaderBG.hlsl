struct VS_INPUT
{
    float4 position : POSITION;
    float2 uv : TEXCOORD0;
};

struct PS_INPUT
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
};

PS_INPUT mainVS(VS_INPUT input)
{
    PS_INPUT output;
        
    output.position = input.position;
    output.uv = input.uv;

    return output;
}

Texture2D tex : register(t0);
SamplerState texSampler : register(s0);

float4 mainPS(PS_INPUT input) : SV_TARGET
{
    float4 texColor = tex.Sample(texSampler, input.uv);

    return texColor;
}