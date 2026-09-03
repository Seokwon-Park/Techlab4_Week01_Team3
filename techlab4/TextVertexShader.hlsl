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

cbuffer projection : register(b0)
{
    float4x4 Projection;
};

cbuffer DrawParams : register(b1)
{
    float4 textColor;
    float2 offset;
    float scale;
    float pad;
};

VS_OUTPUT mainVS(VS_INPUT input)
{        

    VS_OUTPUT output;
    
    float3 worldPos = input.Position * scale;
    worldPos = worldPos + float3(offset.xy, 0);
    output.Position = mul(float4(worldPos, 1.0), Projection);

    //output.Position = float4(input.Position, 1.0f);
    //output.Position = mul(output.Position, Projection);
    
    output.UV = input.UV;

    return output;
}
