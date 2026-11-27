#pragma once

namespace Hack {
	inline HMODULE hModule;
	inline HANDLE hConsole;

	extern bool Initialize(HMODULE);
	extern void Deinitialize(bool);
}