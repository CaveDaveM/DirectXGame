#include "Animation.hpp"
#include "Window.hpp"
#include "Core.h"
#include "Maths.hpp"
#include "fstream"
#include "GamesEngineeringBase.h"
#include "PSOManager.hpp"
#include "Mesh.hpp"
#include "sstream"
#include "StaticMesh.h"
#include "Texture.hpp"

extern "C" {
	_declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
}

struct alignas(16) ConstantBuffer1
{
	float time;
};
/*class clipspaceTriange 
#pragma clang diagnostic pop
{
	struct PRIM_VERTEX
	{
		Vec3 position;
		Colour colour;
	};
public:
	
	PRIM_VERTEX vertices[3] = {
		{ Vec3(0, 1.0f, 0),      Colour(0, 1.0f, 0) },
		{ Vec3(-1.0f, -1.0f, 0), Colour(1.0f, 0, 0) },
		{ Vec3(1.0f, -1.0f, 0),  Colour(0, 0, 1.0f) }
	};#2#
	
	ID3D12Resource* vertexBuffer;
	D3D12_VERTEX_BUFFER_VIEW vbView;
	D3D12_INPUT_ELEMENT_DESC inputLayout[2];
	D3D12_INPUT_LAYOUT_DESC inputLayoutDesc;
	
	void init(Core* core, void* vertices, int vertexSizeInBytes, int numVertices)
	{
		D3D12_HEAP_PROPERTIES heapprops = {};
		heapprops.Type = D3D12_HEAP_TYPE_DEFAULT;
		heapprops.CreationNodeMask = 1;
		heapprops.VisibleNodeMask = 1;
		D3D12_RESOURCE_DESC vbDesc = {};
		vbDesc.Width = numVertices * vertexSizeInBytes;
		vbDesc.Height = 1;
		vbDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		vbDesc.DepthOrArraySize = 1;
		vbDesc.MipLevels = 1;
		vbDesc.SampleDesc.Count = 1;
		vbDesc.SampleDesc.Quality = 0;
		vbDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		
		core->device->CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &vbDesc,
		D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&vertexBuffer));
		
		core->uploadResource(vertexBuffer, vertices, numVertices * vertexSizeInBytes,
		D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);
		
		vbView.BufferLocation = vertexBuffer->GetGPUVirtualAddress();
		vbView.StrideInBytes = vertexSizeInBytes;
		vbView.SizeInBytes = numVertices * vertexSizeInBytes;
	}
	
	void init(Core* core)
	{

		//copy this i think 
		PRIM_VERTEX vertices[3];
		vertices[0].position = Vec3(0, 1.0f, 0);
		vertices[0].colour = Colour(0, 1.0f, 0);
		vertices[1].position = Vec3(-1.0f, -1.0f, 0);
		vertices[1].colour = Colour(1.0f, 0, 0);
		vertices[2].position = Vec3(1.0f, -1.0f, 0);
		vertices[2].colour = Colour(0, 0, 1.0f);
		
		init (core, &vertices[0],sizeof(PRIM_VERTEX) ,3);
		
		inputLayout[0] = { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
		inputLayout[1] = { "COLOUR", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };

		inputLayoutDesc.NumElements = 2;
		inputLayoutDesc.pInputElementDescs = inputLayout;
	}
	
	void draw(Core* core)
	{
		core->getCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		core->getCommandList()->IASetVertexBuffers(0, 1, &vbView);
		core->getCommandList()->DrawInstanced(3, 1, 0, 0);
	}
};*/
/*class ScreenPrimativeToDraw
{
public:
	clipspaceTriange prim;
	PSOManager psos;
	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;

	static std::string read(std::string filename)
	{
		std::ifstream file(filename);
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}
	
	void compileShader(Core* core,std::string vertexShaderStr, std::string pixelShaderStr)
	{
		ID3DBlob* status;
		HRESULT hr = D3DCompile(vertexShaderStr.c_str(), strlen(vertexShaderStr.c_str()), NULL,
			NULL, NULL, "VS", "vs_5_0", 0, 0, &vertexShader, &status);
		if (FAILED(hr))
		{
			MessageBoxA(nullptr, (char*)status->GetBufferPointer(), "pixel shader compilation failed", 0);
			exit(0);
		}
		hr = D3DCompile(pixelShaderStr.c_str(), strlen(pixelShaderStr.c_str()), NULL, NULL,
			NULL, "PS", "ps_5_0", 0, 0, &pixelShader, &status);
		if (FAILED(hr))
		{
			MessageBoxA(nullptr, (char*)status->GetBufferPointer(), "pixel shader compilation failed", 0);
			exit(0);
		}
		
		prim.init(core);
		psos.createPSO(core, "Triangle", vertexShader, pixelShader, prim.inputLayoutDesc);
	}
	void draw(Core* core, CBuffer* cb) {
		core->beginRenderPass();
		psos.bind(core, "Triangle");
		core->getCommandList()->SetGraphicsRootConstantBufferView(1, cb->getGPUAddress(core->frameIndex()));
		prim.draw(core);
	}
};*/
inline static std::string read(std::string filename)
{
	std::ifstream file(filename);
	std::stringstream buffer;
	buffer << file.rdbuf();
	return buffer.str();
}

struct GameObject
{
	StaticModel* mesh;
	Matrix world;
	Vec3 ObjectScale = Vec3(1.0f, 1.0f, 1.0f);
	
};

// Must match 'cbuffer staticMeshBuffer' in StaticVertexShader.txt
struct alignas(16) StaticMeshCB
{
	Matrix W;
	Matrix VP;
};

// Compiles one shader and shows the compiler error if it fails
static ID3DBlob* compileShader(const std::string& source, const char* entry, const char* target)
{
	ID3DBlob* blob = NULL;
	ID3DBlob* status = NULL;
	HRESULT hr = D3DCompile(source.c_str(), source.size(), NULL, NULL, NULL, entry, target, 0, 0, &blob, &status);
	return blob;
}

class AnimatedModelClass
{
public:
	std::vector<Mesh> meshes;
	Animation animation;
	
	void load(Core* core, const char* filename)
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
		}
		for (int i = 0; i < gemanimation.bones.size(); i++)
		{
			Bone bone;
			bone.name = gemanimation.bones[i].name;
			memcpy(&bone.offset, &gemanimation.bones[i].offset, 16 * sizeof(float));
			bone.parentIndex = gemanimation.bones[i].parentIndex;
			animation.skeleton.bones.push_back(bone);
		}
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
	}
};

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	const unsigned int maxObjects = 256;
	
	Window window;
	window.CreateWindoww(800, 600, "My window");

	GamesEngineeringBase::Timer timer;
	Core core;
	core.init(window.hwnd, 800, 600);
	// ---- Constant buffer for W and VP (one slot per frame) ----
	CBuffer cb;
	cb.init(&core, sizeof(StaticMeshCB), 2, maxObjects);
	StaticMeshCB cbData;

	Matrix p = Matrix::PerspectiveMatrix(90.0f * (float)M_PI / 180.0f, 800.0f / 600.0f, 0.1f, 100.0f);
		
	/*
	StaticModel Container;
	Container.load(&core, "Models/Containers.gem"); // load once, after core is initialised
	*/
	
	/*
	std::vector<GameObject> objects;
	objects.push_back({ &Container,
		Matrix::translation(Vec3(-3, 1, 0)),
		Vec3{0.01f,0.01f,0.01f}});
		*/
	
	// ---- Static mesh shaders + PSO ----
	
	
	TextureManager textures;
	textures.load(&core, "./Models/Textures/Blue_Base_color_alb.png");
	
	
	ShaderManager shaders;
	shaders.load(&core, "StaticModel", "StaticVertexShader.txt", "StaticPixelShader.txt",
		VertexLayoutCache::getStaticLayout());
	/*
	ID3DBlob* staticVS = compileShader(read("./StaticVertexShader.txt"), "VS", "vs_5_0");
	ID3DBlob* staticPS = compileShader(read("./StaticPixelShader.txt"), "PS", "ps_5_0");
	PSOManager psos;
	psos.createPSO(&core, "StaticModel", staticVS, staticPS, VertexLayoutCache::getStaticLayout());
	*/
	
	
	//ID3DBlob* animateVS = compileShader(read("./AnimateVertexShader.txt"), "VS", "vs_5_0");
	
	//PSOManager Animpsos;
	//Animpsos.createPSO(&core, "AnimateModel", animateVS, staticPS, VertexLayoutCache::getAnimatedLayout());
	
	StaticModel container;
	container.load(&core, "./Models/Containers.gem", &textures);

	std::vector<GameObject> objects;
	objects.push_back({ &container,
		Matrix::translation(Vec3(-3, 1, 0)),
		Vec3(0.01f, 0.01f, 0.01f) });
	
	Vec3 camPos = Vec3(0.0f, 3.0f, -12.0f);
	float yaw = 0.0f;
	float pitch = 0.0f;
	const float moveSpeed = 5.0f;
	const float turnSpeed = 1.5f;    
	
	float t = 0.0f;
	while (1) {
		window.processMessages();
		if (window.keys[VK_ESCAPE]) break;
		
		float dt = timer.dt();   // call once per frame: dt() resets the timer
		t += dt;

		// Turn with the arrow keys
		if (window.keys[VK_LEFT])  yaw   -= turnSpeed * dt;
		if (window.keys[VK_RIGHT]) yaw   += turnSpeed * dt;
		if (window.keys[VK_UP])    pitch += turnSpeed * dt;
		if (window.keys[VK_DOWN])  pitch -= turnSpeed * dt;
		pitch = max(-1.5f, min(1.5f, pitch));   // don't look straight up/down

		// Direction vectors from the angles
		Vec3 worldUp = Vec3(0, 1, 0);
		Vec3 forward = Vec3(sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch));
		Vec3 right   = Cross(worldUp, forward).normalize();

		// Move with WASD + Q/E
		float speed = moveSpeed * dt;
		if (window.keys[VK_SHIFT]) speed *= 3.0f;  
		if (window.keys['W']) camPos += forward * speed;
		if (window.keys['S']) camPos -= forward * speed;
		if (window.keys['D']) camPos += right * speed;
		if (window.keys['A']) camPos -= right * speed;
		if (window.keys['E']) camPos += worldUp * speed;
		if (window.keys['Q']) camPos -= worldUp * speed;

		Matrix v = Matrix::lookAt(camPos, camPos + forward, worldUp);
		cbData.VP = p * v;
		// Example of animating one object: spin the first cube in place
		objects[0].world = Matrix::translation(Vec3(-3, 1, 0));

		core.beginFrame();
		core.beginRenderPass();
		/*psos.bind(&core, "StaticModel");
		psos.updateTexturePS(&core, "StaticModel", "tex",
			textures.find("./Models/Textures/Blue_Base_color_alb.png"));*/
		
		
		
		/*int slot = textures.find("./Models/Textures/Blue_Base_color_alb.png");
		if (slot >= 0)
		{
			D3D12_GPU_DESCRIPTOR_HANDLE h = core.srvHeap.gpuHandle;
			h.ptr += (UINT64)slot * core.srvHeap.incrementSize;
			core.getCommandList()->SetGraphicsRootDescriptorTable(2, h);
		}

		Matrix world;
		cb.beginFrame(core.frameIndex());
		for (GameObject& obj : objects)
		{
			world = Matrix::scaling(obj.ObjectScale);
			cbData.W = world;
			core.getCommandList()->SetGraphicsRootConstantBufferView(0, cb.push(&cbData, sizeof(StaticMeshCB)));
			obj.mesh->draw(&core);
		}*/
		
		shaders.apply(&core, "StaticModel");

		cb.beginFrame(core.frameIndex());
		for (GameObject& obj : objects)
		{
			cbData.W = obj.world * Matrix::scaling(obj.ObjectScale);
			core.getCommandList()->SetGraphicsRootConstantBufferView(0, cb.push(&cbData, sizeof(StaticMeshCB)));
			obj.mesh->draw(&core, &shaders);
		}
		core.finishFrame();
	}
	core.flushGraphicsQueue();
	return 0;
}
