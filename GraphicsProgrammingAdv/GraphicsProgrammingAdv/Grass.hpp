#pragma once
#include "Core.h"
#include "Light.hpp"
#include "Mesh.hpp"
#include "Shader.hpp"

struct alignas(16) GrassCB
{
    Matrix VP;
    Vec3 lightDir; float time;
    float fieldMin[2]; float fieldSize[2];// field min is that starting size of the field
    float windDir[2]; float windStrength; unsigned int bladesPerRow;
    Vec3 baseColour; float groundHeight;
    Vec3 tipColour; float bladeHeight;
};
static_assert(sizeof(GrassCB) == 144, "GrassCB must match cbuffer grassBuffer");
// error handling type shit 

class Grass
{
public:
    Mesh blade;
    CBuffer cb;
    GrassCB data;
    
    void init(Core* core, ShaderManager* shader)
    {
        createBlade(core);
        cb.init(core, sizeof(GrassCB), 2, 1);
        data.fieldMin[0] = -25.0f;
        data.fieldMin[1] = -25.0f;
        data.fieldSize[0] =  100.0f;  
        data.fieldSize[1] =  100.0f;
        data.bladesPerRow = 700;
        data.groundHeight = 0.0f;
        data.bladeHeight = 0.6f;
        data.windDir[0] = 1.0f;
        data.windDir[1] = 0.3f;
        data.windStrength = 0.25f;
        data.baseColour = Vec3(0.02f, 0.10f, 0.01f);// two different colours to mimic real grass
        data.tipColour = Vec3(0.20f, 0.45f, 0.06f);
    }
    
    void draw(Core* core, ShaderManager* shader, const Matrix& vp, float time, Light* sun)
    {
        data.VP = vp;
        data.time = time;
        
        float len = sqrtf(data.windDir[0] * data.windDir[0] + data.windDir[1] * data.windDir[1]);
        if (len > 0.0f)
        {
            data.windDir[0] /= len;
            data.windDir[1] /= len; // normilizing wind dir and light dir
        }
        data.lightDir = data.lightDir.normalize();
        
        shader->apply(core,"Grass");
        
        cb.beginFrame(core->frameIndex());
        D3D12_GPU_VIRTUAL_ADDRESS address = cb.push(&data, sizeof(GrassCB));
        core->getCommandList()->SetGraphicsRootConstantBufferView(0, address);  
        core->getCommandList()->SetGraphicsRootConstantBufferView(1, address);
        sun->bind(core);
        blade.drawInstanced(core, data.bladesPerRow * data.bladesPerRow);
    }
    
    void free()
    {
        blade.free();
    }
private:
    void createBlade(Core* core)
    {
        const int rows = 4;
        const float baseHalfWidth = 0.06f;
        const float lean = 0.2f;
        
        std::vector<STATIC_VERTEX> vertices = {};
        for (int i = 0; i < rows; i++)
        {
            // offsets for the verticies
            float t = (float)i / rows;
            float w = baseHalfWidth * (1.0f - t);
            float z = lean * t * t;
            
            vertices.push_back(addVertex(Vec3(-w,t,z),Vec3(0,0,1), 0.0f, t));
            vertices.push_back(addVertex(Vec3(w,t,z),Vec3(0,0,1), 1.0f, t));
        }
        vertices.push_back(addVertex(Vec3(0.0f, 1.0f, lean), Vec3(0, 0, 1), 0.5f, 1.0f));
        unsigned int tip = rows * 2;
        
        std::vector<unsigned int> indices = {};
        for (int i = 0; i < rows - 1; i++) // its rows - 1 because the last row of the grass is the tip
        {
            unsigned int b = (unsigned int)i * 2;
            indices.push_back(b);
            indices.push_back(b + 2);
            indices.push_back(b + 1);
            indices.push_back(b + 1);
            indices.push_back(b + 2);
            indices.push_back(b + 3);
        }
        unsigned int last = (rows - 1) * 2;
        indices.push_back(last);
        indices.push_back(tip);
        indices.push_back(last + 1);
        
        blade.init(core, vertices, indices);
    }
};
