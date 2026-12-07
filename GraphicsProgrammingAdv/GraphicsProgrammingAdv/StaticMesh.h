#pragma once
#include <map>
#include <cstring>
#include <cctype>
#include <string>
#include <vector>
#include "GEMLoader.h"
#include "Mesh.hpp"   // wherever Mesh and STATIC_VERTEX are declared

class StaticModel
{
public:
    std::vector<Mesh*> meshes;

    StaticModel() = default;
    StaticModel(const StaticModel&) = delete;            // stops accidental double-delete
    StaticModel& operator=(const StaticModel&) = delete;

    void load(Core* core, const std::string& filename)
    {
        GEMLoader::GEMModelLoader loader;
        std::vector<GEMLoader::GEMMesh> gemmeshes;
        loader.load(filename, gemmeshes);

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
            }

            Mesh* mesh = new Mesh();
            mesh->init(core, vertices, gm.indices);
            meshes.push_back(mesh);
        }
    }

    void draw(Core* core)
    {
        for (Mesh* m : meshes)
            m->draw(core);
    }

    ~StaticModel()
    {
        for (Mesh* m : meshes)
            delete m;   // if Mesh has a cleanup()/free() for its GPU buffers, call that first
    }
};