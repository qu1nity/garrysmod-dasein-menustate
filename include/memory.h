#pragma once

#include "windows.h"

#include <cstdint>

#include <psapi.h>

template<typename tempType>
tempType* GetInterface(const char* moduleName, const char* interfaceVersion) 
{
	typedef void* (*interface_type)(const char* name, int ret);
	const auto temp = reinterpret_cast<interface_type>(GetProcAddress(GetModuleHandleA(moduleName), "CreateInterface"));

	return static_cast<tempType*>(temp(interfaceVersion, 0));
}

static void* GetAbsAddr(std::uintptr_t inst, std::uintptr_t instOffset = 3, std::uintptr_t instSize = 7) {
	int offset = *reinterpret_cast<int*>(inst + instOffset);
	std::uintptr_t rip = inst + instSize;

	return reinterpret_cast<void*>(rip + static_cast<std::uintptr_t>(offset));
}

namespace vmt
{
	static inline void** get(void* obj) 
	{
		return *reinterpret_cast<void***>(obj);
	}

	template <typename T>
	static inline T get(void* obj, std::uintptr_t index) 
	{
		return reinterpret_cast<T>(get(obj)[index]);
	}

	template <typename Ret, typename ...Args>
	static inline Ret call(void* obj, std::uintptr_t index, Args ...args) 
	{
		return reinterpret_cast<Ret(__thiscall*)(const void*, decltype(args)...)>(get(obj)[index])(obj, args...);
	}

	template <typename Fn>
	static bool hookVmt(void** vmt, Fn* oldFunc, const void* newFunc, std::uintptr_t index) 
	{
		Fn* funcAddr = reinterpret_cast<Fn*>(vmt + index);

		if (oldFunc)
			*oldFunc = *funcAddr;

		DWORD oldProt;
		if (!VirtualProtect(funcAddr, sizeof(void*), PAGE_EXECUTE_READWRITE, &oldProt))
			return false;

		memcpy(funcAddr, &newFunc, sizeof(void*));

		DWORD temp;
		return VirtualProtect(funcAddr, sizeof(void*), oldProt, &temp);
	}

	template <typename Fn>
	static bool hook(void* obj, Fn* oldFunc, const void* newFunc, std::uintptr_t index) 
	{
		return vmt::hookVmt(get(obj), oldFunc, newFunc, index);
	}
}

#define INRANGE(x, a, b) (x >= a && x <= b) 
#define GETBITS(x) (INRANGE((x & (~0x20)), 'A', 'F') ? ((x & (~0x20)) - 'A' + 0xA) : (INRANGE(x, '0', '9') ? x - '0' : 0))
#define GETBYTE(x) (GETBITS(x[0]) << 4 | GETBITS(x[1]))

static std::uintptr_t FindPattern(const char* moduleName, const char* pattern) {
	HMODULE module = GetModuleHandleA(moduleName);

	MODULEINFO moduleInfo;
	GetModuleInformation(GetCurrentProcess(), module, &moduleInfo, sizeof(MODULEINFO));

	std::uintptr_t start = reinterpret_cast<std::uintptr_t>(module);
	std::uintptr_t end = start + moduleInfo.SizeOfImage;

	for (std::uintptr_t addr = start; addr < end; addr++) {
		bool found = true;

		int off = 0;
		for (const char* pat = pattern; *pat;) {
			if (*pat == ' ') {
				pat++;
				continue;
			}
			else if (*pat == '?') {
				pat += 2;
				off++;
				continue;
			}

			if (*reinterpret_cast<BYTE*>(addr + off) != GETBYTE(pat)) {
				found = false;
				break;
			}

			pat += 2;
			off++;
		}

		if (found)
			return addr;
	}

	return NULL;
}