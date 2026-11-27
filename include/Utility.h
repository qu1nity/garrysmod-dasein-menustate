#pragma once

#define INRANGE(x, a, b) (x >= a && x <= b) 
#define GETBITS(x) (INRANGE((x & (~0x20)), 'A', 'F') ? ((x & (~0x20)) - 'A' + 0xA) : (INRANGE(x, '0', '9') ? x - '0' : 0))
#define GETBYTE(x) (GETBITS(x[0]) << 4 | GETBITS(x[1]))

namespace Utility {
	static uintptr_t FindPattern(const char* moduleName, const char* pattern) {
		HMODULE module = GetModuleHandleA(moduleName);

		MODULEINFO moduleInfo;
		GetModuleInformation(GetCurrentProcess(), module, &moduleInfo, sizeof(MODULEINFO));

		uintptr_t start = reinterpret_cast<uintptr_t>(module);
		uintptr_t end = start + moduleInfo.SizeOfImage;

		for (uintptr_t addr = start; addr < end; addr++) {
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

	template<typename templateType>
	static templateType* GetInterface(const char* moduleName, const char* interfaceVersion)
	{
		typedef void* (*interface_type)(const char* name, int ret);
		const auto temp = reinterpret_cast<interface_type>(GetProcAddress(GetModuleHandleA(moduleName), "CreateInterface"));

		templateType* pInterface = static_cast<templateType*>(temp(interfaceVersion, 0));

		if (pInterface == nullptr) {
			SetConsoleTextAttribute(Hack::hConsole, BACKGROUND_RED);

			std::cout << "[Interfaces] Failed to capture '" << interfaceVersion << "'" << std::endl;

			SetConsoleTextAttribute(Hack::hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY);

			return nullptr;
		}

		std::cout << "[Interfaces] Successfully captured '" << interfaceVersion << "' <0x" << std::hex << pInterface << ">" << std::endl;

		return pInterface;
	}

	static void* GetAbsAddr(uintptr_t inst, uintptr_t instOffset = 3, uintptr_t instSize = 7) {
		int offset = *reinterpret_cast<int*>(inst + instOffset);
		uintptr_t rip = inst + instSize;

		return reinterpret_cast<void*>(rip + static_cast<uintptr_t>(offset));
	}

	namespace VMT
	{
		static inline void** Get(void* obj)
		{
			return *reinterpret_cast<void***>(obj);
		}

		template <typename T>
		static inline T Get(void* obj, uintptr_t index)
		{
			return reinterpret_cast<T>(Get(obj)[index]);
		}

		template <typename Ret, typename ...Args>
		static inline Ret Call(void* obj, uintptr_t index, Args ...args)
		{
			return reinterpret_cast<Ret(__thiscall*)(const void*, decltype(args)...)>(Get(obj)[index])(obj, args...);
		}

		template <typename Fn>
		static bool HookVmt(void** vmt, Fn* oldFunc, const void* newFunc, uintptr_t index)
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
		static bool Hook(void* obj, Fn* oldFunc, const void* newFunc, std::uintptr_t index)
		{
			return HookVmt(Get(obj), oldFunc, newFunc, index);
		}
	}
}

