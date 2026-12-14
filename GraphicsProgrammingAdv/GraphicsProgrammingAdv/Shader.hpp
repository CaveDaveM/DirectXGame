#pragma once
#include <d3d12shader.h>
#include <map>
#include <string>

#include "Core.h"
#include "PSOManager.hpp"

class Shader
{
public:
    std::string name;
    ID3DBlob* vertexShaderBlob = nullptr;
    ID3DBlob* pixelShaderBlob = nullptr;
    std::map<std::string, int> texturePoints;

    void init(Core* core, PSOManager* psos, const std::string& shaderName, 
        const std::string& VSname, const std::string& PSname,
        const D3D12_INPUT_LAYOUT_DESC& layout, D3D12_COMPARISON_FUNC depthFunc = D3D12_COMPARISON_FUNC_LESS,
        D3D12_DEPTH_WRITE_MASK depthWrite = D3D12_DEPTH_WRITE_MASK_ALL, BOOL depthClip = TRUE)
    {
        name = shaderName;
        vertexShaderBlob = compileShader(VSname,"VS", "vs_5_0");
        pixelShaderBlob = compileShader(PSname,"PS", "ps_5_0");
        reflectTexture();
        psos->createPSO(core,name,vertexShaderBlob,pixelShaderBlob, layout, depthFunc, depthWrite, depthClip);
    }
    
    void apply(Core* core, PSOManager* psos)
    {
        psos->bind(core,name);
    }
    
    void updateTexturePS(Core* core, const std::string& textureName, int heapOffset)
    {
        auto it = texturePoints.find(textureName);
        if (it == texturePoints.end())
        {
            return;
        }
        int bindPoint = it->second;
        if (heapOffset < bindPoint)
        {
            return;
        }
        
        D3D12_GPU_DESCRIPTOR_HANDLE handle = core->srvHeap.gpuHandle;
        handle.ptr += (UINT64)(heapOffset - bindPoint) * (UINT64)core->srvHeap.incrementSize;
        core->getCommandList()->SetGraphicsRootDescriptorTable(2, handle);
    }
    
    static ID3DBlob* compileShader(const std::string& filename, const char* entry, const char* target)
    {		
        std::wstring wfilename(filename.begin(), filename.end());
        ID3DBlob* blob = nullptr;
        ID3DBlob* errors = nullptr;
        HRESULT hr = D3DCompileFromFile(wfilename.c_str(), NULL,
            D3D_COMPILE_STANDARD_FILE_INCLUDE,   
            entry, target, NULL, 0, &blob, &errors);     
        if (FAILED(hr))
        {
            std::string msg = errors ? (char*)errors->GetBufferPointer()
                                     : ("Could not open shader file: " + filename);
            MessageBoxA(nullptr, msg.c_str(), "Shader compile failed", 0);
            exit(1);
        }
        return blob;
    }
    
    void reflectTexture()
    {
        ID3D12ShaderReflection* reflection = nullptr;
        if (FAILED(D3DReflect(pixelShaderBlob->GetBufferPointer(), pixelShaderBlob->GetBufferSize(),
            IID_PPV_ARGS(&reflection))))
        {
            return;
        }
        D3D12_SHADER_DESC desc = {};
        reflection->GetDesc(&desc);
        for (UINT i = 0; i < desc.BoundResources; i++)
        {
            D3D12_SHADER_INPUT_BIND_DESC bindDesc = {};
            reflection->GetResourceBindingDesc(i, &bindDesc);
			if (bindDesc.Type == D3D_SIT_TEXTURE)
			{
			    texturePoints.insert({ bindDesc.Name, (int)bindDesc.BindPoint } );
			}
        }
        reflection->Release();
    }
    void free()
    {
        vertexShaderBlob->Release();
        pixelShaderBlob->Release();
    }
};

class ShaderManager
{
public:
    PSOManager psos;
    std::map<std::string, Shader> shaders;
    
    void load(Core* core, const std::string& shaderName,
        const std::string& vsFilename, const std::string& psFilename,
        const D3D12_INPUT_LAYOUT_DESC& layout, D3D12_COMPARISON_FUNC depthFunc = D3D12_COMPARISON_FUNC_LESS,
        D3D12_DEPTH_WRITE_MASK depthWrite = D3D12_DEPTH_WRITE_MASK_ALL, BOOL depthClip = TRUE)
    {
        if (shaders.find(shaderName) != shaders.end())
        {
            return;
        }
        shaders[shaderName].init(core,&psos,shaderName, vsFilename, psFilename, layout, depthFunc, depthWrite, depthClip);
    }
    
    Shader* find(const std::string& shaderName)
    {
        auto it = shaders.find(shaderName);
        if (it == shaders.end())
        {
            return nullptr;
        }
        return &it->second;
    }
    
    void apply(Core* core, const std::string& shaderName)
    {
        Shader* shader = find(shaderName);
        if (shader)
        {
            shader->apply(core, &psos);
        }
    }
    
    void updateTexturePS(Core* core, const std::string& shaderName,const std::string& textureName, int heapOffset)
    {
        Shader* shader = find(shaderName);
        if (shader)
        {
            shader->updateTexturePS(core,textureName,heapOffset);
        }
    }
    
    ~ShaderManager()
    {
        for (auto& entry : shaders)
        {
            entry.second.free();
        }
    }
};
