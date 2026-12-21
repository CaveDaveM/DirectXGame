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

enum class sunCycle
{
    Day,
    Night,
};

class Light
{
public:
    CBuffer cb;
    LightCB data;
    // sun position related stuff
    float elevation = 1.107f;
    //float azimuth = 0.927f;
    float sunAngle = 0.5f;
    float tiltAngle = 0.4f;
    D3D12_GPU_VIRTUAL_ADDRESS address = 0;
    
    Vec3 daySunColour = {1.0f,0.95f,0.85f};
    Vec3 sunsetSunColour = {1.0f,0.46f,0.16f};
    
    float speed = 0.1f;
    sunCycle dayState = sunCycle::Day;
    
    void init(Core* core)
    {
        cb.init(core, sizeof(LightCB),2 ,1 );
    }
    
    // purely for testing light. interesting stuff 
    void update(Window& window, float dt)
    {
        if (window.keys['J']) sunAngle += speed * dt;
        if (window.keys['K']) sunAngle -= speed * dt;
        
        sunAngle += speed * dt;
        
        data.sunDir = Vec3(
            cosf(sunAngle), 
            sinf(sunAngle) * cosf(tiltAngle),
            sinf(sunAngle) * sinf(tiltAngle));
        //TODO: saturate the sun intensity.
        
        //day state for anything that needs this 
        dayState = data.sunDir.y < 0 ? sunCycle::Night : sunCycle::Day;
        
        float sunHeight = data.sunDir.y;
        data.sunIntensity = smoothstepf(-0.10f, 0.24f, sunHeight);
        data.sunColour = lerp(sunsetSunColour, daySunColour, smoothstepf(0.0f,0.3f,sunHeight));
        data.ambient = lerp(0.08f, 0.35f, data.sunIntensity);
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