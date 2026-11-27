#pragma once

class CLuaShared;
class CEngineClient;
class CHLClient;
class CInput;
class CModelInfo;
class CCvar;
class IEngineTrace;

class CMaterialSystem;
class CVRenderView;
class CViewRender;

class ILuaInterface;
class IClientEntityList;

class ClientModeShared;

class CMatSystemSurface;
class IMaterialSystemStub;

class IPanel;

class CGlobalVars {
public:
	float	realtime;
	int		framecount;
	float	absoluteframetime;
	float	curtime;
	float	frametime;
	int		maxClients;
	int		tickcount;
	float	interval_per_tick;
	float	interpolation_amount;
	int		simTicksThisFrame;
	int		network_protocol;
	void*	pSaveData;

	bool	m_bClient;
	int		nTimestampNetworkingBase;
	int		nTimestampRandomizeWindow;
};

namespace interfaces {
	extern void Initialize();

	inline CLuaShared* LuaShared;

	inline ILuaInterface* LuaClient;
	inline ILuaInterface* LuaServer;
	inline ILuaInterface* LuaMenu;

	inline IClientEntityList* ClientEntityList;

	inline CEngineClient* EngineClient;
	inline CHLClient* Client;
	inline CInput* Input;
	inline CModelInfo* ModelInfo;
	inline CCvar* ConVar;
	inline IEngineTrace* EngineTrace;

	inline CMaterialSystem* MaterialSystem;
	inline IMaterialSystemStub* MaterialSystemStub;

	inline CVRenderView* RenderView;
	inline CViewRender* ViewRender;

	inline ClientModeShared* ClientMode;

	inline CMatSystemSurface* Surface;
	inline IPanel* Panel;

	inline CGlobalVars* GlobalVars;
};

namespace LuaNetworkedVars {
	inline void* pLuaNetworkedVars;

	extern void Initialize(void*);
	extern void Deinitialize();

	extern bool PushNetworkedVar(CBaseEntity*, const char*);
}

namespace PlayerResource {
	inline void* pPlayerResource;

	extern void Initialize(void*);
	extern void Deinitialize();

	extern unsigned int GetArmor(int entityIndex);
}