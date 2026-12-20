#pragma once
#include "Maths.hpp"
#include "Terrain.hpp"
#include "Window.hpp"

class Camera
{
public:
    void load()
    {
        forward = Vec3(sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch));
        right   = Cross(worldUp, forward).normalize();
    }
    
    void update(float dt, Window& window)
    {
        if (window.keys[VK_LEFT])  yaw   -= turnSpeed * dt;
        if (window.keys[VK_RIGHT]) yaw   += turnSpeed * dt;
        if (window.keys[VK_UP])    pitch += turnSpeed * dt;
        if (window.keys[VK_DOWN])  pitch -= turnSpeed * dt;
        pitch = max(-1.5f, min(1.5f, pitch));   // don't look straight up/down

        // Direction vectors from the angles
        forward = Vec3(sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch));
        right   = Cross(worldUp, forward).normalize();

        // Move with WASD + Q/E
        float speed = moveSpeed * dt;
        if (window.keys[VK_SHIFT]) speed *= 3.0f;  
        if (window.keys['W']) camPos += forward * speed;
        if (window.keys['S']) camPos -= forward * speed;
        if (window.keys['D']) camPos += right * speed;
        if (window.keys['A']) camPos -= right * speed;
        if (window.keys['E']) camPos += worldUp * speed;
        if (window.keys['Q']) camPos -= worldUp * speed;
        
        camPos.y = terrainHeight(camPos.x, camPos.z) + 3.0f;
    }
    
    Matrix getLookAtMatrix()
    {
        Matrix lookAt;
        lookAt = Matrix::lookAt(camPos, camPos + forward, worldUp);
        return lookAt;
    }
    Vec3 getPlayerPosition() const {return camPos;}
    
private:
    Vec3 camPos = Vec3(0.0f, 3.0f, -12.0f);
    float yaw = 0.0f;
    float pitch = 0.0f;
    const float moveSpeed = 5.0f;
    const float turnSpeed = 1.5f; 
    
    Vec3 forward;
    Vec3 right;
    Vec3 worldUp = Vec3(0.0f, 1.0f, 0.0f);
};
