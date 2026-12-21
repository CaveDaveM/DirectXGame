#pragma once
#include <cmath>
#include "Texture.hpp"

#include "Mesh.hpp"

// same function as the HLSL version so i can make a cool ground
//TODO: figure out how to make the player stick to the ground 
inline float terrainHeight(float x, float z)
{
    float h = 0.75f * sinf(x * 0.15f) * cosf(z * 0.15f);
    return h;
}

inline Vec3 terrainNormal(float x, float z)
{ // this function is going to be reused everywhere where the terrain is required
    const float e = 0.01f;
    float heightX = (terrainHeight(x + e, z) - terrainHeight(x - e, z)) / (2.0f * e);
    float heightZ = (terrainHeight(x, z + e) - terrainHeight(x, z - e)) / (2.0f * e);
    return Vec3(-heightX, 1.0f, -heightZ).normalize();

}

struct alignas(16) PlaneCB
{
    Matrix W;
    Matrix VP;
};


class Terrain
{
public:
    Mesh plane;
    CBuffer cb;
    PlaneCB data;
    
    void init(Core* core, float minX, float minZ, float size, int cells)
    {
        float step = size / (float)cells;
        unsigned int n = cells + 1;
        
        std::vector<STATIC_VERTEX> vertices;
        std::vector<unsigned int> indices;
        
        for (unsigned int row = 0; row < n; row++)
        {
            for (unsigned int col = 0; col < n; col++)
            {
                //moving along the start point to with min z and x
                //to create the verticies for funny plane
                float x = minX + (float)col * step;
                float z = minZ + (float)row * step;
                vertices.push_back(addVertex(Vec3(x, terrainHeight(x, z), z),
                    terrainNormal(x, z),
                    x/ 2.5f,
                    z/ 2.5f));
                
                if (row < cells && col < cells)
                {
                    unsigned int i = row * n + col;
                    indices.insert(indices.end(), { i, i + n, i + 1,   i + 1, i + n, i + n + 1 });
                }
            }
        }
        plane.init(core, vertices, indices);
        
        cb.init(core, sizeof(PlaneCB), 2, 1);
    }
    
    void draw(Core* core, ShaderManager* shaders, int GroundTexture , const Matrix& VP, const Matrix& W, Light* sun)
    {
        data.W = W;
        data.VP = VP;
        
        shaders->apply(core, "StaticModel");
        cb.beginFrame(core->frameIndex());
        
        shaders->updateTexturePS(core, "StaticModel", "tex", GroundTexture);
        D3D12_GPU_VIRTUAL_ADDRESS gpuAddress = cb.push(&data, sizeof(PlaneCB));
        core->getCommandList()->SetGraphicsRootConstantBufferView(0 , gpuAddress);
        sun->bind(core);
        plane.draw(core);
    }
    
    void free()
    {
        plane.free();
    }
};