#pragma once
#include "Maths.hpp"
#include "Mesh.hpp"

struct alignas(16) SkyCB
{
    Matrix VP;
};
 
class Skybox
{
public:
    Cube cube;
    CBuffer cb;
    SkyCB data;
    
    void init(Core* core)
    {
        cube.init(core);
        cb.init(core, sizeof(SkyCB),2,1);
    }
    
    void draw(Core* core, ShaderManager* shaders, const Matrix& p, const Matrix& v, Light* sun)
    {
        Matrix vSky = v;
        Matrix::zeroTranslation(vSky);
        
        data.VP = p * vSky;
        shaders->apply(core, "Sky");
        cb.beginFrame(core->frameIndex());
        D3D12_GPU_VIRTUAL_ADDRESS address = cb.push(&data, sizeof(SkyCB));
        core->getCommandList()->SetGraphicsRootConstantBufferView(0, address);
        sun->bind(core);
        cube.draw(core);
    }
    
    void free()
    {
        cube.free();
    }
};