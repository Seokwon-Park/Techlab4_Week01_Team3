struct VS_INPUT
{
    float3 Position : POSITION;
    float4 Color    : COLOR0;
};

struct VS_OUTPUT
{
    float4 Position : SV_POSITION;
    float4 Color    : COLOR0;
};

cbuffer ProjectionBuffer : register(b0)
{
    float4x4 Projection;
};

VS_OUTPUT mainVS(VS_INPUT input)
{
    VS_OUTPUT output;

    output.Position =
        mul(
            float4(input.Position, 1.0f),
            Projection
        );

    output.Color = input.Color;

    return output;
}

float4 mainPS(VS_OUTPUT input) : SV_TARGET
{
    return input.Color;
}