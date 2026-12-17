
cbuffer grassBuffer : register(b0)
{ 
    float4x4 VP;
    float3 lightDir; float time; 
    float2 fieldMin; float2 fieldSize;
    float2 windDir; float windStrength; uint bladesPerRow;
    float3 baseColour; float groundHeight;
    float3 tipColour; float bladeHeight;
};

struct VS_INPUT
{
    float3 Pos : POSITION;
    float3 Normal : NORMAL;
    float4 Tangent : TANGENT;
    float2 TexCoords : TEXCOORD0;
};

struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Normal : NORMAL;
    float2 TexCoords : TEXCOORD0;
    float Shade : TEXCOORD1;
    float3 GroundNormal :TEXCOORD2;
    float3 Albedo : COLOR0;
};

float hashf(float2 p)
{
    p = frac(p * float2(123.34, 456.21));
    p += dot(p,p + 45.32);
    return frac(p.x * p.y);
};

float terrainHeight(float2 terrain)
{
    float height = 0.75f * sin(terrain.x * 0.15) * cos(terrain.y * 0.15);
    return height;
}
// Write about the messed up normals later.
float3 terrainNormal(float2 terrain)
{
    const float e = 0.01f;
    float heightX = (terrainHeight(float2(terrain.x + e, terrain.y)) - terrainHeight(float2(terrain.x - e, terrain.y))) / (2.0f * e);
    float heightZ = (terrainHeight(float2(terrain.x, terrain.y + e)) - terrainHeight(float2(terrain.x, terrain.y - e))) / (2.0f * e);
    return normalize(float3(-heightX, 1.0f, -heightZ));
};

PS_INPUT VS(VS_INPUT input, uint id: SV_InstanceID)
{
    float2 cell = float2(id % bladesPerRow, id / bladesPerRow);
    
    float r0 = hashf(cell);
    float r1 = hashf(cell + 17.0f);
    float r2 = hashf(cell + 32.0f);
    float r3 = hashf(cell + 53.0f);
    
    float2 uv = (cell + float2(r0,r1)) / bladesPerRow;
    float2 rootXZ = fieldMin + uv * fieldSize;
    float3 groundNormal = terrainNormal(rootXZ);
    
    float height = bladeHeight * lerp(0.6,1.3,r3);
    float3 p = input.Pos * height;
    // now come the random rotation fo y
    float rSin;
    float rCos;
    
    //rotation around y 
    sincos(r2 * 6.2831853, rSin, rCos);
    p = float3(rCos * p.x + rSin * p.z, p.y, -rSin * p.x + rCos * p.z);
    
    // same thing as y but with normals 
    float3 rNorm = input.Normal;
    rNorm = float3(rCos * rNorm.x + rSin * rNorm.z, rNorm.y, -rSin * rNorm.x + rCos * rNorm.z);    
    
    float tip = input.TexCoords.y;
    float phase   = dot(rootXZ, windDir) * 0.35 - time * 1.7;
    float gust    = sin(phase) * 0.5 + 0.5;
    float bend = (gust) * windStrength * height * tip * tip;
    p.xz += windDir * bend;
    
    float L = max(height * tip, 0.001);
    p.y -= (bend * bend) / (2.0 * L);
    p.y  = max(p.y, 0.0);
    
    float groundY = groundHeight + terrainHeight(rootXZ);
    float3 worldPos = float3(rootXZ.x, groundY, rootXZ.y) + p;
    
    PS_INPUT output;
    
    output.GroundNormal = groundNormal;
    output.Shade = lerp(0.8, 1.2, r1);
    output.Albedo = lerp(baseColour, tipColour, tip) * output.Shade;
    output.Pos = mul(float4(worldPos, 1.0), VP);
    output.Normal = rNorm;
    output.TexCoords = input.TexCoords;
    return output;
};