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
};

float hashf(float2 p)
{
    p = frac(p * float2(123.34, 456.21));
    p += dot(p,p + 45.32);
    return frac(p.x * p.y);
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
    
    float height = bladeHeight * lerp(0.6,1.3,r3);
    float3 p = input.Pos * height;
    // now come the random rotation fo y
    float s;
    float c;
    sincos(r2 * 6.2831853, s, c);
    p = float3(c * p.x + s * p.z, p.y, -s * p.x + c * p.z);
    
    float3 n = input.Normal;
    n = float3(c * n.x + s * n.z, n.y, -s * n.x + c * n.z);    
    
    float3 worldPos = float3(rootXZ.x, groundHeight, rootXZ.y) + p;
    
    PS_INPUT output;

    output.Pos = mul(float4(worldPos, 1.0), VP);
    output.Normal = n;
    output.TexCoords = input.TexCoords;
    return output;
};