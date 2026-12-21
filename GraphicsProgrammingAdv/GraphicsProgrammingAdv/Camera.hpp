#pragma once
#include "Collision.hpp"
#include "Maths.hpp"
#include "Terrain.hpp"
#include "Window.hpp"

// First-person walking camera: arrow keys look around, WASD moves (Shift to run),
// the eye height follows the terrain, and AABB collision stops it at obstacles.
class Camera
{
public:
    void load()
    {
        forward = Vec3(sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch));
        right   = Cross(worldUp, forward).normalize();
    }
    
    void update(float dt, Window& window, const std::vector<AABB>& colliders)
    {
        if (window.keys[VK_LEFT])  yaw   -= turnSpeed * dt;
        if (window.keys[VK_RIGHT]) yaw   += turnSpeed * dt;
        if (window.keys[VK_UP])    pitch += turnSpeed * dt;
        if (window.keys[VK_DOWN])  pitch -= turnSpeed * dt;
        pitch = max(-1.5f, min(1.5f, pitch));   // dont look straight up and down

        // Direction vectors from the angles (spherical to Cartesian, Y up);
        // right is perpendicular to both the world up and the view direction
        forward = Vec3(sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch));
        right   = Cross(worldUp, forward).normalize();

        // Move with WASD
        float speed = moveSpeed * dt;
        Vec3 move = Vec3(0.0f, 0.0f, 0.0f);
        if (window.keys[VK_SHIFT]) speed *= 3.0f;  
        if (window.keys['W']) move += forward * speed;
        if (window.keys['S']) move -= forward * speed;
        if (window.keys['D']) move += right * speed;
        if (window.keys['A']) move -= right * speed;

        // same collision method as unit 1 assignment
        // X and Z are tested separately, so if one axis is blocked the other still
        // moves, letting the player slide along obstacles instead of stopping dead
        Vec3 next = camPos;
        
        next.x += move.x;
        if (HitsAny(getBodyBox(next), colliders))
        {
            next.x = camPos.x;
        }
        
        next.z += move.z;
        if (HitsAny(getBodyBox(next), colliders))
        {
            next.z = camPos.z;
        }
        
        next.y = terrainHeight(next.x, next.z) + eyeHeight;
        camPos = next;
    }
    // Box around the player's body: from the feet up to eye level, bodyRadius wide
    AABB getBodyBox(const Vec3 eyeLevel) const
    {
        AABB bodyBox;
        bodyBox = MakeAABB(Vec3(eyeLevel.x, eyeLevel.y - eyeHeight * 0.5f, eyeLevel.z),
            Vec3(bodyRadius, eyeHeight * 0.5f, bodyRadius));
        return bodyBox;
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
    
    const float eyeHeight = 3.0f;
    const float bodyRadius = 0.4f;
    
    Vec3 forward;
    Vec3 right;
    Vec3 worldUp = Vec3(0.0f, 1.0f, 0.0f);
};
