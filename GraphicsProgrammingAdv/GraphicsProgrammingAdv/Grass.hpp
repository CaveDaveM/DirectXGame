#pragma once
#include "Core.h"
#include "Mesh.hpp"

struct alignas(16) GrassCB
{
    Matrix VP;
    Vec3 lightDir; float time;
    float fieldMin[2]; float fieldMax[2];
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
    
    void init(Core* core)
    {
        createBlade(core);
        cb.init(core, sizeof(GrassCB), 2, 1);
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
            float t = (float)i / rows;
            float w = baseHalfWidth * (1.0f - t);
            float z = lean * t * t;
            
            vertices.push_back(addVertex(Vec3(-w,t,z),Vec3(0,0,1), 0.0f, t));
            vertices.push_back(addVertex(Vec3(w,t,z),Vec3(0,0,1), 0.0f, t));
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
