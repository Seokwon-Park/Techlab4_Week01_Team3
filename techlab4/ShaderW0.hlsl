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
    float3 Offset;
    float Scale;
    float3 Rotation;
    float Padding;
}

cbuffer projection : register(b1)
{
    float4x4 Projection;
};

// 회전 행렬 생성
float3x3 GetRotationMatrix(float3 rot)
{
    float cx = cos(rot.x), sx = sin(rot.x);
    float cy = cos(rot.y), sy = sin(rot.y);
    float cz = cos(rot.z), sz = sin(rot.z);

    float3x3 rotX =
    {
        1,0, 0,
        0, cx, -sx,
        0, sx, cx
    };
    
    float3x3 rotY =
    {
        cy, 0, sy,
        0, 1, 0,
        -sy, 0, cy
    };

    float3x3 rotZ =
    {
        cz, -sz, 0,
        sz, cz, 0,
        0, 0,1
    };

    return mul(rotZ, mul(rotY, rotX));
}

PS_INPUT mainVS(VS_INPUT input)
{
    PS_INPUT output;

    float3 pos = input.position.xyz * Scale;

    float3x3 rotMat = GetRotationMatrix(Rotation);
    pos = mul(pos, rotMat);

    pos += Offset;
    
    pos = mul(float4(pos, 1.0f), Projection).xyz;

    output.position = float4(pos, 1.0f);
    output.color = input.color;

    return output;
}

float4 mainPS(PS_INPUT input) : SV_TARGET
{
    return input.color;
}