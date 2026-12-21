#include "AnimatedModel.hpp"
#include "Camera.hpp"
#include "Character.hpp"
#include "Window.hpp"
#include "Core.h"
#include "Flowers.hpp"
#include "Maths.hpp"
#include "fstream"
#include "GamesEngineeringBase.h"
#include "Mesh.hpp"
#include "Grass.hpp"
#include "Light.hpp"
#include "Skybox.hpp"
#include "StaticMesh.h"
#include "Terrain.hpp"
#include "Texture.hpp"

extern "C" {
	_declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
}

struct alignas(16) ConstantBuffer1
{
	float time;
};


class FPSCounter
{
public:
	float fps = 0.0f;
	float ms  = 0.0f;
	
	void update(float dt)
	{
		timer += dt;
		frames++;

		if (timer >= 0.5f)
		{
			fps = frames / timer;
			ms  = 1000.0f * timer / frames;
			printf("FPS: %.0f  |  %.2f ms\n", fps, ms);

			timer  = 0.0f;
			frames = 0;
		}
	}

private:
	float timer  = 0.0f;
	int   frames = 0;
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

struct GameObject
{
	StaticModel* mesh = nullptr;
	Matrix world;
	Vec3 ObjectScale = Vec3(1.0f, 1.0f, 1.0f);
	
	void setTransform(const Vec3& position, float yaw, const Vec3& scale)
	{
		ObjectScale = scale;
		world = Matrix::translation(position) * Matrix::rotateY(yaw) * Matrix::scaling(ObjectScale);
	}
	
	AABB getBounds() const {return ToWorld(mesh->localBounds, world);}
};

// Must match 'cbuffer staticMeshBuffer' in StaticVertexShader.txt
struct alignas(16) StaticMeshCB
{
	Matrix W;
	Matrix VP;
};

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	
	AllocConsole();
	FILE* consoleOut;
	freopen_s(&consoleOut, "CONOUT$", "w", stdout);
	
	const unsigned int maxObjects = 256;
	
	FPSCounter fpsCounter;
	
	Window window;
	window.CreateWindoww(1980, 1080, "My window");

	GamesEngineeringBase::Timer timer;
	Core core;
	core.init(window.hwnd, 1980, 1080);
	// ---- Constant buffer for W and VP (one slot per frame) ----
	CBuffer cb;
	cb.init(&core, sizeof(StaticMeshCB), 2, maxObjects);
	StaticMeshCB cbData;

	// needed different fov for aspect ratio, the game looked wierd for a long time
	const float aspect = (float)window.width / (float)window.height;
	const float hFov   = 90.0f * (float)M_PI / 180.0f;
	const float vFov   = 2.0f * atanf(tanf(hFov * 0.5f) / aspect);
	Matrix p = Matrix::PerspectiveMatrix(vFov, aspect, 0.1f, 100.0f);	
	
	TextureManager textures;
	textures.load(&core, "./Models/Textures/Blue_Base_color_alb.png");
	int GroundTexture = textures.load(&core, "./Models/Textures/ground_albedo_2048.png");
	
	
	
	//shader file loading
	ShaderManager shaders;
		shaders.load(&core,
		"StaticModel",
		"StaticVertexShader.HLSL",
		"StaticPixelShader.HLSL",
		VertexLayoutCache::getStaticLayout());
	
	shaders.load(&core,
	"StaticAlpha",
	"StaticVertexShader.HLSL",
	"AlphaPixelShader.HLSL",
	VertexLayoutCache::getStaticLayout());
	
	shaders.load(&core, 
		"Grass",
		"GrassVertexShader.HLSL",
		"GrassPixelShader.HLSL",
		VertexLayoutCache::getStaticLayout());
	
	shaders.load(&core,
		"Sky",
		"SkyVertexShader.HLSL",
		"SkyPixelShader.HLSL",
		VertexLayoutCache::getStaticLayout(),
		D3D12_COMPARISON_FUNC_LESS_EQUAL,
		D3D12_DEPTH_WRITE_MASK_ZERO,
		FALSE);
	
	shaders.load(&core,
		"AnimatedModel",
		"AnimationVertexShader.HLSL",
		"StaticPixelShader.HLSL",
		VertexLayoutCache::getAnimatedLayout());
	// collision
	std::vector<AABB> colliders;

	
	//object creation
	Terrain terrain;
	terrain.init(&core, -25.0f, -25.0f, 100.0f,200);
	Grass grass;
	grass.init(&core, &shaders);
	Light sun;
	sun.init(&core);
	Skybox skybox;
	skybox.init(&core);
	AnimatedModel Trex;
	Trex.load(&core, "./Models/TRex.gem", &textures);
	Camera camera;
	camera.load();
	Flowers flowers;
	flowers.flowerCount = 50;
	flowers.init(&core, &shaders, &textures, "./Models/flower1.gem", 0.05f);
	flowers.model.textureSlots[0] = textures.load(&core, "./Models/Textures/frond stem_ALB.png");
	flowers.model.textureSlots[1] = textures.load(&core, "./Models/Textures/flower daisy_ALB.png");

	StaticModel acaciaModel;
	acaciaModel.load(&core, "./Models/acacia.gem", &textures);

	GameObject tree;
	tree.mesh = &acaciaModel;
	tree.mesh->textureSlots[0] = textures.load(&core,"./Models/Textures/bark10_ALB.png");
	tree.mesh->textureSlots[1] = textures.load(&core,"./Models/Textures/acacia branch_ALB.png");
	Vec3 treePos(25.0f, terrainHeight(25.0f, 25.0f), 25.0f);
	tree.setTransform(treePos, 0.0f, Vec3(0.05f, 0.05f, 0.05f));

	colliders.push_back(MakeAABB(Vec3(treePos.x, treePos.y + 2.0f, treePos.z + 1.0f),
								 Vec3(0.7f, 2.0f, 0.7f)));
	
	//animation instances
	Character trex;
	trex.loadCharacter(&Trex, &camera);
	
	
	//test of collision
	colliders.push_back(MakeAABB(Vec3(-25.0f, terrainHeight(-25.0f, -25.0f) + 2.0f, -25.0f),
		Vec3(2.0f, 2.0f, 2.0f)));
	
	
	const float mapMin = -25.0f;
	const float mapMax = 75.0f;
	const float wall = 1.0f;// wall thickness
	const float low = -100.0f;
	const float high =100.0f;

	//boarders around the map 
	colliders.push_back(MakeAABBMinMax(Vec3(mapMin - wall, low, mapMin - wall),Vec3(mapMin,high, mapMax + wall))); // west  (-x)
	colliders.push_back(MakeAABBMinMax(Vec3(mapMax ,low, mapMin - wall), Vec3(mapMax + wall, high, mapMax + wall))); // east  (+x)
	colliders.push_back(MakeAABBMinMax(Vec3(mapMin - wall, low, mapMin - wall), Vec3(mapMax + wall, high, mapMin))); // south (-z)
	colliders.push_back(MakeAABBMinMax(Vec3(mapMin - wall, low, mapMax),Vec3(mapMax + wall, high, mapMax + wall))); // north (+z)
	
	float t = 0.0f;
	while (1) {
		
		window.processMessages();
		if (window.keys[VK_ESCAPE]) break;
		
		float dt = timer.dt();   // call once per frame: dt() resets the timer
		t += dt;
		fpsCounter.update(dt);
		
		// updates 
		camera.update(dt,window, colliders);
		sun.update(window,dt);
		trex.update(dt,&sun);
		
		Matrix v = camera.getLookAtMatrix();
		cbData.VP = p * v;
		core.beginFrame();
		core.beginRenderPass();
		sun.upload(&core);
		cb.beginFrame(core.frameIndex());
		
		Matrix w = Matrix();
		
		terrain.draw(&core,&shaders, GroundTexture ,cbData.VP, w, &sun);
		grass.draw(&core, &shaders, cbData.VP,t, &sun);
		trex.draw(&core, &shaders, cbData.VP, &sun);
		flowers.draw(&core, &shaders, cbData.VP,&sun);
		
		shaders.apply(&core, "StaticAlpha");
		cbData.W = tree.world;
		D3D12_GPU_VIRTUAL_ADDRESS address = cb.push(&cbData, sizeof(StaticMeshCB));
		core.getCommandList()->SetGraphicsRootConstantBufferView(0, address);
		sun.bind(&core);
		tree.mesh->draw(&core, &shaders, "StaticAlpha");
		
		skybox.draw(&core, &shaders, p,v, &sun);

		core.finishFrame();
	}
	core.flushGraphicsQueue();
	grass.free();
	terrain.free();
	skybox.free();
	//Trex.free(); add later
	return 0;
}
