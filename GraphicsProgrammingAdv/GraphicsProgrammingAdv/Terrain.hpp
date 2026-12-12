#pragma once
#include <cmath>

#include "Mesh.hpp"

// same function as the HLSL version so i can make a cool ground
//TODO: figure out how to make the player stick to the ground 
inline float terrainHeight(float x, float y)
{
    float h = 1.5f * sinf(x * 0.15f) * cosf(y * 0.15f);
    return h;
}

inline Vec3 terrainNormal(float x, float z)
{
    const float e = 1.0f;
    float heightX = (terrainHeight(x + e, z) - terrainHeight(x - e, z)) / (2.0f * e);
    float heightZ = (terrainHeight(x, z + e) - terrainHeight(x, z - e)) / (2.0f * e);
    return Vec3(-heightX, 1.0f, -heightZ).normalize();

}

class terrain
{
public:
    Mesh plane;
    void init(Core* core, float minX, float minZ, float size, int cells, float uvTile)
    {
        const float float step = size / cells;
        const float e
    }
    
private:
};