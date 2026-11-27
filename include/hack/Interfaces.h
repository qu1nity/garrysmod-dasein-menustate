#pragma once

class CPrediction;
class CGameMovement;
class CGlobalVars;
class CViewRender;
class IEngineTrace;
class CModelRender;
class CVRenderView;
class CIVDebugOverlay;
class CGameEventManager;
class CModelInfo;
class CMaterialSystem;
class CMatSystemSurface;

class CEngineClient {
public:
	virtual void* GetIntersectingSurfaces(void const*, Vector const&, float, bool, void*, int) = 0;
	virtual void* GetLightForPoint(Vector const&, bool) = 0;
	virtual void* TraceLineMaterialAndLighting(Vector const&, Vector const&, Vector&, Vector&) = 0;
	virtual void* ParseFile(char const*, char*, int) = 0;
	virtual void* CopyLocalFile(char const*, char const*) = 0;
	virtual void* GetScreenSize(int&, int&) = 0;
};

namespace Hack::Interfaces 
{
	inline CLuaShared* LuaShared;

	inline CClientEntityList* ClientEntityList;

	inline CHLClient* Client;
	inline CPrediction* Prediction;
	inline CGameMovement* GameMovement;

	inline CGlobalVars* GlobalVars;
	inline CViewRender* ViewRender;
	inline CInput* Input;
	inline ClientModeShared* ClientMode;

	inline IEngineTrace* EngineTrace;

	inline CEngineClient* EngineClient;
	inline CModelRender* ModelRender;
	inline CVRenderView* RenderView;
	inline CIVDebugOverlay* DebugOverlay;
	inline CGameEventManager* GameEventManager;
	inline CModelInfo* ModelInfo;

	inline CMaterialSystem* MaterialSystem;

	inline CInputSystem* InputSystem;

	inline CMatSystemSurface* MatSystemSurface;

	inline VPanelWrapper* PanelWrapper;

	inline CCvar* ConVar;

	inline IDirect3DDevice9* D3dDevice;

	extern bool Initialize();
}

extern int LuaLoadString(luaState*, const char*);
extern int LuaGetFEnv(luaState*, int);
extern int LuaSetFEnv(luaState*, int);