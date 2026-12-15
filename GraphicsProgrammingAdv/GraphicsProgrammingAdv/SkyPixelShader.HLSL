

struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Normal : NORMAL;
};

float4 PS(PS_INPUT input) : SV_Target0
{
    float4 output;
    output = float4(normalize(input.Normal) * 0.5 + 0.5, 1.0);// so each cube face get its own colour.
    return output;
}

