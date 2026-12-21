#pragma once
#include "Light.hpp"
#include "Maths.hpp"
#include "StaticMesh.h"

struct alignas(16) FlowerCB
{
    Matrix VP;
    float fieldMin[2]; float fieldSize[2];// also field min is the start point for the flowers
    float flowerScale; float groundHeight; float baseOffset; float padding;
}; 
static_assert(sizeof(FlowerCB) == 96, "FlowerCB size mismatch");

class Flowers
{
public:

    StaticModel model;
    CBuffer cb;
    FlowerCB data;
    unsigned int flowerCount = 10;
    
    void init(Core* core, ShaderManager* shaders, TextureManager* textures,
              const std::string& modelPath, float scale)
    {
        model.load(core, modelPath,textures);
        
        shaders->load(core, "Flowers",
            "FlowerVertexShader.HLSL",
            "AlphaPixelShader.HLSL",
            VertexLayoutCache::getStaticLayout());
        
        cb.init(core, sizeof(FlowerCB), 2,1);
        
        data.flowerScale= scale;
        data.baseOffset = -model.localBounds.min.y;
        
        data.fieldMin[0]  = -25.0f;  
        data.fieldMin[1]  = -25.0f;
        data.fieldSize[0] =  100.0f;  
        data.fieldSize[1] =  100.0f;
        data.groundHeight = 0.0f;
        data.padding      = 0.0f;
    }
    
    void draw(Core* core, ShaderManager* shaders, const Matrix& vp, Light* sun)
    {
        data.VP = vp;
        shaders->apply(core, "Flowers");
        cb.beginFrame(core->frameIndex());
        D3D12_GPU_VIRTUAL_ADDRESS address = cb.push(&data, sizeof(FlowerCB));
        core->getCommandList()->SetGraphicsRootConstantBufferView(0, address);
        sun->bind(core);
        model.drawInstanced(core, shaders, flowerCount, "Flowers");
    }
};