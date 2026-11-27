#include "../include/sdk.h"

namespace Framework {
	void Initialize(HMODULE hModule) {
		if (AllocConsole()) {
			FILE* fileStream;

			freopen_s(&fileStream, "CONOUT$", "w", stdout);
		}

		interfaces::Initialize();

		hooks::Initialize();
	}

	void Deinitialize() {
		HWND console = GetConsoleWindow();

		if (console) {
			FreeConsole();

			PostMessage(console, WM_CLOSE, 0, 0);
		}

		MH_Uninitialize();

		NetVars::VarMap.clear();
	}
}