cbuffer lightBuffer : register(b0)
{
    float3 sunDir; float sunIntensity;
    float3 sunColour; float ambient;
};

struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Normal : NORMAL;
    float2 TexCoords : TEXCOORD0;
    float Shade : TEXCOORD1;
    float3 GroundNormal : TEXCOORD2;
    float3 Albedo : COLOR0;

};

float4 PS(PS_INPUT input) : SV_Target0
{
    float tip = input.TexCoords.y;

    float3 albedo = input.Albedo;
    
    float3 N = normalize(input.Normal);
    float  ndl = abs(dot(N, sunDir));

    float3 groundNormal = normalize(input.GroundNormal);
    float groundTerm = saturate(dot(groundNormal, sunDir));
    
    float3 lighting = ambient + (1 - ambient) * sunColour * sunIntensity * lerp(ndl, groundTerm, 0.6);
    float ao = lerp(0.4, 1.0, tip);

    return float4(albedo * lighting * ao, 1.0);
};