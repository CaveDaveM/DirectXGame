#pragma once

#include <set>

#include "Core.h"
#include "Maths.hpp"
#include "Window.hpp"

struct alignas(16) LightCB
{
    Vec3 sunDir; float sunIntensity; // very cool 16 bytes 
    Vec3 sunColour; float ambient;
};
static_assert(sizeof(LightCB) == 32, "LightCB size does not match sizeof(LightCB)" );

class Light
{
public:
    CBuffer cb;
    LightCB data;
    // sun position related stuff
    float elevation = 1.107f;
    float azimuth = 0.927f;
    D3D12_GPU_VIRTUAL_ADDRESS address = 0;
    
    float speed = 0.5f;
    
    void init(Core* core)
    {
        cb.init(core, sizeof(LightCB),2 ,1 );
        data.sunColour = Vec3(1.0f, 0.95f, 0.85f);
        data.ambient = 0.35f; 
        data.sunIntensity = 1.0f;
    }
    
    // purely for testing light. interesting stuff 
    void update(Window& window, float dt)
    {
        if (window.keys['J']) azimuth += speed * dt;
        if (window.keys['K']) azimuth -= speed * dt;
        elevation = std::clamp(azimuth,-0.3f,1.5f);
        
        data.sunDir = Vec3(
            cosf(elevation) * sinf(azimuth),
            sinf(elevation),
            cosf(elevation) * cosf(azimuth));
        //TODO: saturate the sun intensity
    }
    
    void upload(Core* core)
    {
        cb.beginFrame(core->frameIndex());
        address = cb.push(&data, sizeof(LightCB));
    }
    
    void bind(Core* core)
    {
        core->getCommandList()->SetGraphicsRootConstantBufferView(1, address);
    }
};