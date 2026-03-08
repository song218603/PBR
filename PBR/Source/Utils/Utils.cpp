#include "utils.h"
#include "Function/RHI/D3D12RHI.h"

Mat4UniformBufferData::Mat4UniformBufferData(int inMat4Count)
{
	mMat4Count = inMat4Count;
	mbNeedSyncData = true;
	mResource = nullptr;
}

void Mat4UniformBufferData::SetMat4(int inIndex, void* inMat4)
{
	int offset = inIndex * 16;
	memcpy(mData + offset, inMat4, sizeof(float) * 16);
	mbNeedSyncData = true;
}

void Mat4UniformBufferData::UpdateGPUData()
{
	if (!mbNeedSyncData) return;
	
	if (mResource == nullptr) mResource = GenConstantBuffer(sizeof(mData));
	
	mbNeedSyncData = false;
	UpdateConstantBuffer(mResource, mData, sizeof(mData));
}

Vec4UniformBufferData::Vec4UniformBufferData(int inVec4Count)
{
	mVec4Count = inVec4Count;
	mbNeedSyncData = true;
	mResource = nullptr;
}

void Vec4UniformBufferData::SetVec4(int inIndex, float* inVec4)
{
	int offset = inIndex * 4;
	memcpy(mData + offset, inVec4, sizeof(float) * 4);
	mbNeedSyncData = true;
}

void Vec4UniformBufferData::UpdateGPUData()
{
	if (!mbNeedSyncData) return;
	
	if (mResource == nullptr) mResource = GenConstantBuffer(sizeof(mData));
	
	mbNeedSyncData = false;
	UpdateConstantBuffer(mResource, mData, sizeof(mData));
}

DXGI_FORMAT GetDXGIFormatFromWICFormat(WICPixelFormatGUID& wicFormatGUID)
{
	if (wicFormatGUID == GUID_WICPixelFormat128bppRGBAFloat)			return DXGI_FORMAT_R32G32B32A32_FLOAT;
	else if (wicFormatGUID == GUID_WICPixelFormat64bppRGBAHalf)			return DXGI_FORMAT_R16G16B16A16_FLOAT;
	else if (wicFormatGUID == GUID_WICPixelFormat64bppRGBA)				return DXGI_FORMAT_R16G16B16A16_UNORM;
	else if (wicFormatGUID == GUID_WICPixelFormat32bppRGBA)				return DXGI_FORMAT_R8G8B8A8_UNORM;
	else if (wicFormatGUID == GUID_WICPixelFormat32bppBGRA)				return DXGI_FORMAT_B8G8R8A8_UNORM;
	else if (wicFormatGUID == GUID_WICPixelFormat32bppBGR)				return DXGI_FORMAT_B8G8R8X8_UNORM;
	else if (wicFormatGUID == GUID_WICPixelFormat32bppRGBA1010102XR)	return DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM;
	else if (wicFormatGUID == GUID_WICPixelFormat32bppRGBA1010102)		return DXGI_FORMAT_R10G10B10A2_UNORM;
	else if (wicFormatGUID == GUID_WICPixelFormat16bppBGRA5551)			return DXGI_FORMAT_B5G5R5A1_UNORM;
	else if (wicFormatGUID == GUID_WICPixelFormat16bppBGR565)			return DXGI_FORMAT_B5G6R5_UNORM;
	else if (wicFormatGUID == GUID_WICPixelFormat32bppGrayFloat)		return DXGI_FORMAT_R32_FLOAT;
	else if (wicFormatGUID == GUID_WICPixelFormat16bppGrayHalf)			return DXGI_FORMAT_R16_FLOAT;
	else if (wicFormatGUID == GUID_WICPixelFormat16bppGray)				return DXGI_FORMAT_R16_UNORM;
	else if (wicFormatGUID == GUID_WICPixelFormat8bppGray)				return DXGI_FORMAT_R8_UNORM;
	else if (wicFormatGUID == GUID_WICPixelFormat8bppAlpha)				return DXGI_FORMAT_A8_UNORM;
	else																return DXGI_FORMAT_UNKNOWN;
}

WICPixelFormatGUID GetConvertToWICFormat(WICPixelFormatGUID& wicFormatGUID)
{
	if (wicFormatGUID == GUID_WICPixelFormatBlackWhite)					return GUID_WICPixelFormat8bppGray;
	else if (wicFormatGUID == GUID_WICPixelFormat1bppIndexed)			return GUID_WICPixelFormat32bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat2bppIndexed)			return GUID_WICPixelFormat32bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat4bppIndexed)			return GUID_WICPixelFormat32bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat8bppIndexed)			return GUID_WICPixelFormat32bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat2bppGray)				return GUID_WICPixelFormat8bppGray;
	else if (wicFormatGUID == GUID_WICPixelFormat4bppGray)				return GUID_WICPixelFormat8bppGray;
	else if (wicFormatGUID == GUID_WICPixelFormat16bppGrayFixedPoint)	return GUID_WICPixelFormat16bppGrayHalf;
	else if (wicFormatGUID == GUID_WICPixelFormat32bppGrayFixedPoint)	return GUID_WICPixelFormat32bppGrayFloat;
	else if (wicFormatGUID == GUID_WICPixelFormat16bppBGR555)			return GUID_WICPixelFormat16bppBGRA5551;
	else if (wicFormatGUID == GUID_WICPixelFormat32bppBGR101010)		return GUID_WICPixelFormat32bppRGBA1010102;
	else if (wicFormatGUID == GUID_WICPixelFormat24bppBGR)				return GUID_WICPixelFormat32bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat24bppRGB)				return GUID_WICPixelFormat32bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat32bppPBGRA)			return GUID_WICPixelFormat32bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat32bppPRGBA)			return GUID_WICPixelFormat32bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat48bppRGB)				return GUID_WICPixelFormat64bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat48bppBGR)				return GUID_WICPixelFormat64bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat64bppBGRA)				return GUID_WICPixelFormat64bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat64bppPRGBA)			return GUID_WICPixelFormat64bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat64bppPBGRA)			return GUID_WICPixelFormat64bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat48bppRGBFixedPoint)	return GUID_WICPixelFormat64bppRGBAHalf;
	else if (wicFormatGUID == GUID_WICPixelFormat48bppBGRFixedPoint)	return GUID_WICPixelFormat64bppRGBAHalf;
	else if (wicFormatGUID == GUID_WICPixelFormat64bppRGBAFixedPoint)	return GUID_WICPixelFormat64bppRGBAHalf;
	else if (wicFormatGUID == GUID_WICPixelFormat64bppBGRAFixedPoint)	return GUID_WICPixelFormat64bppRGBAHalf;
	else if (wicFormatGUID == GUID_WICPixelFormat64bppRGBFixedPoint)	return GUID_WICPixelFormat64bppRGBAHalf;
	else if (wicFormatGUID == GUID_WICPixelFormat64bppRGBHalf)			return GUID_WICPixelFormat64bppRGBAHalf;
	else if (wicFormatGUID == GUID_WICPixelFormat48bppRGBHalf)			return GUID_WICPixelFormat64bppRGBAHalf;
	else if (wicFormatGUID == GUID_WICPixelFormat128bppPRGBAFloat)		return GUID_WICPixelFormat128bppRGBAFloat;
	else if (wicFormatGUID == GUID_WICPixelFormat128bppRGBFloat)		return GUID_WICPixelFormat128bppRGBAFloat;
	else if (wicFormatGUID == GUID_WICPixelFormat128bppRGBAFixedPoint)	return GUID_WICPixelFormat128bppRGBAFloat;
	else if (wicFormatGUID == GUID_WICPixelFormat128bppRGBFixedPoint)	return GUID_WICPixelFormat128bppRGBAFloat;
	else if (wicFormatGUID == GUID_WICPixelFormat32bppRGBE)				return GUID_WICPixelFormat128bppRGBAFloat;
	else if (wicFormatGUID == GUID_WICPixelFormat32bppCMYK)				return GUID_WICPixelFormat32bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat64bppCMYK)				return GUID_WICPixelFormat64bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat40bppCMYKAlpha)		return GUID_WICPixelFormat64bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat80bppCMYKAlpha)		return GUID_WICPixelFormat64bppRGBA;

#if (_WIN32_WINNT >= _WIN32_WINNT_WIN8) || defined(_WIN7_PLATFORM_UPDATE)
	else if (wicFormatGUID == GUID_WICPixelFormat32bppRGB)				return GUID_WICPixelFormat32bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat64bppRGB)				return GUID_WICPixelFormat64bppRGBA;
	else if (wicFormatGUID == GUID_WICPixelFormat64bppPRGBAHalf)		return GUID_WICPixelFormat64bppRGBAHalf;
#endif

	else																return GUID_WICPixelFormatDontCare;
}
int GetDXGIFormatBitsPerPixel(DXGI_FORMAT& dxgiFormat)
{
	if (dxgiFormat == DXGI_FORMAT_R32G32B32A32_FLOAT)					return 128;
	else if (dxgiFormat == DXGI_FORMAT_R16G16B16A16_FLOAT)				return 64;
	else if (dxgiFormat == DXGI_FORMAT_R16G16B16A16_UNORM)				return 64;
	else if (dxgiFormat == DXGI_FORMAT_R8G8B8A8_UNORM)					return 32;
	else if (dxgiFormat == DXGI_FORMAT_B8G8R8A8_UNORM)					return 32;
	else if (dxgiFormat == DXGI_FORMAT_B8G8R8X8_UNORM)					return 32;
	else if (dxgiFormat == DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM)		return 32;

	else if (dxgiFormat == DXGI_FORMAT_R10G10B10A2_UNORM)				return 32;
	else if (dxgiFormat == DXGI_FORMAT_B5G5R5A1_UNORM)					return 16;
	else if (dxgiFormat == DXGI_FORMAT_B5G6R5_UNORM)					return 16;
	else if (dxgiFormat == DXGI_FORMAT_R32_FLOAT)						return 32;
	else if (dxgiFormat == DXGI_FORMAT_R16_FLOAT)						return 16;
	else if (dxgiFormat == DXGI_FORMAT_R16_UNORM)						return 16;
	else if (dxgiFormat == DXGI_FORMAT_R8_UNORM)						return 8;
	else if (dxgiFormat == DXGI_FORMAT_A8_UNORM)						return 8;
}

ImageData* LoadImageDataFromFile(LPCWSTR filename)
{
	HRESULT hr;
	static IWICImagingFactory* wicFactory;
	IWICBitmapDecoder* wicDecoder = NULL;
	IWICBitmapFrameDecode* wicFrame = NULL;
	IWICFormatConverter* wicConverter = NULL;

	DXGI_FORMAT dxgiFormat=DXGI_FORMAT_UNKNOWN;
	int imageWidth = 0, imageHeight = 0;
	int bpp = 0;
	int bpr = 0;
	BYTE* pixelData = nullptr;
	int pixelDataLen = 0;

	bool imageConverted = false;

	if (wicFactory == NULL)
		{
		CoInitialize(NULL);
		hr = CoCreateInstance(
			CLSID_WICImagingFactory,
			NULL,
			CLSCTX_INPROC_SERVER,
			IID_PPV_ARGS(&wicFactory)
		);
		if (FAILED(hr)) return nullptr;
	}

	hr = wicFactory->CreateDecoderFromFilename(
		filename,                        // Image we want to load in
		NULL,                            // This is a vendor ID, we do not prefer a specific one so set to null
		GENERIC_READ,                    // We want to read from this file
		WICDecodeMetadataCacheOnLoad,    // We will cache the metadata right away, rather than when needed, which might be unknown
		&wicDecoder                      // the wic decoder to be created
	);
	if (FAILED(hr)) return nullptr;
	
	hr = wicDecoder->GetFrame(0, &wicFrame);
	if (FAILED(hr)) return nullptr;
	
	WICPixelFormatGUID pixelFormat;
	hr = wicFrame->GetPixelFormat(&pixelFormat);
	if (FAILED(hr)) return nullptr;
	
	UINT textureWidth, textureHeight;
	hr = wicFrame->GetSize(&textureWidth, &textureHeight);
	if (FAILED(hr)) return nullptr;
	
	dxgiFormat = GetDXGIFormatFromWICFormat(pixelFormat);
	
	if (dxgiFormat == DXGI_FORMAT_UNKNOWN)
	{
		WICPixelFormatGUID convertToPixelFormat = GetConvertToWICFormat(pixelFormat);

		if (convertToPixelFormat == GUID_WICPixelFormatDontCare) return 0;

		dxgiFormat = GetDXGIFormatFromWICFormat(convertToPixelFormat);

		hr = wicFactory->CreateFormatConverter(&wicConverter);
		if (FAILED(hr)) return nullptr;

		BOOL canConvert = FALSE;
		hr = wicConverter->CanConvert(pixelFormat, convertToPixelFormat, &canConvert);
		if (FAILED(hr) || !canConvert) return nullptr;

		hr = wicConverter->Initialize(wicFrame, convertToPixelFormat, WICBitmapDitherTypeErrorDiffusion, 0, 0, WICBitmapPaletteTypeCustom);
		if (FAILED(hr)) return nullptr;

		imageConverted = true;
	}

	int bitsPerPixel = GetDXGIFormatBitsPerPixel(dxgiFormat);
	imageWidth = textureWidth;
	imageHeight = textureHeight;
	bpp = bitsPerPixel;
	bpr = (textureWidth * bitsPerPixel) / 8;
	pixelDataLen = bpr * textureHeight;

	pixelData = (BYTE*)malloc(pixelDataLen);

	if (imageConverted)
	{
		hr = wicConverter->CopyPixels(0, bpr, pixelDataLen, pixelData);
		if (FAILED(hr)) return nullptr;
	}
	else
	{
		hr = wicFrame->CopyPixels(0, bpr, pixelDataLen, pixelData);
		if (FAILED(hr)) return nullptr;
	}
	ImageData* ret = new ImageData;
	ret->mDXGI_FORMAT = dxgiFormat;
	ret->mImageWidth = imageWidth;
	ret->mImageHeight = imageHeight;
	ret->mPixelData = pixelData;
	ret->mPixelDataLen = pixelDataLen;
	ret->mBPR = bpr;
	ret->mBPP = bpp;
	return ret;
}