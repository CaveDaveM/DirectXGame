Texture2D tex : register(t0);
SamplerState samplerLinear : register(s0);

cbuffer lightBuffer : register(b0)
{
    float3 sunDir; float sunIntensity;
    float3 sunColour; float ambient;
};

struct PS_INPUT
{
    float4 Pos       : SV_POSITION;
    float3 Normal    : NORMAL;
    float4 Tangent   : TANGENT;
    float2 TexCoords : TEXCOORD;
};

float4 PS(PS_INPUT input) : SV_Target0
{
    float4 colour = tex.Sample(samplerLinear, input.TexCoords);
    clip(colour.a - 0.5);
    
    float3 N = normalize(input.Normal);
    float ndl = saturate(dot(N,sunDir));
    float3 lighting = ambient + (1 - ambient) * sunColour * sunIntensity * ndl;
    colour.rgb *= lighting;
    
    return float4(colour.rgb, 1.0);
}