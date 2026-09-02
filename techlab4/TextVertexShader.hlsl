struct VS_INPUT
{
    float3 Position : POSITION;
    float2 UV       : TEXCOORD0;
};

struct VS_OUTPUT
{
    float4 Position : SV_POSITION;
    float2 UV       : TEXCOORD0;
};
////////////////////////////////
cbuffer projection : register(b0)
{/////////////////////////////////////////
    float4x4 Projection;
};

VS_OUTPUT mainVS(VS_INPUT input)
{        

    VS_OUTPUT output;

    output.Position = float4(input.Position, 1.0f);
    output.Position = mul(output.Position, Projection);
    output.UV = input.UV;

    return output;
}
