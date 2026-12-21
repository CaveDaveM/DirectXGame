#pragma once
#include <numbers>
#include <random>

#include "AnimatedModel.hpp"
#include "Terrain.hpp"

// Animated NPC controlled by a simple state machine: it roams between random
// points by day, roars when the player is close, and chases the player at night.
enum class cState
{
    Roam,
    Wait,
    Rawr,
    Chase,
};

class Character
{
public:
    AnimatedModel* character = nullptr;
    AnimationInstance animInstance;
    Vec3 currentLocation;
    Vec3 targetLocation;
    float yaw = 0.0f;
    float targetYaw = 0.0f;
    float turnSpeed = 8.0f;
    
    float moveCooldown = 5.0f;
    float timePassed = 0.0f;
    float moveSpeed = 6.5f;
    
    std::mt19937 gen;
    cState characterState = cState::Wait;
    Camera* player = nullptr;
    
    void loadCharacter(AnimatedModel* newCharacter, Camera* cam)
    {
        character = newCharacter;
        player = cam;
        
        currentLocation = getNewLocation();
        targetLocation = getNewLocation();
        
        animInstance.animation = &character->animation;
        animInstance.t = 0.0f;
        animInstance.currentAnimation = "";
        
        for (const auto& [name, sequance] : character->animation.animations){
            std::cout << name << std::endl;
        }
        
        std::random_device rd;
        gen = std::mt19937(rd()); 
    }
    
    void loadCharacter(AnimatedModel* newCharacter, Vec3 startLocation, Camera* cam)
    {
        character = newCharacter;
        player = cam;
        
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
    
    // Chooses the state each frame from the time of day and the distance to the player
    void pickState(float dt, sunCycle sun_cycle)
    {
        Vec3 playerPos = player->getPlayerPosition();
        float dist = Vec3::getDistance(playerPos,currentLocation);
        if (sun_cycle == sunCycle::Night)
        {
            characterState = cState::Chase;
            return;
        }
        if (dist < 25.0f)
        {
            characterState = cState::Rawr;
        }
        else if (dist > 25.0f)
        {
            characterState = cState::Roam;
        }
    }
    
    void smoothTurnToTarget(float dt)
    {
        const float PI = std::numbers::pi;
        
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
    
    void update(float dt, Light* sun)
    {
        
        smoothTurnToTarget(dt);
        pickState(dt, sun->dayState);
        switch (characterState) {
        case cState::Roam:
            {
                animInstance.update("walk", dt);

                Vec3 toTarget = targetLocation - currentLocation;
                toTarget.y = 0.0f;
                float distance = Vec3::getDistance(currentLocation,targetLocation);
                
                if (distance < 0.10f)
                {
                    targetLocation = getNewLocation();
                }
        
                if (distance < 0.01f) return;

                // Move towards the target at a fixed speed (clamped so it never overshoots),
                // keep the feet on the terrain, and face the direction of travel
                Vec3 direction = toTarget / distance;
                float step = min(moveSpeed * dt, distance);
                currentLocation += direction * step;
                currentLocation.y = terrainHeight(currentLocation.x,currentLocation.z);
                targetYaw = atan2f(direction.x, direction.z);
                break;
            }
        case cState::Wait:
            {
                animInstance.update("Idle",dt);
                break;
            }
        case cState::Rawr:
            {
                animInstance.update("roar", dt);
                break;
            }
        case cState::Chase:
            {
                animInstance.update("walk", dt);

                targetLocation = player->getPlayerPosition();
                
                Vec3 toTarget = targetLocation - currentLocation;
                toTarget.y = 0.0f;
                float distance = Vec3::getDistance(currentLocation,targetLocation);
        
                if (distance < 0.01f) return;

                Vec3 direction = toTarget / distance;
                float step = min(moveSpeed * dt, distance);
                currentLocation += direction * step;
                currentLocation.y = terrainHeight(currentLocation.x,currentLocation.z);
                targetYaw = atan2f(direction.x, direction.z);  
                break;
            }
        }
    }
    
    void draw(Core* core, ShaderManager* shaders,const Matrix& VP, Light* sun)
    {
        // World matrix = translation * rotation * scale (applied right to left).
        // +pi because the model faces -Z; 0.01 scales the model from centimetres.
        Matrix w = Matrix();
        w = Matrix::translation(currentLocation) * Matrix::rotateY(yaw + std::numbers::pi) * Matrix::scaling(Vec3(0.01f,0.01f,0.01f));
        
        character->draw(core, shaders, &animInstance, w, VP, sun);
    }
};
