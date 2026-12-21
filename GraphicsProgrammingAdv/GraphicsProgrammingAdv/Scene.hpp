#pragma once
#include "StaticMesh.h"
#include "Texture.hpp"

struct SceneInstance
{
    StaticModel* model;
    Matrix world;
};

class Scene
{
public:
    std::map<std::string, StaticModel> sceneModel;
    std::vector<SceneInstance> sceneInstances;
    
    void load(Core* core, const std::string& filename, TextureManager* textures)
    {// i made this a while back but never had time to actaully make it work 
        GEMLoader::GEMScene gemScene;
        gemScene.load(filename);
        
        for (auto& inst : gemScene.instances)
        {
            StaticModel* model = &sceneModel[inst.meshFilename];
            if (model == nullptr)
            {
                model = new StaticModel();
                model->load(core, inst.meshFilename, textures);
            }
            
            Matrix world;
            for (int i = 0; i < 16; i++)
            {
                world.m[i] = inst.w.m[i];
            }
            sceneInstances.push_back({model, world});
        }
    }
    
    ~Scene()
    {
        for (auto& entry : sceneModel)
        {
            delete entry.second;
        }
    }
    
};
