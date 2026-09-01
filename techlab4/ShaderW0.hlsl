struct VS_INPUT
{
    float4 position : POSITION;
    float4 color : COLOR;
};

struct PS_INPUT
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
};

cbuffer constants : register(b0)
{
    float4x4 World;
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

    return output;
}

float4 mainPS(PS_INPUT input) : SV_TARGET
{
    return input.color;
}