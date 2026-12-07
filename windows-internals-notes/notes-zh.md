# Windows 底层技术笔记 · PE / 注入 / Hook / 矩阵投影 / Overlay

> 这份笔记只讲原理和通用做法，用于进程分析、性能叠加层（overlay）、无障碍辅助这类正当场景。
> 所有示例都针对**自己编写的程序**，不针对任何第三方软件。

---

## 一、PE 结构与 DLL 加载流程

### 1.1 PE 长什么样

一个 PE 文件从磁盘映射到内存，本质上就是把「文件布局」翻译成「内存布局」：

```
DOS Header (e_lfanew →)
  └─ PE Signature "PE\0\0"
      ├─ File Header        机器类型、节区数量、可选头大小
      ├─ Optional Header    ImageBase、AddressOfEntryPoint、SizeOfImage、
      │                     SectionAlignment / FileAlignment、DataDirectory[16]
      └─ Section Headers    .text / .rdata / .data / .reloc / .rsrc
```

几个必须记住的字段：

| 字段 | 作用 |
| --- | --- |
| `ImageBase` | 首选加载基址；实际加载地址可能不同（ASLR） |
| `AddressOfEntryPoint` | RVA，入口点（DLL 是 `DllMain`） |
| `SizeOfImage` | 映射到内存需要多大（按 SectionAlignment 对齐） |
| `DataDirectory` | 导出表、导入表、重定位表、TLS 表等的位置 |
| `SectionAlignment` vs `FileAlignment` | 内存按 4KB 对齐，文件按 512B 对齐——**这是手工映射最容易错的地方** |

### 1.2 导入表与 IAT

程序调用 `MessageBoxW` 时，编译产物里不是直接 call 到 user32 的地址，而是：

```
call [__imp_MessageBoxW]   →  IAT 表项  →  （加载后被填成真实地址）
```

加载器做的事：读导入表 → `LoadLibrary` 对应的 DLL → `GetProcAddress` 取地址 → **回填 IAT**。

所以「导入表」是给加载器看的清单，「IAT」是加载后被改写的跳转表。

### 1.3 重定位：为什么 DLL 不能总住在首选地址

DLL 编译时假定自己加载到 `ImageBase`，代码里的绝对地址（比如全局变量）都按这个基址算好了。

但对方进程可能已经占了那个地址（ASLR 下几乎必然）。这时加载器要把整个映像搬到别处，然后**逐条修正所有绝对地址**——依据就是 `.reloc` 节里的重定位表。

```
实际基址 - 首选基址 = delta
每个重定位项指向的 4/8 字节 += delta
```

**推论**：如果 DLL 编译时关了重定位（`/FIXED`），一旦首选基址被占用就直接加载失败。这是"注入失败"的经典原因之一。

### 1.4 LoadLibrary 的完整流程

```
LoadLibraryW(path)
 └→ LdrLoadDll
     ├─ 1. 查已加载模块表（同路径已加载则直接返回引用计数+1）
     ├─ 2. 打开文件、校验 PE 头
     ├─ 3. 创建内存节区，按 SectionAlignment 映射各节
     ├─ 4. 若实际基址 ≠ ImageBase → 处理 .reloc
     ├─ 5. 递归加载导入表里的 DLL，回填 IAT
     ├─ 6. 注册到 PEB 的模块链表（LdrpModuleList）
     ├─ 7. 调用 TLS 回调（DLL_PROCESS_ATTACH 之前）
     └─ 8. 调用 DllMain(hinstDLL, DLL_PROCESS_ATTACH, NULL)
```

第 7、8 步的顺序很关键：**TLS 回调早于 DllMain**，而且都在 loader lock 里。

### 1.5 LoadLibrary 与手工映射的区别

| | LoadLibrary | 手工映射（manual mapping） |
| --- | --- | --- |
| 模块链表 | 注册，`EnumProcessModules` 能看到 | 不注册，对系统"隐身" |
| 导入/重定位 | 加载器处理 | 全部自己实现 |
| TLS 回调 | 自动调用 | 要自己调 |
| 依赖 DLL | 自动递归加载 | 缺失就崩 |
| 稳定性 | 高 | 容易因为漏步骤而崩 |

**这也是为什么"手工映射"经常崩**：少了任何一步（重定位、TLS、异常表注册），运行时才炸，而且崩在别人进程里，调试极难。

---

## 二、远程线程注入

### 2.1 原理只有四步

```
1. OpenProcess(PROCESS_ALL_ACCESS, pid)
2. VirtualAllocEx(hProc, ..., MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)
3. WriteProcessMemory(hProc, remoteBuf, dllPath, len)
4. CreateRemoteThread(hProc, ..., (LPTHREAD_START_ROUTINE)LoadLibraryW, remoteBuf)
```

**为什么能把 `LoadLibraryW` 的地址直接给另一个进程用？**
因为在同一台机器、同一会话、同一位数（32/64）下，`kernel32.dll` 被映射到各个进程的**同一个虚拟地址**。所以 A 进程里的 `&LoadLibraryW` 在 B 进程里也有效。

> 这个前提一旦被打破（跨会话、位数不同、AppContainer），地址就不成立了。

### 2.2 失败排查清单

按"失败在哪一步"分层看，比盲猜快得多：

| 失败点 | 常见原因 | 怎么确认 |
| --- | --- | --- |
| `OpenProcess` 返回 NULL | 权限不足（需要 `SeDebugPrivilege`）、目标是系统进程、位数不匹配 | `GetLastError()` = 5（拒绝访问） |
| `VirtualAllocEx` 失败 | 目标进程地址空间受限、参数写错 | 5 / 487 |
| `CreateRemoteThread` 失败 | 句柄权限不够、目标刚退出 | 6（无效句柄）/ 5 |
| 注入成功但立刻崩 | **位数不匹配**（64 位进程载 32 位 DLL）、DLL 依赖缺失、重定位被关 | 用 x64dbg attach 看加载到哪一步 |
| 注入成功但没反应 | `DllMain` 里做的事太多，卡在 loader lock；或入口逻辑没触发 | 加日志文件输出，别用 `printf` |

### 2.3 三个最容易踩的坑

**坑 1：在 DllMain 里做重活**
`DllMain` 运行在 loader lock 里，此时调用 `LoadLibrary`、`CreateThread`、甚至某些 CRT 函数都可能死锁。
正确做法：`DllMain` 里只创建一个线程，实际初始化放到线程里做。

**坑 2：位数不匹配**
64 位目标进程只能加载 64 位 DLL。32 位注入器连 `OpenProcess` 都可能因 WOW64 出问题。
判别：`IsWow64Process`，或直接看任务管理器的"平台"列。

**坑 3：被安全软件拦**
`CreateRemoteThread` + `WriteProcessMemory` 是 EDR 的重点监控组合。开发时如果被拦，先加白名单再调，别浪费时间怀疑代码。

### 2.4 其他注入方式（知道存在即可）

- **APC 注入**：`QueueUserAPC` 让目标线程在下次可警告状态时执行，比远程线程隐蔽
- **线程劫持**：`SuspendThread` → 改 `GetThreadContext` 的 RIP → `ResumeThread`
- **SetWindowsHookEx**：靠消息钩子让系统把 DLL 载入目标进程

它们的共同点是"都绕不开跨进程写内存"，所以防护思路也一致。

---

## 三、D3D11 的 Present Hook

### 3.1 为什么盯上 Present

`Present` 是每帧必然调用的最后一个动作：把后台缓冲（backbuffer）交给系统显示。
在它**之前**画东西，画的内容就会出现在画面上；而且它天然在渲染线程、每帧一次——是叠加层最理想的切入点。

### 3.2 拿 swapchain 的 vtable

不需要在目标进程里找，自己在**当前进程**建一个临时设备即可：

```cpp
DXGI_SWAP_CHAIN_DESC sd{};
// 填一个最小的描述（窗口、格式、缓冲数）
IDXGISwapChain* sc = nullptr;
D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
                              nullptr, 0, D3D11_SDK_VERSION,
                              &sd, &sc, &dev, nullptr, &ctx);

void** vtable = *(void***)sc;          // 交换链虚表
PresentFn orig = (PresentFn)vtable[8]; // IDXGISwapChain::Present 是第 8 个
```

拿到 vtable 之后：要么改表项（vtable hook），要么改函数头（inline hook）。

### 3.3 三种 hook 方式对比

| 方式 | 做法 | 优点 | 缺点 |
| --- | --- | --- | --- |
| VTable hook | 替换虚表中的函数指针 | 简单、不动代码段 | 只影响这一个 vtable 实例；新建设备就绕过 |
| Inline hook | 改函数开头 5 字节 `jmp`，跳到自己的 trampoline | 全局生效、通用 | 需要处理指令长度、多线程、DEP |
| 驱动层 | 内核里改 | 最强 | 门槛高、稳定性差、不合规 |

### 3.4 MinHook 与 Detours

| | MinHook | Detours |
| --- | --- | --- |
| 体积 | 极小（几个 .c 文件） | 较大，需编译静态库 |
| 平台 | x86 / x64 | x86 / x64 |
| API | `MH_Initialize` / `MH_CreateHook` / `MH_EnableHook` | `DetourAttach` / `DetourTransactionBegin` |
| 事务性 | 无 | 有（一组 hook 原子提交，失败可回滚） |
| 侵入性 | 低，单文件集成 | 需要改工程配置 |
| 维护 | 社区维护 | 微软官方，但开源版本更新慢 |

**怎么选**：自己写小工具用 MinHook；要 hook 一整个模块、需要保证一组 hook 同时生效或都不生效，用 Detours 的事务。

### 3.5 实现要点

```cpp
// 1) 定义原始函数类型
using PresentFn = HRESULT(__stdcall*)(IDXGISwapChain*, UINT, UINT);

// 2) 自己的 Present
HRESULT __stdcall hkPresent(IDXGISwapChain* sc, UINT sync, UINT flags)
{
    // 第一次进来时初始化（创建 render target、ImGui 上下文）
    if (!g_init) { InitOnce(sc); g_init = true; }

    DrawOverlay();                       // 你的叠加内容
    return g_origPresent(sc, sync, flags);   // 一定要调用原始函数
}

// 3) 安装
MH_Initialize();
MH_CreateHook(vtable[8], &hkPresent, (LPVOID*)&g_origPresent);
MH_EnableHook(vtable[8]);
```

**四条铁律**：
1. **一定要调用原始函数**，否则画面就停在最后一帧。
2. **不要在 hook 里做重活**——它运行在渲染线程，卡一秒画面就卡一秒。
3. **保存/恢复 D3D 状态**：你改的顶点着色器、混合状态、渲染目标，会影响调用者后续绘制。ImGui 的 DX11 backend 自己做了保存恢复，手写就要自己来。
4. **防重入**：hook 里又触发 Present（比如自己创建了交换链并 Present），会无限递归。

---

## 四、世界坐标 → 屏幕坐标

### 4.1 三个矩阵

| 矩阵 | 作用 | 直观理解 |
| --- | --- | --- |
| World | 模型空间 → 世界空间 | 这个物体摆在哪、朝哪 |
| View | 世界空间 → 相机空间 | 把相机放原点、朝 -Z（或 +Z，取决于约定） |
| Projection | 相机空间 → 裁剪空间 | 透视：近大远小；正交：不变形 |

### 4.2 完整变换链

```
世界坐标 (x,y,z,1)
   ↓ × View
相机空间
   ↓ × Projection
裁剪空间 (x_c, y_c, z_c, w_c)
   ↓ ÷ w_c          ← 透视除法
NDC  (-1..1, -1..1, 0..1 或 -1..1)
   ↓ 映射到像素
屏幕坐标
```

写成公式：

```
v_clip = v_world · View · Projection          （行向量约定，矩阵在右）

ndc.x = v_clip.x / v_clip.w
ndc.y = v_clip.y / v_clip.w

screen.x = (ndc.x * 0.5f + 0.5f) * screenWidth
screen.y = (1.0f - (ndc.y * 0.5f + 0.5f)) * screenHeight   ← y 翻转
```

### 4.3 三个必踩的坑

**坑 1：忘记 `w <= 0` 剔除**
`w` 在透视投影下约等于相机空间的深度。当点在相机**背后**时 `w < 0`，除法会把坐标"翻"到屏幕上——
表现为：敌人明明在身后，屏幕上却出现一个框。

```cpp
if (v_clip.w < 0.01f) return false;   // 必须剔除，不能只判 z
```

**坑 2：y 轴方向**
NDC 的 y 向上为正，屏幕坐标 y 向下为正，所以必须 `1 - (...)`。漏这一步，框会上下颠倒。

**坑 3：矩阵乘法顺序 / 转置**
`v · View · Proj` 和 `v · Proj · View` 结果完全不同。另外 HLSL 默认列主序，C++ 里拿到的矩阵可能需要转置——
**表现是"框的位置整体偏移/旋转"，而不是"完全不对"**，最难查。

### 4.4 判断"在不在屏幕内"

```cpp
if (screen.x < 0 || screen.x > width || screen.y < 0 || screen.y > height) return false;
```

再加上 `w` 判断，才能既排除背后、又排除屏幕外。

---

## 五、ImGui 在独立交换链上的叠加渲染

### 5.1 两条路线

| 路线 | 做法 | 优点 | 缺点 |
| --- | --- | --- | --- |
| 复用目标进程的 swapchain | 在 Present hook 里画 | 不用自己建窗口 | 与调用者的 D3D 状态互相干扰 |
| 独立窗口 + 独立 swapchain | 自己建一个透明窗口叠在上面 | 干净、互不影响 | 要处理透明、置顶、输入焦点 |

### 5.2 独立交换链的关键步骤

**1) 建一个透明、置顶、不抢焦点的窗口**

```cpp
HWND hwnd = CreateWindowExW(
    WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_NOACTIVATE,
    L"OverlayWnd", L"", WS_POPUP,
    0, 0, width, height, nullptr, nullptr, hInst, nullptr);

SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);   // 或 LWA_COLORKEY
```

- `WS_EX_TRANSPARENT`：鼠标穿透
- `WS_EX_LAYERED` + alpha：让背景透明，只有 ImGui 画的内容可见
- `WS_EX_NOACTIVATE`：点击不抢焦点

**2) 建 D3D11 设备与 swapchain**

```cpp
DXGI_SWAP_CHAIN_DESC sd{};
sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
sd.SampleDesc.Count  = 1;
sd.BufferUsage       = DXGI_USAGE_RENDER_TARGET_OUTPUT;
sd.BufferCount       = 2;
sd.OutputWindow      = hwnd;
sd.Windowed          = TRUE;
sd.SwapEffect        = DXGI_SWAP_EFFECT_DISCARD;   // 透明窗口不要用 FLIP 模式
sd.Flags             = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
```

**3) 每帧渲染**

```cpp
float clear[4] = { 0, 0, 0, 0 };            // alpha = 0，全透明
ctx->ClearRenderTargetView(rtv, clear);

ImGui_ImplDX11_NewFrame();
ImGui_ImplWin32_NewFrame();
ImGui::NewFrame();
   ... 你的界面 ...
ImGui::Render();
ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

sc->Present(1, 0);   // vsync 开，避免撕裂和空转
```

### 5.3 常见问题对照表

| 现象 | 原因 | 解法 |
| --- | --- | --- |
| 界面有黑底 | 清除颜色 alpha 不是 0，或没用分层窗口 | `ClearRenderTargetView` 用 `{0,0,0,0}` |
| 界面完全不显示 | 窗口没置顶 / 被 DWM 合成顺序盖住 | 加 `WS_EX_TOPMOST`，或 `SetWindowPos` 置顶 |
| 鼠标点不到下面的窗口 | 缺 `WS_EX_TRANSPARENT` | 补上扩展样式 |
| 界面闪烁 | `SwapEffect` 用了 FLIP 系列，透明合成不兼容 | 改回 `DISCARD` |
| 一开 overlay 掉帧 | 每帧 `Present(0,0)` 空转占满 GPU | 用 vsync（`Present(1,0)`）或限帧 |
| 输入焦点被抢 | 缺 `WS_EX_NOACTIVATE` | 补上，并用轮询取键状态 |

### 5.4 状态污染问题

ImGui 的 DX11 backend 会在 `NewFrame` 时保存管线的渲染目标、视口、混合状态等，`RenderDrawData` 后恢复。
**如果你在同一个交换链上还画自己的东西**，就要自己保存/恢复，否则会和 ImGui 互相踩。

---

## 六、面试怎么讲这四块（各一句）

- **PE**：PE 是"文件布局 → 内存布局"的翻译表，重定位解决 ASLR 下的地址修正，导入表决定加载器要拉哪些 DLL。
- **注入**：跨进程注入的本质是"在目标进程里申请内存、写字符串、让目标去 LoadLibrary"，前提是 kernel32 在各进程映射到同一地址；失败九成是权限、位数或 DllMain 里做重活。
- **Hook**：Present 是每帧必经点，vtable hook 简单但只影响单个实例，inline hook 通用但要自己处理指令长度和多线程；MinHook 轻，Detours 有事务。
- **投影**：`v · View · Proj` 再除以 w 得到 NDC，最后映射到像素；`w <= 0` 必须剔除，否则背后的东西会翻到屏幕上。
