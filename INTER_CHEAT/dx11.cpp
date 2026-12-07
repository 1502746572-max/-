#include "dx11.h"
#include "game.h"

typedef HRESULT(WINAPI* Present)(IDXGISwapChain* This, UINT SyncInterval, UINT Flags);
typedef LRESULT(WINAPI* WndProc)(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
typedef HRESULT(WINAPI* Resize)(IDXGISwapChain* This, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags);


static ID3D11Device* g_pd3dDevice                     = nullptr;
static ID3D11DeviceContext* g_pd3dDeviceContext       = nullptr;
static IDXGISwapChain* g_pSwapChain                   = nullptr;
static ID3D11RenderTargetView* g_mainRenderTargetView = nullptr;
static bool Is = true;

HWND g_hWnd            = nullptr;
DWORD64* Vtb           = nullptr;
Present oPresent       = nullptr;
WndProc oWndProc       = nullptr;
Resize oResize         = nullptr;
void GetDx11Prt(IDXGISwapChain* This);

HRESULT STDMETHODCALLTYPE Init(IDXGISwapChain* This, UINT SyncInterval, UINT Flags);

HRESULT STDMETHODCALLTYPE hkPresent(IDXGISwapChain* This, UINT SyncInterval, UINT Flags)
{
	POINT Point{};
	RECT Rect{};
	GetClientRect(g_hWnd, &Rect);
	ClientToScreen(g_hWnd, &Point);
	g_size = ImVec2((float)Rect.right, (float)Rect.bottom);
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	//获取鼠标位置 同步到imgui中
	ImGuiIO& io = ImGui::GetIO();
	POINT MousePos;
	GetCursorPos(&MousePos);
	ScreenToClient(g_hWnd, &MousePos);
	io.MousePos.x = (float)MousePos.x; -Point.x;
	io.MousePos.y = (float)MousePos.y; -Point.y;
	if (GetAsyncKeyState(VK_LBUTTON))                                           
	{
		io.MouseDown[0] = true;
		io.MouseClicked[0] = true;
		io.MouseClickedPos[0].x = io.MousePos.x;
		io.MouseClickedPos[0].y = io.MousePos.y;
		//printf("x=%.f y=%.f\n", io.MousePos.x, io.MousePos.y);
	}
	else
		io.MouseDown[0] = false;


	Game::Fun();
	
	/*ImGui::Begin("INTER_CHEAT");

	Game::Fun();

	ImGui::End();

	ImGui::EndFrame();*/

	ImGui::Render();
	g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, nullptr);
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

	return oPresent(This, SyncInterval, Flags);
}                                



HRESULT WINAPI hkResize(IDXGISwapChain* This, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags)
{
	if (g_pd3dDevice)
	{
		g_pd3dDevice->Release();
		g_pd3dDevice = nullptr;
		g_mainRenderTargetView->Release();

		ImGui_ImplDX11_Shutdown();

		Vtb[8] = (DWORD64)Init;
	}
	return oResize(This, BufferCount, Width, Height, NewFormat, SwapChainFlags);
}
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT WINAPI hkWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
		return true;

	return CallWindowProcA(oWndProc, hWnd, msg, wParam, lParam);
}
bool inited = false;
HRESULT STDMETHODCALLTYPE my_Present(IDXGISwapChain* This, UINT SyncInterval, UINT Flags)
{
	if(!inited)
	{
		g_pSwapChain = This;
		g_pSwapChain->GetDevice(__uuidof(g_pd3dDevice), (void**)&g_pd3dDevice);
		g_pd3dDevice->GetImmediateContext(&g_pd3dDeviceContext);

		DXGI_SWAP_CHAIN_DESC sd;
		g_pSwapChain->GetDesc(&sd);
		g_hWnd = sd.OutputWindow;

		ID3D11Texture2D* pBackBuffer;
		g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
		g_pd3dDevice->CreateRenderTargetView(pBackBuffer, NULL, &g_mainRenderTargetView);
		pBackBuffer->Release();

		oWndProc = (WndProc)SetWindowLongPtrA(g_hWnd, GWLP_WNDPROC, (LONG_PTR)hkWndProc);

		ImGui::CreateContext();// Create context

		ImGui_ImplWin32_Init(g_hWnd);
		ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);
		inited = true;
	}

	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();

	ImGui::NewFrame();


	/*ImGui::Begin("INTER_CHEAT");

	ImGui::End();

	ImGui::EndFrame();*/

	ImGui::Render();
	g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, nullptr);
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
	/*ImGui::StyleColorsDark();*/

	return oPresent(This, SyncInterval, Flags);
}

HRESULT STDMETHODCALLTYPE Init(IDXGISwapChain* This, UINT SyncInterval, UINT Flags)
{

	GetDx11Prt(This);
	DXGI_SWAP_CHAIN_DESC sd;
	g_pSwapChain->GetDesc(&sd);
	g_hWnd = sd.OutputWindow;
	if (Is)
	{
		Is = false;
		oWndProc = (WndProc)SetWindowLongPtrA(g_hWnd, GWLP_WNDPROC, (LONG_PTR)hkWndProc);

		ImGui::CreateContext();// Create context
		ImGuiIO& io = ImGui::GetIO(); (void)io;
		io.IniFilename = nullptr;
		io.LogFilename = nullptr;
		ImFont* font = io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\msyhbd.ttc", 18.0f, nullptr, io.Fonts->GetGlyphRangesChineseFull());
		BokehBoneTextsize = io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\msyhbd.ttc", 12.0f, nullptr, io.Fonts->GetGlyphRangesChineseFull());
		PlaynameTextsize = io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\msyhbd.ttc", 12.0f, nullptr, io.Fonts->GetGlyphRangesChineseFull());
		ImGui::StyleColorsDark();

		ImGui_ImplWin32_Init(g_hWnd);
		
	}
	

	
	ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);
	Vtb[8] = (DWORD64)hkPresent;
	return oPresent(This, SyncInterval, Flags);
}

void GetDx11Prt(IDXGISwapChain* This)
{
	g_pSwapChain = This;
	g_pSwapChain->GetDevice(__uuidof(g_pd3dDevice), (void**)&g_pd3dDevice);
	g_pd3dDevice->GetImmediateContext(&g_pd3dDeviceContext);

	ID3D11Texture2D* pBackBuffer;
	//HRESULT hr = g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
	//if (SUCCEEDED(hr))
	//{
	//	hr = g_pd3dDevice->CreateRenderTargetView(pBackBuffer, NULL, &g_mainRenderTargetView);
	//	if (FAILED(hr))
	//	{
	//		// 处理 CreateRenderTargetView 失败的情况
	//	}
	//	pBackBuffer->Release();
	//}
	///*
	g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
	g_pd3dDevice->CreateRenderTargetView(pBackBuffer, NULL, &g_mainRenderTargetView);
	pBackBuffer->Release();

}

void DX11Hook()
{
	g_hWnd = FindWindowA("SDL_app", "反恐精英：全球攻势");
	GetWindowThreadProcessId(g_hWnd, &g_pid);
	//printf("pid:%d\n", g_pid);
	g_handle = OpenProcess(PROCESS_ALL_ACCESS, true, g_pid);
	/*printf("handle:%d\n", g_handle);*/
	clientAddr = GetModule(g_pid, L"client.dll");
	//printf("clientAddr:%p\n", clientAddr);
	DXGI_SWAP_CHAIN_DESC sd;
	ZeroMemory(&sd, sizeof(sd));
	sd.BufferCount = 2;
	sd.BufferDesc.Width = 0;
	sd.BufferDesc.Height = 0;
	sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	sd.BufferDesc.RefreshRate.Numerator = 60;
	sd.BufferDesc.RefreshRate.Denominator = 1;
	sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
	sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	sd.OutputWindow = g_hWnd;
	sd.SampleDesc.Count = 1;
	sd.SampleDesc.Quality = 0;
	sd.Windowed = TRUE;
	sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	UINT createDeviceFlags = 0;

	D3D_FEATURE_LEVEL featureLevel;
	const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0, };
	if (D3D11CreateDeviceAndSwapChain(nullptr, 
		D3D_DRIVER_TYPE_HARDWARE, 
		nullptr, 
		createDeviceFlags,
		featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, nullptr, &featureLevel, nullptr) != S_OK)
	{
		return;
	}

	Vtb = *(DWORD64**)g_pSwapChain;
	DWORD Protect;
	VirtualProtect(Vtb, 1, PAGE_EXECUTE_READWRITE, &Protect);

	oPresent = (Present)Vtb[8];
	Vtb[8] = (DWORD64)Init;
	oResize = (Resize)Vtb[13];
	Vtb[13] = (DWORD64)hkResize;


	g_pSwapChain->Release();
}