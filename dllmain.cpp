#include <thread>
#include <Windows.h>
#include "DirectX.h"
#include "Main.h"
#include "Detours/include/detours.h"

#define gameAddr1 ((uintptr_t)GetModuleHandle(NULL))

HMODULE g_module;
uintptr_t initThreadHandle;
DWORD_PTR ocode = 0;
DWORD_PTR ocode2 = 0;
DWORD_PTR asa[] = { 0x46, 0x1C, 0x06, 0x50 };
DWORD_PTR fl1ag123 = 0;

bool hooked = true;

void OnExit() noexcept {
	DirectXHook::unHook();
	Main::Deinit();
	if (hooked) {
		hooked = false;
	}
	CloseHandle((HANDLE)initThreadHandle);
}

DWORD WINAPI MainThread(LPVOID param) {
	//PDETOUR_TRAMPOLINE mechanic1i = {};
	//DetourTransactionBegin();
	//DetourUpdateThread(GetCurrentThread());
	//auto mechanic1 = (LPVOID)(gameAddr1 + 0x1289B70);
	//DetourAttachEx((PVOID*)&mechanic1, (PVOID)&mechanic1hk, &mechanic1i, nullptr, nullptr);
	//DetourTransactionCommit();
	//ocode = (DWORD_PTR)gameAddr1 + 0x1289B77;
	Main::Init();
	DirectXHook::HookDX11();

	while (!GetAsyncKeyState(VK_F11)) {
		Sleep(1);
	}
	return 1;
}

BOOL WINAPI DllMain(HMODULE hModule,
	DWORD  ul_reason_for_call,
	LPVOID lpReserved
)
{
	g_module = hModule;
	DisableThreadLibraryCalls(hModule);
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
		std::atexit(OnExit);
		initThreadHandle = _beginthreadex(nullptr, 0, (_beginthreadex_proc_type)MainThread, hModule, 0, nullptr);
		FreeLibrary(hModule);
		break;
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
		break;
	case DLL_PROCESS_DETACH:
		OnExit();
		break;
	}
	return TRUE;
}
