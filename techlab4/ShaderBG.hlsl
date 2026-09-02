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
    
    float screenAspect = 1600.0f / 900.0f;
    float textureAspect = 1920.0f / 900.0f;

    float scale = screenAspect / textureAspect;

    input.uv.x = (input.uv.x - 0.5f) * scale + 0.5f;
    
    
    float4 texColor = tex.Sample(texSampler, input.uv);

    
    
    return texColor;
}