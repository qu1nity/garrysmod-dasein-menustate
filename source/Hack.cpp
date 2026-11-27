#include "../Include/Include.h"

namespace Hack 
{
	bool Initialize(HMODULE _hModule)
	{
		hModule = _hModule;

		LoadLibraryA("vaudio_speex.dll");

		if (AllocConsole())
		{
			SetConsoleTitleW(L"Dasein x64");

			FILE* fileStream;

			freopen_s(&fileStream, "CONOUT$", "w", stdout);

			SetConsoleOutputCP(65001); // UTF-8

			hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

			std::cout << "[Console] Attached" << std::endl;
		}

		if (!Interfaces::Initialize()) {
			Beep(500, 1000);

			return false;
		}

		ILuaInterface* pMenuState = Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

		if (pMenuState == nullptr) {
			SetConsoleTextAttribute(hConsole, BACKGROUND_RED);

			std::cout << "[LuaState] Menu State is INVALID" << std::endl;

			SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY);

			Beep(500, 1000);

			return false;
		}

		int iStackSize = pMenuState->Top();

		pMenuState->PushSpecial(Lua::SPECIAL_GLOBAL);
		{
			LuaState::Startup(pMenuState);
		}
		pMenuState->Pop(pMenuState->Top() - iStackSize);

		LuaState::CreateClasses(pMenuState);

		if (!Hooks::Initialize()) {
			Beep(500, 1000);

			return false;
		}

		Beep(2500, 100);

		return true;
	}

	void Deinitialize(bool bDllMain)
	{
		HWND console = GetConsoleWindow();

		if (console) 
		{
			FreeConsole();

			PostMessageA(console, WM_CLOSE, 0, 0);
		}
	}
}