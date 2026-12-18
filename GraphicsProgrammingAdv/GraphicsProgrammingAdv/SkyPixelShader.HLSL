
cbuffer lightBuffer : register(b0)
{
    float3 sunDir; float sunIntensity;
    float3 sunColour; float ambient;
};

struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Dir : TEXCOORD0;
};

float4 PS(PS_INPUT input) : SV_Target0
{
    static const float3 zenithColour = float3(0.04, 0.19, 0.65);
    static const float3 horizonColour = float3(0.52, 0.69, 0.84);
    static const float3 groundColour = float3(0.08, 0.07, 0.06);
    static const float3 nightColour = float3(0.005,0.01,0.03);
    
    float3 viewDir = normalize(input.Dir);
    float skyHeight = saturate(viewDir.y);
    float3 skyCol = lerp(horizonColour, zenithColour, pow(skyHeight,0.5));
    
    float dayAmount = smoothstep(-0.10,0.24,sunDir.y);
    skyCol = lerp(nightColour, skyCol, dayAmount);
    
    float groundHeight = saturate(-viewDir.y * 10);
    float3 final = lerp(skyCol, groundColour, groundHeight);
    
    static const float sunOuter = cos(radians(0.75));
    static const float sunInner = cos(radians(0.5));
    
    float cosToSun = saturate(dot(viewDir, sunDir));
    float3 disc = smoothstep(sunOuter,sunInner, cosToSun);
    float3 sun = sunColour * sunIntensity * (disc * 1.0 + pow(cosToSun,256) * 0.5 + pow(cosToSun,8) * 0.15);
    final += sun * (1- groundHeight);
    return float4(final, 1.0);
}

