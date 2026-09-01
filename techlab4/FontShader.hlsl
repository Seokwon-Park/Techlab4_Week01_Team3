cbuffer projection : register(b1)
{
    float4x4 Projection;
};


struct VS_INPUT
{
    float3 position : POSITION;
    float2 uv : TEXCOORD0;
};


struct PS_INPUT
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
};


Texture2D FontTexture : register(t0);
SamplerState FontSampler : register(s0);


PS_INPUT mainVS(VS_INPUT input)
{
    PS_INPUT output;

    output.position =
        mul(
            float4(input.position, 1.0f),
            Projection
        );

    output.uv = input.uv;

    return output;
}


float4 mainPS(PS_INPUT input) : SV_TARGET
{
    return FontTexture.Sample(
        FontSampler,
        input.uv
    );
}