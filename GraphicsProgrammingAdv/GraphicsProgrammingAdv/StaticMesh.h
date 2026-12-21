#pragma once
#include <map>
#include <cstring>
#include <cctype>
#include <string>
#include <vector>

#include "Collision.hpp"
#include "GEMLoader.h"
#include "Mesh.hpp"   // wherever Mesh and STATIC_VERTEX are declared
#include "Shader.hpp"
#include "Texture.hpp"

class StaticModel
{
public:
    std::vector<Mesh*> meshes;
    std::vector<int> textureSlots;
    AABB localBounds;

    StaticModel() = default;
    StaticModel(const StaticModel&) = delete;            // stops accidental double-delete
    StaticModel& operator=(const StaticModel&) = delete;

    void load(Core* core, const std::string& filename, TextureManager* texture)
    {
        GEMLoader::GEMModelLoader loader;
        std::vector<GEMLoader::GEMMesh> gemmeshes;
        loader.load(filename, gemmeshes);

        localBounds = AABB();
        
        for (auto& gm : gemmeshes)
        {
            std::vector<STATIC_VERTEX> vertices;
            vertices.reserve(gm.verticesStatic.size());
            for (const auto& gv : gm.verticesStatic)
            {
                STATIC_VERTEX v;
                v.pos     = Vec3(gv.position.x, gv.position.y, gv.position.z);
                v.normal  = Vec3(gv.normal.x,   gv.normal.y,   gv.normal.z);
                v.tangent = Vec4(gv.tangent.x,  gv.tangent.y,  gv.tangent.z, 0); // drop w
                v.tu = gv.u;
                v.tv = gv.v;
                vertices.push_back(v);
                
                localBounds.expand(v.pos);
            }

            Mesh* mesh = new Mesh();
            mesh->init(core, vertices, gm.indices);
            meshes.push_back(mesh);
            
            std::string albedo = gm.material.find("albedo").getValue();
            textureSlots.push_back(texture->load(core,albedo));
        }
    }

    void draw(Core* core, ShaderManager* shaders, const std::string& shaderName = "StaticModel")
    {
        for (int i = 0; i < meshes.size(); i++)
        {
            if (textureSlots[i] >= 0)
            {
                shaders->updateTexturePS(core, shaderName, "tex", textureSlots[i]);
            }
            meshes[i]->draw(core);
        }
    }
    // added draw Instance for flowers
    void drawInstanced(Core* core, ShaderManager* shaders,unsigned int instanceCount,const std::string& shaderName = "StaticModel")
    {
        for (int i = 0; i < meshes.size(); i++)
        {
            if (textureSlots[i] >= 0)
            {
                shaders->updateTexturePS(core, shaderName, "tex", textureSlots[i]);
            }
            meshes[i]->drawInstanced(core,instanceCount);
        }
    }

    ~StaticModel()
    {
        for (Mesh* m : meshes)
        {
            m->free();   // release the GPU vertex/index buffers
            delete m;
        }
    }
};
