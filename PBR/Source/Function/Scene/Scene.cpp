#include "Scene.h"
#include "Function/RHI/D3D12RHI.h"
#include "Function/FrameBuffer/FrameBuffer.h"
#include "Function/Node/Node.h"
#include "Function/Camera/Camera.h"
#include "Function/Material/Material.h"
#include "Function/Captures/Captures.h"

FrameBuffer* gHDRFBO = nullptr;
Node* gNode = nullptr;
Node* gFSQNode=nullptr;
Node* gSkyBoxNode=nullptr;
DirectX::XMMATRIX gProjectionMatrix;
Camera gMainCamera;
ID3D12Resource* sHDRICubeMap = nullptr;
ID3D12Resource* sDiffuseIrradianceCubeMap=nullptr;
ID3D12Resource* sPrefilteredColorCubeMap=nullptr;
ID3D12Resource* sBRDFLUT=nullptr;

void InitSphere(ID3D12GraphicsCommandList* inCommandList)
{
	gNode = new Node;
	StaticMeshComponent* staticMesh = new StaticMeshComponent;
	staticMesh->InitFromFile2(inCommandList, "Resource/Model/DamagedHelmet.staticmesh");
	Material* material = new Material(L"Resource/Shader/pbr_1_vs.hlsl", L"Resource/Shader/pbr_1_ps.hlsl");
	material->SetCullMode(D3D12_CULL_MODE_FRONT);
	material->SetTextureCube(0, DXGI_FORMAT_R32G32B32A32_FLOAT, sDiffuseIrradianceCubeMap);
	material->SetTextureCube(1, DXGI_FORMAT_R32G32B32A32_FLOAT, sPrefilteredColorCubeMap,5);
	material->SetTexture(2, DXGI_FORMAT_R32G32_FLOAT, sBRDFLUT);

	DXGI_FORMAT dxFormat = DXGI_FORMAT_UNKNOWN;
	ID3D12Resource* texture = CreateTexture2D(inCommandList, L"Resource/Image/DamagedHelmet/Albedo.jpg", dxFormat);
	material->SetTexture(3, dxFormat, texture);
	texture = CreateTexture2D(inCommandList, L"Resource/Image/DamagedHelmet/AO.jpg", dxFormat);
	material->SetTexture(4, dxFormat, texture);
	texture = CreateTexture2D(inCommandList, L"Resource/Image/DamagedHelmet/Emissive.jpg", dxFormat);
	material->SetTexture(5, dxFormat, texture);
	texture = CreateTexture2D(inCommandList, L"Resource/Image/DamagedHelmet/Metallic.png", dxFormat);
	material->SetTexture(6, dxFormat, texture);
	texture = CreateTexture2D(inCommandList, L"Resource/Image/DamagedHelmet/Normal.jpg", dxFormat);
	material->SetTexture(7, dxFormat, texture);
	texture = CreateTexture2D(inCommandList, L"Resource/Image/DamagedHelmet/Roughness.png", dxFormat);
	material->SetTexture(8, dxFormat, texture);
	gNode->mStaticMeshComponent = staticMesh;
	gNode->mStaticMeshComponent->mMaterial = material;
}

void InitSkyBox(ID3D12GraphicsCommandList* inCommandList)
{
	gSkyBoxNode = new Node;
	StaticMeshComponent* staticMesh = new StaticMeshComponent;
	staticMesh->InitFromFile(inCommandList, "Resource/Model/skybox.staticmesh");
	Material* material = new Material(L"Resource/Shader/skybox_vs.hlsl", L"Resource/Shader/skybox_ps.hlsl");
	material->SetCullMode(D3D12_CULL_MODE_NONE);
	material->EnableDepthTest(false);
	material->SetTextureCube(0, DXGI_FORMAT_R32G32B32A32_FLOAT, sHDRICubeMap);
	gSkyBoxNode->mStaticMeshComponent = staticMesh;
	gSkyBoxNode->mStaticMeshComponent->mMaterial = material;
}

void InitToneMapping(ID3D12GraphicsCommandList* inCommandList)
{
	gFSQNode = new Node;
	FullScreenQuadMeshComponent* fsq = new FullScreenQuadMeshComponent;
	fsq->Init(inCommandList);
	gFSQNode->mStaticMeshComponent = fsq;
	Material* material = new Material(L"Resource/Shader/fsq_vs.hlsl", L"Resource/Shader/fsq_ps.hlsl");
	material->SetPrimitiveType(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
	material->SetTexture(0, DXGI_FORMAT_R32G32B32A32_FLOAT, gHDRFBO->mColorBuffer);
	gFSQNode->mStaticMeshComponent->mMaterial = material;
}

void InitScene(int inWidth, int inHeight)
{
	gProjectionMatrix = DirectX::XMMatrixPerspectiveFovLH(
		(45.0f * 3.14f) / 180.0f, static_cast<float>(inWidth) / static_cast<float>(inHeight),
		0.1f, 1000.0f);
	gMainCamera.Init(DirectX::XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f), 
		5.0f, DirectX::XMVectorSet(0.0f, -0.2f, 1.0f, 0.0f));
	gHDRFBO = new FrameBuffer;
	gHDRFBO->SetSize(inWidth, inHeight);
	gHDRFBO->AttachColorBuffer(DXGI_FORMAT_R32G32B32A32_FLOAT);
	gHDRFBO->AttachDepthBuffer();
	RHICommandList rhiCommandList;
	sHDRICubeMap = LoadHDRICubeMapFromFile(rhiCommandList.mCommandList, "Resource/Image/1.hdr",
		512, L"Resource/Shader/skybox_vs.hlsl", L"Resource/Shader/box_capture_ps.hlsl");
	sDiffuseIrradianceCubeMap = CaptureDiffuseIrradiance(rhiCommandList.mCommandList,
		sHDRICubeMap, 32, L"Resource/Shader/skybox_vs.hlsl", L"Resource/Shader/GenerateDiffuseIrradiance_ps.hlsl");
	sPrefilteredColorCubeMap = CapturePrefilteredColor(rhiCommandList.mCommandList,
		sHDRICubeMap, 128, L"Resource/Shader/skybox_vs.hlsl", L"Resource/Shader/CapturePreFilteredColor_ps.hlsl");
	sBRDFLUT = GenerateBRDF(rhiCommandList.mCommandList, 512,
		L"Resource/Shader/fsq_vs.hlsl", L"Resource/Shader/GenerateBRDF_ps.hlsl");
	InitSphere(rhiCommandList.mCommandList);
	InitSkyBox(rhiCommandList.mCommandList);
	InitToneMapping(rhiCommandList.mCommandList);
}

void RenderOneFrame(float inDeltaTime)
{
	gMainCamera.RoundRotate(inDeltaTime, DirectX::XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f), 5.0f, 30.0f);
	DirectX::XMFLOAT4 temp;
	DirectX::XMStoreFloat4(&temp, gMainCamera.mPosition);
	RHICommandList rhiCommandList;

	FrameBufferRT* rt=gHDRFBO->BeginRendering(rhiCommandList.mCommandList);
	// draw skybox
	gSkyBoxNode->SetPosition(temp.x, temp.y, temp.z);
	gSkyBoxNode->Draw(rhiCommandList.mCommandList, gProjectionMatrix, gMainCamera, rt->mColorBuffer.mFormat, rt->mDSBuffer.mFormat);
	// draw material sphere
	gNode->mStaticMeshComponent->mMaterial->SetCameraWorldPosition(temp.x, temp.y, temp.z);
	gNode->Draw(rhiCommandList.mCommandList, gProjectionMatrix, gMainCamera, rt->mColorBuffer.mFormat, rt->mDSBuffer.mFormat);
	gHDRFBO->EndRendering(rhiCommandList.mCommandList);
	delete rt;
	rt=BeginRenderFrame(rhiCommandList.mCommandList);//begin render to swapchain rt
	// tone mapping , hdr -> swapchain
	gFSQNode->Draw(rhiCommandList.mCommandList, gProjectionMatrix, gMainCamera, rt->mColorBuffer.mFormat, rt->mDSBuffer.mFormat);
	EndRenderFrame(rhiCommandList.mCommandList);
	delete rt;
}