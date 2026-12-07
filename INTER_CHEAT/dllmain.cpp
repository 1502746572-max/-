// dllmain.cpp : 定义 DLL 应用程序的入口点。
#include "base.h"



static ID3D11Device* g_pd3dDevice = nullptr;
static ID3D11DeviceContext* g_pd3dDeviceContext = nullptr;
static IDXGISwapChain* g_pSwapChain = nullptr;
static ID3D11RenderTargetView* g_mainRenderTargetView = nullptr;




BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    {
        AllocConsole();
        freopen("CONOUT$", "w+t", stdout);
        freopen("CONIN$", "r+t", stderr);
        CloseHandle(CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)DX11Hook , NULL, 0, NULL));
    }
   
    return TRUE;

}

