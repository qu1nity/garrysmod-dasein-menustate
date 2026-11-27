#include "../include/sdk.h"

namespace interfaces {
	void Initialize() {
		LuaShared = GetInterface<CLuaShared>("lua_shared.dll", "LUASHARED003");

		ILuaInterface* pClientInterface = LuaShared->GetLuaInterface(Lua::STATE_CLIENT);

		LuaClient = nullptr;

		if (pClientInterface)
			LuaClient = pClientInterface;

		LuaServer = nullptr;

		LuaMenu = LuaShared->GetLuaInterface(Lua::STATE_MENU);

		ClientEntityList = GetInterface<IClientEntityList>("client.dll", "VClientEntityList003");
		Client = GetInterface<CHLClient>("client.dll", "VClient017");

		GlobalVars = *reinterpret_cast<CGlobalVars**>(GetAbsAddr(vmt::get<std::uintptr_t>(Client, 0) + 0x94));
		ViewRender = *reinterpret_cast<CViewRender**>(GetAbsAddr(vmt::get<std::uintptr_t>(Client, 2) + 0xC4));
		Input = *reinterpret_cast<CInput**>(GetAbsAddr(vmt::get<std::uintptr_t>(Client, 21) + 0x3F));
		ClientMode = *reinterpret_cast<ClientModeShared**>(GetAbsAddr(vmt::get<std::uintptr_t>(Client, 10)));

		EngineClient = GetInterface<CEngineClient>("engine.dll", "VEngineClient015");
		RenderView = GetInterface<CVRenderView>("engine.dll", "VEngineRenderView014");
		ModelInfo = GetInterface<CModelInfo>("engine.dll", "VModelInfoClient006");
		EngineTrace = GetInterface<IEngineTrace>("engine.dll", "EngineTraceClient003");

		ConVar = GetInterface<CCvar>("vstdlib.dll", "VEngineCvar007");

		Surface = GetInterface<CMatSystemSurface>("vguimatsurface.dll", "VGUI_Surface030");

		MaterialSystem = GetInterface<CMaterialSystem>("materialsystem.dll", "VMaterialSystem080");
		MaterialSystemStub = GetInterface<IMaterialSystemStub>("materialsystem.dll", "VMaterialSystemStub001");

		Panel = GetInterface<IPanel>("vgui2.dll", "VGUI_Panel009");
	}
}  

namespace LuaNetworkedVars {
	void Initialize(void* _pLuaNetworkedVars) {
		pLuaNetworkedVars = _pLuaNetworkedVars;
	}

	void Deinitialize() {
		pLuaNetworkedVars = nullptr;
	}

	bool PushNetworkedVar(CBaseEntity* entity, const char* key) {
		if (!pLuaNetworkedVars) {
			std::cout << "failed to get 'pLuaNetworkedVars'" << std::endl;

			return false;
		}
		
		return (bool)hooks::PushNetworkedVar(pLuaNetworkedVars, entity, key);
	}
}

using PlayerResource_GetArmor_Fn = int(__thiscall*)(void*, int);
static PlayerResource_GetArmor_Fn PlayerResource_GetArmor = (PlayerResource_GetArmor_Fn)FindPattern("client.dll", "48 89 5C 24 ?? 57 48 83 EC 20 48 8B F9 48 63 DA");

namespace PlayerResource {
	void Initialize(void* _pPlayerResource) {
		pPlayerResource = _pPlayerResource;
	}

	void Deinitialize() {
		pPlayerResource = nullptr;
	}

	unsigned int GetArmor(int entityIndex) {
		std::cout << ((IClientNetworkable*)pPlayerResource)->EntityIndex() << std::endl;

		if (!pPlayerResource) {
			std::cout << "failed to get 'pPlayerResource'" << std::endl;

			return 0;
		}

		//return vmt::call<int>(pPlayerResource, 203, entityIndex); 
		return *reinterpret_cast<unsigned int*>((uintptr_t)pPlayerResource + 0x25EC + (entityIndex * 4)); 
		//return PlayerResource_GetArmor(pPlayerResource, entityIndex);
	}
}
