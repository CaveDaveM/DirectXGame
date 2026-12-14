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
        cb.init(core, sizeof(SkyCB),1,1);
    }
    
    void free()
    {
        cube.free();
    }
};