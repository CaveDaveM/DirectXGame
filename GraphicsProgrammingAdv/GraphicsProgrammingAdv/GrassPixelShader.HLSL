cbuffer grassBuffer : register(b0)
{
    float4x4 VP;
    float3 lightDir; float  time;
    float2 fieldMin; float2 fieldSize;
    float2 windDir; float  windStrength; uint bladesPerRow;
    float3 baseColour; float  groundHeight;
    float3 tipColour; float  bladeHeight;
};

struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Normal : NORMAL;
    float2 TexCoords : TEXCOORD0;
};

float4 PS(PS_INPUT input) : SV_Target0
{
    // Simple colour gradient
    float3 colour = lerp(baseColour, tipColour, input.TexCoords.y);
    return float4(colour, 1.0);
};