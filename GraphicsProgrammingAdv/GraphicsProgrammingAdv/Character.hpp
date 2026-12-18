#pragma once
#include <random>

#include "AnimatedModel.hpp"
#include "Terrain.hpp"

enum class CharacterState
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
    Vec3 CurrentRotation;
    Vec3 targetLocation;
    
    float moveCooldown = 5.0f;
    float timePassed = 0.0f;
    float moveSpeed = 7.5f;
    
    std::mt19937 gen;
    CharacterState characterState;
    
    void loadCharacter(AnimatedModel* newCharacter)
    {
        character = newCharacter;
        
        targetLocation = getNewLocation();
        
        animInstance.animation = &character->animation;
        animInstance.t = 0.0f;
        animInstance.currentAnimation = "";
        
        std::random_device rd; // obtain a random number from hardware
        gen = std::mt19937(rd()); 
    }
    
    void loadCharacter(AnimatedModel* newCharacter, Vec3 startLocation)
    {
        character = newCharacter;
        
        targetLocation.x = startLocation.x;
        targetLocation.z = startLocation.z;
        targetLocation.y = terrainHeight(startLocation.x,startLocation.z);
        
        animInstance.animation = &character->animation;
        animInstance.t = 0.0f;
        animInstance.currentAnimation = "";
        
        std::random_device rd; // obtain a random number from hardware
        gen = std::mt19937(rd()); 
    }
    
    Vec3 getNewLocation()
    {
        float mapSize[2] = {-25.0f, 75.0f};
        
        float newX, newZ;
        std::uniform_real_distribution<float> distr(mapSize[0], mapSize[1]); // define the range

        float X = distr(gen);
        float Z = distr(gen);
        
        Vec3 newLocation;
        newLocation.x = X;
        newLocation.z = Z;
        newLocation.y = terrainHeight(X,Z);
        return newLocation;       
    }
    
    void update(float dt)
    {
        switch (characterState) {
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
                
            }
            break;
        }
        
        animInstance.update("Run",dt);
        
        timePassed += dt;
        if (timePassed >= moveCooldown)
        {
            targetLocation = getNewLocation();
            timePassed = 0.0f;
        }
        Vec3 toTarget = targetLocation - currentLocation;
        float distance = toTarget.length();
        if (distance < 0.01f) return;
        
        Vec3 direction = toTarget / distance;
        float step = min(moveSpeed * dt, distance);
        currentLocation += direction * step;
        currentLocation.y = terrainHeight(currentLocation.x,currentLocation.z);
        CurrentRotation = Matrix::forwardVector(direction);
        
    }
    
    void draw(Core* core, ShaderManager* shaders,const Matrix& VP, Light* sun)
    {
        Matrix w = Matrix();
        w = Matrix::translation(currentLocation) * Matrix::rotate(CurrentRotation) * Matrix::scaling(Vec3(0.01f,0.01f,0.01f));
        
        character->draw(core, shaders, &animInstance, w, VP, sun);
    }
};
