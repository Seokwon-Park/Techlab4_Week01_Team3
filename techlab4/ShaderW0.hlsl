struct VS_INPUT
{
    float4 position : POSITION;
    float4 color : COLOR;
    float2 uv : TEXCOORD0;
};

struct PS_INPUT
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
    float2 uv : TEXCOORD0;
};

cbuffer constants : register(b0)
{
    float4x4 World;
    float3 Color;
    float pad;
}

cbuffer projection : register(b1)
{
    float4x4 Projection;
};

PS_INPUT mainVS(VS_INPUT input)
{
    PS_INPUT output;
        
    float4 pos = mul(input.position, World);
    pos = mul(pos, Projection);

    output.position = pos;
    output.color = input.color;
    output.uv = input.uv;

    return output;
}

Texture2D tex : register(t0);
SamplerState texSampler: register(s0);

float4 mainPS(PS_INPUT input) : SV_TARGET
{
    float4 texColor = tex.Sample(texSampler, input.uv);

    return float4(Color, 1.0f) * texColor;
}