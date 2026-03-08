#pragma once
#include "Utils/Utils.h"
#include "Function/RHI/D3D12RHI.h"
ID3D12Resource* LoadHDRICubeMapFromFile(ID3D12GraphicsCommandList *inCommandList, const char* inFilePath,int inCubeMapResolution,
    LPCTSTR inVSFilePath = L"Resource/Shader/SkyBoxvs.hlsl", LPCTSTR inFSFilePath = L"Resource/Shader/Texture2D2CubeMap.hlsl");
ID3D12Resource* CaptureDiffuseIrradiance(ID3D12GraphicsCommandList* inCommandList, ID3D12Resource* inSrcCubeMap,int inCubeMapResolution,
    LPCTSTR inVSFilePath = L"Resource/Shader/SkyBoxvs.hlsl", LPCTSTR inFSFilePath = L"Resource/Shader/CaptureDiffuseIrradiance.hlsl");
ID3D12Resource* CapturePrefilteredColor(ID3D12GraphicsCommandList* inCommandList, ID3D12Resource* inSrcCubeMap, int inCubeMapResolution,
    LPCTSTR inVSFilePath = L"Resource/Shader/SkyBoxvs.hlsl", LPCTSTR inFSFilePath = L"Resource/Shader/CapturePrefilteredColor.hlsl");
ID3D12Resource* GenerateBRDF(ID3D12GraphicsCommandList* inCommandList, int inResolution=512, LPCTSTR inVSFilePath = L"Resource/Shader/fsqvs.hlsl", LPCTSTR inFSFilePath = L"Resource/SHader/CaptureBRDF.hlsl");