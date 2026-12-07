#pragma once

#include <iostream>
#include <Windows.h>
#include "ImGui/imgui.h"

#include "dx11.h"
#include <d3d11.h>
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"

#include "ImGui/imgui_internal.h"
#include <Windows.h>
#include <iostream>



#pragma comment(lib,"d3d11.lib")
#include <tchar.h>
#include<dwmapi.h>
#pragma comment(lib,"dwmapi.lib")
#include <tlhelp32.h>

#include "game.h"
#include "menu.h"

using namespace std;
inline HWND g_hwnd;
inline DWORD g_pid;
inline HANDLE g_handle;
inline char* clientAddr;

inline ImVec2 g_size;


inline char* GetModule(DWORD PID, const wchar_t* 模块名称)
{
    HANDLE handle = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, PID);
    if (handle == INVALID_HANDLE_VALUE)
    {
        return nullptr;
    }

    MODULEENTRY32 module_info;
    ZeroMemory(&module_info, sizeof(module_info));
    module_info.dwSize = sizeof(module_info);

    bool ret = Module32First(handle, &module_info);
    if (!ret)
    {
        return nullptr;
    }

    do
    {
        //判断模块名是否相等
        if (wcscmp(模块名称, module_info.szModule) == 0)
        {
            //如果找到了就打印模块的地址 并返回该模块的地址
            //printf("%ws %llx\n", module_info.szModule, module_info.modBaseAddr);
            CloseHandle(handle);
            return (char*)(module_info.modBaseAddr);
        }
    } while (Module32Next(handle, &module_info));

    CloseHandle(handle);
    return nullptr;
}


inline ImFont* BokehBoneTextsize;
inline ImFont* PlaynameTextsize;


inline bool Read(LPVOID lpBaseAddress, LPVOID lpBuffer, SIZE_T nSize) {
  /*  printf("handle:%x\n", g_handle);*/
	if(!ReadProcessMemory(g_handle, lpBaseAddress, lpBuffer, nSize, nullptr))
		return false;
	return true;
}
inline bool Write(LPVOID lpBaseAddress, LPVOID lpBuffer, SIZE_T nSize) {
	if (!ReadProcessMemory(g_handle, lpBaseAddress, lpBuffer, nSize, nullptr))
		return false;
	return true;
}