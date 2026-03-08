#include <iostream>
#include <filesystem>

#include "Function/RHI/D3D12RHI.h"
#include "Function/Scene/Scene.h"

#pragma comment(lib,"d3d12.lib")
#pragma comment(lib,"dxgi.lib")
#pragma comment(lib,"d3dcompiler.lib")
#pragma comment(lib,"winmm.lib")
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")

static LPCTSTR sWindowClassName = L"Direct3D12RenderWindow";
static LPCTSTR sWindowTitle = L"PBR";

LRESULT CALLBACK WindowProc(HWND hwnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	switch (Msg)
	{
	case WM_CLOSE:
		PostQuitMessage(0);
		break;
	}
	return DefWindowProc(hwnd, Msg, wParam, lParam);
}

static void SetWorkDirToSourceParent()
{
	std::filesystem::path CurrentPath(__FILE__);
	std::filesystem::path ProjectPath = CurrentPath.parent_path().parent_path();
	if (SetCurrentDirectory(ProjectPath.c_str()))
	{
		TCHAR actualDir[MAX_PATH];
		GetCurrentDirectory(MAX_PATH, actualDir);
		std::wcout << L"Successfully set WorkDir to: " << actualDir << std::endl;
	}
	else std::cerr << "Failed to set working directory!" << std::endl;
}

INT WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, INT nCmdShow)
{
	SetWorkDirToSourceParent();
	
	WNDCLASSEX WndClassEx;
	WndClassEx.cbSize = sizeof(WNDCLASSEX);
	WndClassEx.style = CS_HREDRAW | CS_VREDRAW;
	WndClassEx.lpfnWndProc = WindowProc;
	WndClassEx.cbClsExtra = NULL;
	WndClassEx.cbWndExtra = NULL;
	WndClassEx.hInstance = hInstance;
	WndClassEx.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
	WndClassEx.hIconSm = LoadIcon(nullptr, IDI_APPLICATION);
	WndClassEx.hCursor = LoadCursor(nullptr, IDC_ARROW);
	WndClassEx.hbrBackground = nullptr;
	WndClassEx.lpszClassName = sWindowClassName;
	WndClassEx.lpszMenuName = nullptr;
	if (!RegisterClassEx(&WndClassEx))
	{
		MessageBox(nullptr, L"Error registering class", L"Error", MB_OK | MB_ICONERROR);
		return EXIT_FAILURE;
	}
	
	RECT rect;
	rect.left = 0;
	rect.top = 0;
	rect.right = 1280;
	rect.bottom = 720;
	AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
	
	HWND hwnd = CreateWindowEx(
		NULL,
		sWindowClassName, sWindowTitle,
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT,
		rect.right - rect.left, rect.bottom - rect.top,
		nullptr,
		nullptr,
		hInstance,
		nullptr);
	
	if (!hwnd)
	{
		MessageBox(nullptr, L"Error creating window", L"Error", MB_OK | MB_ICONERROR);
		return EXIT_FAILURE;
	}
	
	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);
	InitializeDirect3D12(hwnd, 1280, 720);
	InitScene(1280, 720);
	
	MSG msg;
	DWORD LastTime = timeGetTime();
	while (true)
	{
		ZeroMemory(&msg, sizeof(MSG));
		if (PeekMessage(&msg, nullptr, NULL, NULL, PM_REMOVE))
		{
			if (msg.message == WM_QUIT) break;
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		else
		{
			DWORD CurrentTime = timeGetTime();
			DWORD DeltaTime = CurrentTime - LastTime;
			LastTime = CurrentTime;
			float DeltaTimeSec = static_cast<float>(DeltaTime) / 1000.f;
			
			WaitForPreviousFrame();
			RenderOneFrame(DeltaTimeSec);
			Direct3DSwapBuffers();
		}
	}
	
	CleanUpDirect3D12();
	return 0;
}