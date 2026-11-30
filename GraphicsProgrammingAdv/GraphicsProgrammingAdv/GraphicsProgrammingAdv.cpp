#include "Window.hpp"
#include "Core.h"
#include "Maths.hpp"
#include "fstream"
#include "GamesEngineeringBase.h"
#include "PSOManager.hpp"
#include "Mesh.hpp"
#include "sstream"

extern "C" {
	_declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
}

struct alignas(16) ConstantBuffer1
{
	float time;
};

class clipspaceTriange
{
	struct PRIM_VERTEX
	{
		Vec3 position;
		Colour colour;
	};
public:
	
	/*PRIM_VERTEX vertices[3] = {
		{ Vec3(0, 1.0f, 0),      Colour(0, 1.0f, 0) },
		{ Vec3(-1.0f, -1.0f, 0), Colour(1.0f, 0, 0) },
		{ Vec3(1.0f, -1.0f, 0),  Colour(0, 0, 1.0f) }
	};*/
	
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
};

class ScreenPrimativeToDraw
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
	if (FAILED(hr))
	{
		MessageBoxA(NULL, status ? (char*)status->GetBufferPointer() : "Shader file missing or empty", entry, 0);
		exit(0);
	}
	return blob;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	Window window;
	window.CreateWindoww(800, 600, "My window");

	GamesEngineeringBase::Timer timer;
	Core core;
	core.init(window.hwnd, 800, 600);

	// ---- Plane geometry (uploads to the GPU, so do it before the loop) ----
	Cube cube;
	cube.init(&core);
	
	Sphere sphere;
	sphere.init(&core);

	// ---- Static mesh shaders + PSO ----
	ID3DBlob* staticVS = compileShader(ScreenPrimativeToDraw::read("./StaticVertexShader.txt"), "VS", "vs_5_0");
	ID3DBlob* staticPS = compileShader(ScreenPrimativeToDraw::read("./StaticPixelShader"), "PS", "ps_5_0");
	PSOManager psos;
	psos.createPSO(&core, "StaticModel", staticVS, staticPS, VertexLayoutCache::getStaticLayout());

	// ---- Constant buffer for W and VP (one slot per frame) ----
	CBuffer cb;
	cb.init(&core, sizeof(StaticMeshCB), 2);
	StaticMeshCB cbData;
	

	Matrix p = Matrix::PerspectiveMatrix(90.0f * (float)M_PI / 180.0f, 800.0f / 600.0f, 0.1f, 100.0f);
	Matrix planeWorld;   // identity: plane at the origin
	float t = 0.0f;

	while (1) {
		window.processMessages();
		if (window.keys[VK_ESCAPE])
		{
			break;
		}

		t += timer.dt();

		// Rotating camera (Geometry slides, page 25)
		Vec3 from = Vec3(10 * cosf(t), 5, 10 * sinf(t));
		Matrix v = Matrix::lookAt(from, Vec3(0, 1, 0), Vec3(0, 1, 0));

		cbData.W = planeWorld;
		cbData.VP = p * v;   // P * V: column-vector convention, same as the rasterizer

		core.beginFrame();
		core.beginRenderPass();
		psos.bind(&core, "StaticModel");

		cb.update(&cbData, sizeof(StaticMeshCB), core.frameIndex());
		// Root parameter 0 = CBV b0, vertex shader (set up in Core::init)
		core.getCommandList()->SetGraphicsRootConstantBufferView(0, cb.getGPUAddress(core.frameIndex()));

		cube.draw(&core);
		core.finishFrame();
	}
	core.flushGraphicsQueue();
	cube.free();
	return 0;
}