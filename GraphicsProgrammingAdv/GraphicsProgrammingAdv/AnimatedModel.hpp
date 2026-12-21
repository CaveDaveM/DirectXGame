
#pragma once
#include "Animation.hpp"
#include "GEMLoader.h"
#include "Light.hpp"
#include "Mesh.hpp"
#include "Shader.hpp"
#include "Texture.hpp"

// Constant buffer for skinned meshes: world, view-projection and up to 256 bone
// matrices. Must match the cbuffer in the animated vertex shader byte for byte:
// (2 + 256) matrices * 64 bytes = 16,512 bytes.
struct alignas(16) AnimatedMeshCB
{
    Matrix W;
    Matrix VP;
    Matrix bones[256];
};
static_assert(sizeof(AnimatedMeshCB) == 16512, "AnimatedCbuffer doesnt match the HLSL version.");

class AnimatedModel
{
public:
    std::vector<Mesh> meshes;
    std::vector<int> textureSlots;
    CBuffer cb;
    AnimatedMeshCB cbData;
    Animation animation;
	
    // Loads a skinned model from a GEM file and copies its meshes, skeleton and
    // animation sequences into the engine's own types. memcpy is only safe because
    // the GEMLoader structs have the same memory layout as ours.
    void load(Core* core, const char* filename, TextureManager* textures)
    {
        GEMLoader::GEMModelLoader loader;
        std::vector<GEMLoader::GEMMesh> gemmeshes;
        GEMLoader::GEMAnimation gemanimation;
        loader.load(filename, gemmeshes, gemanimation);
        for (int i = 0; i < gemmeshes.size(); i++) {
            Mesh mesh;
            std::vector<ANIMATED_VERTEX> vertices;
            for (int j = 0; j < gemmeshes[i].verticesAnimated.size(); j++) {
                ANIMATED_VERTEX v;
                memcpy(&v, &gemmeshes[i].verticesAnimated[j], sizeof(ANIMATED_VERTEX));
                vertices.push_back(v);
            }
            mesh.init(core, vertices, gemmeshes[i].indices);
            meshes.push_back(mesh);
            // textures loading just like in static model
            std::string albedo = gemmeshes[i].material.find("albedo").getValue();
            textureSlots.push_back(textures->load(core,albedo));
        }
        for (int i = 0; i < gemanimation.bones.size(); i++)
        {
            Bone bone;
            bone.name = gemanimation.bones[i].name;
            memcpy(&bone.offset, &gemanimation.bones[i].offset, 16 * sizeof(float));
            bone.parentIndex = gemanimation.bones[i].parentIndex;
            animation.skeleton.bones.push_back(bone);
        }
        // Inverse of the root transform, used in the final bone matrix:
        // globalInverse * global * offset
        memcpy(&animation.skeleton.globalInverse, &gemanimation.globalInverse, 16 * sizeof(float));
        for (int i = 0; i < gemanimation.animations.size(); i++)
        {
            std::string name = gemanimation.animations[i].name;
            AnimationSequence aseq;
            aseq.ticksPerSecond = gemanimation.animations[i].ticksPerSecond;
            for (int n = 0; n < gemanimation.animations[i].frames.size(); n++)
            {
                AnimationFrame frame;
                for (int index = 0; index < gemanimation.animations[i].frames[n].positions.size(); index++)
                {
                    Vec3 p;
                    Quaternion q;
                    Vec3 s;
                    memcpy(&p, &gemanimation.animations[i].frames[n].positions[index], sizeof(Vec3));
                    frame.positions.push_back(p);
                    memcpy(&q, &gemanimation.animations[i].frames[n].rotations[index], sizeof(Quaternion));
                    frame.rotations.push_back(q);
                    memcpy(&s, &gemanimation.animations[i].frames[n].scales[index], sizeof(Vec3));
                    frame.scales.push_back(s);
                }
                aseq.frames.push_back(frame);
            }
            animation.animations.insert({ name, aseq });
        }
        if (animation.skeleton.bones.size() > 256)
        {
            //OutputDebugString("Skeleton animation size too large");
        }
        
        cb.init(core, sizeof(AnimatedMeshCB), 2,1);
    }
    
    void draw(Core* core, ShaderManager* shaders,
        AnimationInstance* instance,const Matrix& W ,const Matrix& VP, Light* sun)
    {
        // Upload this frame's bone matrices with W and VP, then draw each mesh
        // with its own albedo texture; skinning itself happens in the vertex shader
        shaders->apply(core, "AnimatedModel");
        cb.beginFrame(core->frameIndex());
        cbData.W = W;
        cbData.VP = VP;
        memcpy(&cbData.bones, &instance->matrices, sizeof(Matrix) * 256);
        D3D12_GPU_VIRTUAL_ADDRESS address = cb.push(&cbData, sizeof(AnimatedMeshCB));
        core->getCommandList()->SetGraphicsRootConstantBufferView(0, address);
        sun->bind(core);
        for (int i = 0; i < meshes.size(); i++)
        {
            if (textureSlots[i] >= 0)
            {
                shaders->updateTexturePS(core, "AnimatedModel", "tex", textureSlots[i]);
            }
            meshes[i].draw(core);
        }
    }
    
    
};
