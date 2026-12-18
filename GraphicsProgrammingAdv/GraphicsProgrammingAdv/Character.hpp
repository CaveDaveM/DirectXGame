#pragma once
#include <numbers>
#include <random>

#include "AnimatedModel.hpp"
#include "Terrain.hpp"

enum class cState
{
    Roam,
    Wait,
    Rawr,
};

class Character
{
public:
    AnimatedModel* character = NULL;
    AnimationInstance animInstance;
    Vec3 currentLocation;
    Vec3 targetLocation;
    float yaw = 0.0f;
    float targetYaw = 0.0f;
    float turnSpeed = 8.0f;
    
    float moveCooldown = 5.0f;
    float timePassed = 0.0f;
    float moveSpeed = 7.5f;
    
    std::mt19937 gen;
    cState characterState = cState::Wait;
    
    void loadCharacter(AnimatedModel* newCharacter)
    {
        character = newCharacter;
        
        currentLocation = getNewLocation();
        targetLocation = getNewLocation();
        
        animInstance.animation = &character->animation;
        animInstance.t = 0.0f;
        animInstance.currentAnimation = "";
        
        std::random_device rd;
        gen = std::mt19937(rd()); 
    }
    
    void loadCharacter(AnimatedModel* newCharacter, Vec3 startLocation)
    {
        character = newCharacter;
        
        currentLocation.x = startLocation.x;
        currentLocation.z = startLocation.z;
        currentLocation.y = terrainHeight(startLocation.x,startLocation.z);
        targetLocation = getNewLocation();
        
        animInstance.animation = &character->animation;
        animInstance.t = 0.0f;
        animInstance.currentAnimation = "";
        
        std::random_device rd;
        gen = std::mt19937(rd()); 
    }
    
    Vec3 getNewLocation()
    {
        float mapSize[2] = {-25.0f, 75.0f};
        
        float newX, newZ;
        std::uniform_real_distribution<float> distr(mapSize[0], mapSize[1]);

        float X = distr(gen);
        float Z = distr(gen);
        
        Vec3 newLocation;
        newLocation.x = X;
        newLocation.z = Z;
        newLocation.y = terrainHeight(X,Z);
        return newLocation;       
    }
    
    void smoothTurnToTarget(float dt)
    {
        const float PI = 3.14159265358979323846f;
        
        float diff = targetYaw - yaw;
        // determines the shortest turn path,
        // what we covered in seminar
        while (diff > PI) diff -= 2.0f * PI;
        while (diff < -PI) diff += 2.0f * PI;
        
        float t = min(turnSpeed * dt, 1.0f);
        yaw += diff * t;
        
        // this makes sure the model doesnt tend up or down over several turns
        if (yaw > PI) yaw -= 2.0f * PI;
        if (yaw < -PI) yaw += 2.0f * PI;
    }
    
    void update(float dt)
    {
        smoothTurnToTarget(dt);
        
        /*switch (characterState) {
        case CharacterState::Roam:
            {
                
                break;
            }
        case CharacterState::Wait:
            {
                
                break;
            }
        case CharacterState::Rawr:
            {
                
                break;
            }
        }*/
        
        animInstance.update("Run",dt);
        
        timePassed += dt;
        if (timePassed >= moveCooldown)
        {
            targetLocation = getNewLocation();
            timePassed = 0.0f;
        }
        
        Vec3 toTarget = targetLocation - currentLocation;
        toTarget.y = 0.0f;
        float distance = toTarget.length();/*
        if (distance < 0.01f)
        {
            targetLocation = getNewLocation();
        }*/
        
        if (distance < 0.01f) return;
        
        
        Vec3 direction = toTarget / distance;
        float step = min(moveSpeed * dt, distance);
        currentLocation += direction * step;
        currentLocation.y = terrainHeight(currentLocation.x,currentLocation.z);
        targetYaw = atan2f(direction.x, direction.z);        
    }
    
    void draw(Core* core, ShaderManager* shaders,const Matrix& VP, Light* sun)
    {
        Matrix w = Matrix();
        w = Matrix::translation(currentLocation) * Matrix::rotateY(yaw) * Matrix::scaling(Vec3(0.01f,0.01f,0.01f));
        
        character->draw(core, shaders, &animInstance, w, VP, sun);
    }
};
