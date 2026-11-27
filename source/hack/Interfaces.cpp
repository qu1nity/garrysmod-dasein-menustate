#include "../../Include/Include.h"

namespace Hack::Interfaces 
{
	bool Initialize()
	{
		LuaShared = Utility::GetInterface<CLuaShared>("lua_shared.dll", "LUASHARED003");

		if (LuaShared == nullptr)
			return false;

		ClientEntityList = Utility::GetInterface<CClientEntityList>("client.dll", "VClientEntityList003");

		if (ClientEntityList == nullptr)
			return false;

		Client = Utility::GetInterface<CHLClient>("client.dll", "VClient017");

		if (Client == nullptr)
			return false;

		Prediction = Utility::GetInterface<CPrediction>("client.dll", "VClientPrediction001");

		if (Prediction == nullptr)
			return false;

		GameMovement = Utility::GetInterface<CGameMovement>("client.dll", "GameMovement001");

		if (GameMovement == nullptr)
			return false;

		GlobalVars = *reinterpret_cast<CGlobalVars**>(Utility::GetAbsAddr(Utility::VMT::Get<uintptr_t>(Client, 0) + 0x94));

		if (GlobalVars == nullptr) {
			SetConsoleTextAttribute(Hack::hConsole, BACKGROUND_RED);

			std::cout << "[Interfaces] Failed to access 'CGlobalVars'" << std::endl;

			SetConsoleTextAttribute(Hack::hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY);

			return false;
		}

		std::cout << "[Interfaces] Successfully accessed 'CGlobalVars' <0x" << std::hex << GlobalVars << ">" << std::endl;

		ViewRender = *reinterpret_cast<CViewRender**>(Utility::GetAbsAddr(Utility::VMT::Get<uintptr_t>(Client, 2) + 0xC4));

		if (GlobalVars == nullptr) {
			SetConsoleTextAttribute(Hack::hConsole, BACKGROUND_RED);

			std::cout << "[Interfaces] Failed to access 'CViewRender'" << std::endl;

			SetConsoleTextAttribute(Hack::hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY);

			return false;
		}

		std::cout << "[Interfaces] Successfully accessed 'CViewRender' <0x" << std::hex << ViewRender << ">" << std::endl;

		Input = *reinterpret_cast<CInput**>(Utility::GetAbsAddr(Utility::VMT::Get<uintptr_t>(Client, 21) + 0x3F));

		if (GlobalVars == nullptr) {
			SetConsoleTextAttribute(Hack::hConsole, BACKGROUND_RED);

			std::cout << "[Interfaces] Failed to access 'CInput'" << std::endl;

			SetConsoleTextAttribute(Hack::hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY);

			return false;
		}

		std::cout << "[Interfaces] Successfully accessed 'CInput' <0x" << std::hex << Input << ">" << std::endl;

		ClientMode = *reinterpret_cast<ClientModeShared**>(Utility::GetAbsAddr(Utility::VMT::Get<uintptr_t>(Client, 10)));

		if (GlobalVars == nullptr) {
			SetConsoleTextAttribute(Hack::hConsole, BACKGROUND_RED);

			std::cout << "[Interfaces] Failed to access 'ClientModeShared'" << std::endl;

			SetConsoleTextAttribute(Hack::hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY);

			return false;
		}

		std::cout << "[Interfaces] Successfully accessed 'ClientModeShared' <0x" << std::hex << ClientMode << ">" << std::endl;

		EngineTrace = Utility::GetInterface<IEngineTrace>("engine.dll", "EngineTraceClient003");

		if (EngineTrace == nullptr)
			return false;

		EngineClient = Utility::GetInterface<CEngineClient>("engine.dll", "VEngineClient015");

		if (EngineClient == nullptr)
			return false;

		ModelRender = Utility::GetInterface<CModelRender>("engine.dll", "VEngineModel016");

		if (ModelRender == nullptr)
			return false;

		RenderView = Utility::GetInterface<CVRenderView>("engine.dll", "VEngineRenderView014");

		if (RenderView == nullptr)
			return false;

		DebugOverlay = Utility::GetInterface<CIVDebugOverlay>("engine.dll", "VDebugOverlay003");

		if (DebugOverlay == nullptr)
			return false;

		GameEventManager = Utility::GetInterface<CGameEventManager>("engine.dll", "GAMEEVENTSMANAGER002");

		if (GameEventManager == nullptr)
			return false;

		ModelInfo = Utility::GetInterface<CModelInfo>("engine.dll", "VModelInfoClient006");

		if (ModelInfo == nullptr)
			return false;

		MaterialSystem = Utility::GetInterface<CMaterialSystem>("materialsystem.dll", "VMaterialSystem080");

		if (MaterialSystem == nullptr)
			return false;

		InputSystem = Utility::GetInterface<CInputSystem>("inputsystem.dll", "InputSystemVersion001");

		if (InputSystem == nullptr)
			return false;

		MatSystemSurface = Utility::GetInterface<CMatSystemSurface>("vguimatsurface.dll", "VGUI_Surface030");

		if (MatSystemSurface == nullptr)
			return false;

		PanelWrapper = Utility::GetInterface<VPanelWrapper>("vgui2.dll", "VGUI_Panel009");

		if (PanelWrapper == nullptr)
			return false;

		ConVar = Utility::GetInterface<CCvar>("vstdlib.dll", "VEngineCvar007");

		if (ConVar == nullptr)
			return false;

		D3dDevice = *reinterpret_cast<IDirect3DDevice9**>(Utility::GetAbsAddr(Utility::FindPattern("shaderapidx9.dll", "3D 7C 01 76 88 74 07 3D 0E 00 07 80 75 34 48 8B 0D") + 14));

		if (D3dDevice == nullptr) {
			SetConsoleTextAttribute(Hack::hConsole, BACKGROUND_RED);

			std::cout << "[Interfaces] Failed to access 'IDirect3DDevice9'" << std::endl;

			SetConsoleTextAttribute(Hack::hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY);

			return false;
		}

		std::cout << "[Interfaces] Successfully accessed 'IDirect3DDevice9' <0x" << std::hex << D3dDevice << ">" << std::endl;

		return true;
	}
}

int LuaLoadString(luaState* pLuaState, const char* str)
{
	using LoadStringFn = int(__fastcall*)(void*, const char*);
	static LoadStringFn LoadString = (LoadStringFn)(GetProcAddress(GetModuleHandleA("lua_shared.dll"), "luaL_loadstring"));

	return LoadString(pLuaState, str);
}

int LuaGetFEnv(luaState* pLuaState, int pos)
{
	using SetFEnvFn = int(__fastcall*)(void*, int);
	static SetFEnvFn SetFEnv = (SetFEnvFn)(GetProcAddress(GetModuleHandleA("lua_shared.dll"), "lua_getfenv"));

	return SetFEnv(pLuaState, pos);
}

int LuaSetFEnv(luaState* pLuaState, int pos)
{
	using SetFEnvFn = int(__fastcall*)(void*, int);
	static SetFEnvFn SetFEnv = (SetFEnvFn)(GetProcAddress(GetModuleHandleA("lua_shared.dll"), "lua_setfenv"));

	return SetFEnv(pLuaState, pos);
}