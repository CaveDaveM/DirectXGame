
cbuffer flowerBuffer : register(b0)
{
    float4x4 VP;
    float2 fieldMin;     float2 fieldSize;
    float  flowerScale;  float  groundHeight;  float baseOffset;  float padding;
};

struct VS_INPUT
{
    float3 Pos       : POSITION;
    float3 Normal    : NORMAL;
    float4 Tangent   : TANGENT;
    float2 TexCoords : TEXCOORD;
};

struct PS_INPUT
{
    float4 Pos       : SV_POSITION;
    float3 Normal    : NORMAL;
    float4 Tangent   : TANGENT;
    float2 TexCoords : TEXCOORD;
};

float hashf(float2 p)
{
    p = frac(p * float2(123.34, 456.21));
    p += dot(p, p + 45.32);
    return frac(p.x * p.y);
}

float terrainHeight(float2 terrain)
{
    float height = 0.75f * sin(terrain.x * 0.15) * cos(terrain.y * 0.15);
    return height;
}

// Ground normal by central differences: N = normalize(-dh/dx, 1, -dh/dz)
float3 terrainNormal(float2 terrain)
{
    const float e = 0.01f;
    float heightX = (terrainHeight(float2(terrain.x + e, terrain.y)) - terrainHeight(float2(terrain.x - e, terrain.y))) / (2.0f * e);
    float heightZ = (terrainHeight(float2(terrain.x, terrain.y + e)) - terrainHeight(float2(terrain.x, terrain.y - e))) / (2.0f * e);
    return normalize(float3(-heightX, 1.0f, -heightZ));
};


PS_INPUT VS(VS_INPUT input, uint id : SV_InstanceID)
{
    float r0 = hashf(float2(id, 1.0));
    float r1 = hashf(float2(id, 2.0));
    float r2 = hashf(float2(id, 3.0));

    float2 rootXZ = fieldMin + float2(r0, r1) * fieldSize;

    float scale = flowerScale * lerp(0.8, 1.2, r2);
    float3 p = (input.Pos + float3(0.0f, baseOffset, 0.0f)) * scale;

    float  groundY  = groundHeight + terrainHeight(rootXZ);
    float3 worldPos = float3(rootXZ.x, groundY, rootXZ.y) + p;

    PS_INPUT output;
    output.Pos       = mul(float4(worldPos, 1.0), VP);
    output.Normal    = terrainNormal(rootXZ);
    output.Tangent   = input.Tangent;
    output.TexCoords = input.TexCoords;
    return output;
}
