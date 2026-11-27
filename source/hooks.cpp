#include "../include/sdk.h"

void hooks::Create(const char* hookName, void* pTarget, void* pDetour, void** pOriginal) {
	MH_STATUS status = MH_CreateHook(pTarget, pDetour, pOriginal);

	if (status == MH_OK) {
		status = MH_EnableHook(pTarget);

		if (status == MH_OK) {
			std::cout << "Hook created: " << hookName << std::endl;

			return;
		}
	}

	std::cout << "Failed to create hook: " << hookName << std::endl;
}

using RunStringExFn = void(__fastcall*)(ILuaInterface*, const char*, const char*, const char*, bool, bool, bool, bool);
RunStringExFn RunStringExOriginal = nullptr;

void __fastcall RunStringExHk(ILuaInterface* _this, const char* filename, const char* path, const char* stringToRun, bool run, bool printErrors, bool dontPushErrors, bool noReturns)
{
	ILuaInterface* lua = interfaces::LuaMenu;

	lua->PushSpecial(Lua::SPECIAL_GLOBAL);
	lua->GetField(-1, "hook");
	lua->GetField(-1, "Call");

	lua->PushString("RunStringEx");  
	lua->PushNil();

	lua->PushString(filename);
	lua->PushString(stringToRun);

	lua->Call(4, 1);

	if (lua->IsType(-1, Lua::String))
		stringToRun = lua->CheckString();

	lua->Pop(3);

	return RunStringExOriginal(_this, filename, path, stringToRun, run, printErrors, dontPushErrors, noReturns);
}

/* CLuaShared->CreateLuaInterface */
using CLuaShared_CreateLuaInterfaceFn = ILuaInterface* (__fastcall*)(CLuaShared*, int, bool);
CLuaShared_CreateLuaInterfaceFn CLuaShared_CreateLuaInterfaceOriginal = nullptr;

ILuaInterface* __fastcall CLuaShared_CreateLuaInterfaceHk(CLuaShared* _this, int state, bool _new)
{
	ILuaInterface* luaInterface = CLuaShared_CreateLuaInterfaceOriginal(_this, state, _new);

	ILuaInterface* lua = interfaces::LuaMenu;

	lua->PushSpecial(Lua::SPECIAL_GLOBAL);
	lua->GetField(-1, "hook");
	lua->GetField(-1, "Call");

	lua->PushString("LuaInterfaceCreated");
	lua->PushNil();

	UserData* userdata = (UserData*)lua->NewUserdata(sizeof(UserData));
	userdata->data = luaInterface;
	userdata->type = iLuaStateType;

	lua->CreateMetaTableType("LuaState", iLuaStateType);
	lua->SetMetaTable(-2);

	lua->PushNumber(state);
	lua->PushBool(_new);

	lua->Call(5, 0);
	lua->Pop(2);

	if (state == Lua::STATE_CLIENT) 
	{
		interfaces::LuaClient = luaInterface;

		vmt::hook(interfaces::LuaClient, &RunStringExOriginal, (const void*)RunStringExHk, 111);
	}

	return luaInterface;
}

/* CLuaShared->CloseLuaInterface */
using CLuaShared_CloseLuaInterfaceFn = int(__fastcall*)(CLuaShared*, ILuaInterface*);
CLuaShared_CloseLuaInterfaceFn CLuaShared_CloseLuaInterfaceOriginal = nullptr;

int __fastcall CLuaShared_CloseLuaInterfaceHk(CLuaShared* _this, ILuaInterface* luaInterface) {
	if (interfaces::LuaClient == luaInterface) {
		RunStringExFn RunStringExDummy = nullptr;
		vmt::hook(interfaces::LuaClient, &RunStringExDummy, RunStringExOriginal, 111);

		interfaces::LuaClient = nullptr;

		LuaNetworkedVars::Deinitialize();

		PlayerResource::Deinitialize();
	}

	return CLuaShared_CloseLuaInterfaceOriginal(_this, luaInterface);
}

using StartDrawingFn = void(__thiscall*)(void*);
static StartDrawingFn StartDrawing = (StartDrawingFn)FindPattern("vguimatsurface.dll", "40 53 56 57 48 83 EC 50 48 8B F9 80 3D ?? ?? ?? ?? ?? 75 73");

using FinishDrawingFn = void(__thiscall*)(void*);
static FinishDrawingFn FinishDrawing = (FinishDrawingFn)FindPattern("vguimatsurface.dll", "40 53 48 83 EC 20 33 C9 E8 ?? ?? ?? ??");

using HLClient_ViewRenderFn = bool(__fastcall*)(CHLClient*, void*);
HLClient_ViewRenderFn HLClient_ViewRenderOriginal = nullptr;

bool __fastcall HLClient_ViewRenderHk(CHLClient* _this, void* rect) {

	bool ret = HLClient_ViewRenderOriginal(_this, rect);

	if (interfaces::EngineClient->IsTakingScreenshot()) return ret;

	//CViewSetup viewSetup = {};
	//viewSetup = *interfaces::ViewRender->GetPlayerViewSetup();

	//VMatrix WorldToView = {}, ViewToProjection = {}, WorldToPixels = {};

	//interfaces::RenderView->GetMatricesForView(viewSetup, &WorldToView, &ViewToProjection, &vmWorldToProjection, &WorldToPixels);

	StartDrawing(interfaces::Surface);

	ITexture* renderTarget = nullptr;

	auto renderContext = interfaces::MaterialSystem->GetRenderContext();

	if (renderContext) {
		renderContext->BeginRender();

		renderTarget = renderContext->GetRenderTarget();

		renderContext->SetRenderTarget(nullptr);
		renderContext->EndRender();
	}

	ILuaInterface* pLuaMenu = interfaces::LuaMenu;

	pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);
	pLuaMenu->GetField(-1, "hook");
	pLuaMenu->GetField(-1, "Call");

	pLuaMenu->PushString("ViewRenderSurface");
	pLuaMenu->PushNil();

	pLuaMenu->Call(2, 0);
	pLuaMenu->Pop(2);

	if (renderTarget) {
		auto renderContext = interfaces::MaterialSystem->GetRenderContext();

		if (renderContext) {
			renderContext->BeginRender();

			renderContext->SetRenderTarget(renderTarget);

			renderContext->EndRender();
		}
	}

	FinishDrawing(interfaces::Surface);

	return ret;
}

using Whatever_MakeLuaNULLEntity = void(__fastcall*)(void);
Whatever_MakeLuaNULLEntity Whatever_MakeLuaNULLEntityOriginal = nullptr;

void __fastcall Whatever_MakeLuaNULLEntityHk(void) {
	ILuaInterface* pLuaMenu = interfaces::LuaMenu;

	if (pLuaMenu) {
		pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);
		pLuaMenu->GetField(-1, "hook");
		pLuaMenu->GetField(-1, "Call");

		pLuaMenu->PushString("PreInit");
		pLuaMenu->PushNil();

		pLuaMenu->Call(2, 0);
		pLuaMenu->Pop(2);
	}

	Whatever_MakeLuaNULLEntityOriginal();
}

using CMatSystemSurface_PaintTraverseEx = void(__fastcall*)(CMatSystemSurface* _this, VPanel* panel, bool paintPopups);
CMatSystemSurface_PaintTraverseEx CMatSystemSurface_PaintTraverseExOriginal = nullptr;

void __fastcall CMatSystemSurface_PaintTraverseExHk(CMatSystemSurface* _this, VPanel* panel, bool paintPopups) {
	CMatSystemSurface_PaintTraverseExOriginal(_this, panel, paintPopups);

	const char* panelName = interfaces::Panel->GetName(panel);

	StartDrawing(interfaces::Surface);

	ILuaInterface* pLuaMenu = interfaces::LuaMenu;

	pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);
	pLuaMenu->GetField(-1, "hook");
	pLuaMenu->GetField(-1, "Call");

	pLuaMenu->PushString("PostSurfacePaintTraverseEx");
	pLuaMenu->PushNil();

	pLuaMenu->PushString(panelName);

	pLuaMenu->Call(3, 0);
	pLuaMenu->Pop(2);

	FinishDrawing(interfaces::Surface);
}

using IPanel_PaintTraverse = void(__fastcall*)(IPanel* _this, VPanel* panel, bool forceRepaint, bool allowForce);
IPanel_PaintTraverse IPanel_PaintTraverseOriginal = nullptr;

void __fastcall IPanel_PaintTraverseHk(IPanel* _this, VPanel* panel, bool forceRepaint, bool allowForce) {
	IPanel_PaintTraverseOriginal(_this, panel, forceRepaint, allowForce);

	const char* panelName = _this->GetName(panel);

	if (!g_pOverlayPopupPanel) {
		if (strstr(panelName, "OverlayPopupPanel"))
			g_pOverlayPopupPanel = panel;
	}

	ILuaInterface* pLuaMenu = interfaces::LuaMenu;

	pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);
	pLuaMenu->GetField(-1, "hook");
	pLuaMenu->GetField(-1, "Call");

	pLuaMenu->PushString("PostPanelPaintTraverseEx");
	pLuaMenu->PushNil();

	pLuaMenu->PushString(panelName);

	pLuaMenu->Call(3, 0);
	pLuaMenu->Pop(2);
}

using Whatever_LuaRenderCapture = int(__fastcall*)(void);
Whatever_LuaRenderCapture Whatever_LuaRenderCaptureOriginal = nullptr;

int __fastcall Whatever_LuaRenderCaptureHk(void) {
	ILuaInterface* pLuaMenu = interfaces::LuaMenu;

	pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);
	pLuaMenu->GetField(-1, "hook");
	pLuaMenu->GetField(-1, "Call");

	pLuaMenu->PushString("PreRenderCapture");
	pLuaMenu->PushNil();

	pLuaMenu->Call(2, 0);
	pLuaMenu->Pop(2);

	return Whatever_LuaRenderCaptureOriginal();
}

using IMatRenderContext_ReadPixels = void(__fastcall*)(IMatRenderContext*, int, int, int, int, unsigned char*, void*);
IMatRenderContext_ReadPixels IMatRenderContext_ReadPixelsOriginal = nullptr;

void __fastcall IMatRenderContext_ReadPixelsHk(IMatRenderContext* _this, int x, int y, int w, int h, unsigned char* unk1, void* unk2) {


	return IMatRenderContext_ReadPixelsOriginal(_this, x, y, w, h, unk1, unk2);
}









/* engine.dll: CL_Move, CL_SendMove */
using Engine_CL_Move = void(__fastcall*)(float, bool);
Engine_CL_Move Engine_CL_MoveOriginal = nullptr;

void __fastcall Engine_CL_MoveHk(float flAccumulatedExtraSamples, bool bFinalTick) {
	ILuaInterface* pLuaMenu = interfaces::LuaMenu;

	pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);
	pLuaMenu->GetField(-1, "hook");
	pLuaMenu->GetField(-1, "Call");

	pLuaMenu->PushString("SendMove");
	pLuaMenu->PushNil();

	pLuaMenu->PushNumber(flAccumulatedExtraSamples);
	pLuaMenu->PushBool(bFinalTick);

	pLuaMenu->Call(4, 0);
	pLuaMenu->Pop(2);

	return Engine_CL_MoveOriginal(flAccumulatedExtraSamples, bFinalTick);
}

/* Client->CreateMove */
using HLClient_CreateMoveFn = void(__fastcall*)(CHLClient*, int, float, bool);
HLClient_CreateMoveFn HLClient_CreateMoveOriginal = nullptr;

void __fastcall HLClient_CreateMoveHk(CHLClient* _this, int iSequenceNumber, float flInputSampleTime, bool bActive) {
	HLClient_CreateMoveOriginal(_this, iSequenceNumber, flInputSampleTime, bActive);

	CVerifiedUserCmd* vcmd = interfaces::Input->GetVerifiedCommand(iSequenceNumber);
	CUserCmd* pUserCmd = &vcmd->cmd;

	ILuaInterface* pLuaMenu = interfaces::LuaMenu;

	pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);
	pLuaMenu->GetField(-1, "hook");
	pLuaMenu->GetField(-1, "Call");

	pLuaMenu->PushString("PostClientCreateMove");
	pLuaMenu->PushNil();

	UserData* userdata = (UserData*)pLuaMenu->NewUserdata(sizeof(UserData));
	userdata->data = pUserCmd; 
	userdata->type = Lua::UserCmd;

	pLuaMenu->CreateMetaTableType("CUserCmd", Lua::UserCmd);
	pLuaMenu->SetMetaTable(-2);

	pLuaMenu->PushNumber(iSequenceNumber);
	pLuaMenu->PushNumber(flInputSampleTime);
	pLuaMenu->PushBool(bActive);

	pLuaMenu->Call(6, 0);
	pLuaMenu->Pop(2);

	vcmd->crc = pUserCmd->GetChecksum();
}

/* Input->CreateMove */
using Input_CreateMoveFn = int(__fastcall*)(CInput*, int, float, bool);
Input_CreateMoveFn Input_CreateMoveOriginal = nullptr;

int __fastcall Input_CreateMoveHk(CInput* _this, int iSequenceNumber, float flInputSampleTime, bool bActive) {
	ILuaInterface* pLuaMenu = interfaces::LuaMenu;

	if (pLuaMenu) {
		pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);
		pLuaMenu->GetField(-1, "hook");
		pLuaMenu->GetField(-1, "Call");

		pLuaMenu->PushString("PreInputCreateMove");
		pLuaMenu->PushNil();

		pLuaMenu->PushNumber(iSequenceNumber);
		pLuaMenu->PushNumber(flInputSampleTime);
		pLuaMenu->PushBool(bActive);

		pLuaMenu->Call(5, 0);
		pLuaMenu->Pop(2);
	}

	const int result = Input_CreateMoveOriginal(_this, iSequenceNumber, flInputSampleTime, bActive);

	if (pLuaMenu) {
		pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);
		pLuaMenu->GetField(-1, "hook");
		pLuaMenu->GetField(-1, "Call");

		pLuaMenu->PushString("PostInputCreateMove");
		pLuaMenu->PushNil();

		pLuaMenu->PushNumber(iSequenceNumber);
		pLuaMenu->PushNumber(flInputSampleTime);
		pLuaMenu->PushBool(bActive);

		pLuaMenu->Call(5, 0);
		pLuaMenu->Pop(2);
	}

	return result;
}

/* ClientMode->CreateMove */
using ClientModeShared_CreateMoveFn = bool(__fastcall*)(ClientModeShared*, float, CUserCmd*);
ClientModeShared_CreateMoveFn ClientModeShared_CreateMoveOriginal = nullptr;

bool __fastcall ClientModeShared_CreateMoveHk(ClientModeShared* _this, float flInputSampleTime, CUserCmd* pUserCmd) {
	pLastUserCmd = pUserCmd;

	ILuaInterface* pLuaMenu = interfaces::LuaMenu;

	pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);
	pLuaMenu->GetField(-1, "hook");
	pLuaMenu->GetField(-1, "Call");

	pLuaMenu->PushString("ClientModeCreateMove");
	pLuaMenu->PushNil();

	UserData* userdata = (UserData*)pLuaMenu->NewUserdata(sizeof(UserData));
	userdata->data = pUserCmd;
	userdata->type = Lua::UserCmd;

	pLuaMenu->CreateMetaTableType("CUserCmd", Lua::UserCmd);
	pLuaMenu->SetMetaTable(-2);

	pLuaMenu->PushNumber(flInputSampleTime);

	pLuaMenu->Call(4, 0);
	pLuaMenu->Pop(2);

	static bool bDumpedNetVars = false;

	if (!bDumpedNetVars and interfaces::EngineClient->IsInGame()) {
		//NetVars::Initialize();

		bDumpedNetVars = true;
	}

	return ClientModeShared_CreateMoveOriginal(_this, flInputSampleTime, pUserCmd);
}

/* ClientMode->OverrideView */
using ClientModeShared_OverrideViewFn = bool(__fastcall*)(ClientModeShared*, CViewSetup*);
ClientModeShared_OverrideViewFn ClientModeShared_OverrideViewOriginal = nullptr;

bool __fastcall ClientModeShared_OverrideViewHk(ClientModeShared* _this, CViewSetup* pViewSetup) {
	bool result = ClientModeShared_OverrideViewOriginal(_this, pViewSetup);

	ILuaInterface* pLuaMenu = interfaces::LuaMenu;

	pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);
	pLuaMenu->GetField(-1, "hook");
	pLuaMenu->GetField(-1, "Call");

	pLuaMenu->PushString("ClientModeOverrideView");
	pLuaMenu->PushNil();

	pLuaMenu->PushVector(pViewSetup->origin);
	pLuaMenu->PushAngle(pViewSetup->angles);
	pLuaMenu->PushNumber(pViewSetup->fov);

	pLuaMenu->Call(5, 3);

	if (pLuaMenu->IsType(-3, Lua::Vector))
		pViewSetup->origin = pLuaMenu->GetVector(-3);
	
	if (pLuaMenu->IsType(-2, Lua::Angle))
		pViewSetup->angles = pLuaMenu->GetAngle(-2);

	if (pLuaMenu->IsType(-1, Lua::Number))
		pViewSetup->fov = pLuaMenu->GetNumber(-1);

	pLuaMenu->Pop(5);

	return result;
}

/* HLTVCamera->CreateMove */
using HLTVCamera_CreateMoveFn = double(__fastcall*)(void*, CUserCmd*);
HLTVCamera_CreateMoveFn HLTVCamera_CreateMoveOriginal = nullptr;

double __fastcall HLTVCamera_CreateMoveHk(void* _this, CUserCmd* pUserCmd) {
	pLastUserCmd = pUserCmd;

	ILuaInterface* pLuaMenu = interfaces::LuaMenu;

	pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);
	pLuaMenu->GetField(-1, "hook");
	pLuaMenu->GetField(-1, "Call");

	pLuaMenu->PushString("HLTVCameraCreateMove");
	pLuaMenu->PushNil();

	UserData* userdata = (UserData*)pLuaMenu->NewUserdata(sizeof(UserData));
	userdata->data = pUserCmd;
	userdata->type = Lua::UserCmd;

	pLuaMenu->CreateMetaTableType("CUserCmd", Lua::UserCmd);
	pLuaMenu->SetMetaTable(-2);

	pLuaMenu->Call(3, 0);
	pLuaMenu->Pop(2);

	return HLTVCamera_CreateMoveOriginal(_this, pUserCmd);
}

/* vaudio_speex->speex_warning_int */
using Whatever_speex_warning_intFn = unsigned int(__fastcall*)(int, const char*, void*);
Whatever_speex_warning_intFn Whatever_speex_warning_intOriginal = nullptr;

unsigned int __fastcall Whatever_speex_warning_intHk(int a, const char* b, void* c) {
	std::cout << "speex_warning_int" << std::endl;

	return Whatever_speex_warning_intOriginal(a, b, c);
}

/* CLuaNetworkedVars::CLuaNetworkedVars */
using LuaNetworkedVars_LuaNetworkedVars_Fn = void*(__fastcall*)(void*);
LuaNetworkedVars_LuaNetworkedVars_Fn LuaNetworkedVars_LuaNetworkedVars_Original = nullptr;

void* __fastcall LuaNetworkedVars_LuaNetworkedVars_Hk(void* _this) {
	void* result = LuaNetworkedVars_LuaNetworkedVars_Original(_this);

	std::cout << "LuaNetworkedVars initialized!" << std::endl;

	LuaNetworkedVars::Initialize(_this);

	return result;
}

/* CLuaNetworkedVars::PushNetworkedVar */
using LuaNetworkedVars_PushNetworkedVar_Fn = int(__fastcall*)(void*, CBaseEntity*, const char*);
LuaNetworkedVars_PushNetworkedVar_Fn LuaNetworkedVars_PushNetworkedVar_Original = nullptr;

int __fastcall LuaNetworkedVars_PushNetworkedVar_Hk(void* _this, CBaseEntity* entity, const char* key) {
	int result = LuaNetworkedVars_PushNetworkedVar_Original(_this, entity, key);

	if (result == 1) {
		ILuaInterface* pMenuState = interfaces::LuaMenu;

		pMenuState->PushSpecial(Lua::SPECIAL_GLOBAL);
		pMenuState->GetField(-1, "hook");
		pMenuState->GetField(-1, "Call");

		pMenuState->PushString("LuaPushNetworkedVar");
		pMenuState->PushNil();
		 
		if (entity) {
			UserData* userdata = (UserData*)pMenuState->NewUserdata(sizeof(UserData));
			userdata->data = entity;
			userdata->type = Lua::Entity;

			pMenuState->CreateMetaTableType("Entity", Lua::Entity);
			pMenuState->SetMetaTable(-2);
		}
		else {
			pMenuState->PushNil();
		}

		pMenuState->PushString(key);

		pMenuState->Call(4, 0);
		pMenuState->Pop(2);
	}

	return result;
}

/* Lua->GetNWString */
using Lua_GetNWString_Fn = int(__fastcall*)(void*);
Lua_GetNWString_Fn Lua_GetNWString_Original = nullptr;

int __fastcall Lua_GetNWString_Detour(void* _unknown) {
	int result = Lua_GetNWString_Original(_unknown);

	return result;
}

/* C_PlayerResource::C_PlayerResource */
using PlayerResource_PlayerResource_Fn = void* (__fastcall*)(unsigned int, unsigned int);
PlayerResource_PlayerResource_Fn PlayerResource_PlayerResource_Original = nullptr;

void* __fastcall PlayerResource_PlayerResource_Hk(unsigned int a1, unsigned int a2) {
	void* _this = PlayerResource_PlayerResource_Original(a1, a2);

	std::cout << "PlayerResource initialized!" << std::endl;

	PlayerResource::Initialize(_this);

	return _this;
}

/* vguimatsurface */

/* MatSystemSurface->OnScreenSizeChanged */
using MatSystemSurface_OnScreenSizeChanged_Fn = int(__fastcall*)(CMatSystemSurface*, int, int);
MatSystemSurface_OnScreenSizeChanged_Fn MatSystemSurface_OnScreenSizeChanged_Original = nullptr;

int __fastcall MatSystemSurface_OnScreenSizeChanged_Detour(CMatSystemSurface* _this, int screenWidth, int screenHeight) {
	ILuaInterface* pMenuState = interfaces::LuaMenu;

	if (!pMenuState) 
		return MatSystemSurface_OnScreenSizeChanged_Original(_this, screenWidth, screenHeight);

	CEngineClient* pEngineClient = interfaces::EngineClient;

	if (!pEngineClient)
		return MatSystemSurface_OnScreenSizeChanged_Original(_this, screenWidth, screenHeight);

	int newScreenWidth, newScreenHeight;

	pEngineClient->GetScreenSize(newScreenWidth, newScreenHeight);

	pMenuState->PushSpecial(Lua::SPECIAL_GLOBAL);

	pMenuState->GetField(-1, "hook");
	pMenuState->GetField(-1, "Call");

	pMenuState->PushString("OnScreenSizeChanged");
	pMenuState->PushNil();

	pMenuState->PushNumber(screenWidth);
	pMenuState->PushNumber(screenHeight);

	pMenuState->PushNumber(newScreenWidth);
	pMenuState->PushNumber(newScreenHeight);

	pMenuState->Call(6, 0);
	pMenuState->Pop(2);

	return MatSystemSurface_OnScreenSizeChanged_Original(_this, screenWidth, screenHeight);
}













void hooks::Initialize() {
	if (MH_Initialize() == MH_OK) {
		CLuaShared* pLuaShared = interfaces::LuaShared;

		if (pLuaShared) {
			void* CLuaShared_CreateLuaInterfaceTarget = vmt::get<void*>(pLuaShared, 4);

			Create("lua_shared->CLuaShared->CreateLuaInterface", CLuaShared_CreateLuaInterfaceTarget, (void*)CLuaShared_CreateLuaInterfaceHk, (void**)&CLuaShared_CreateLuaInterfaceOriginal);

			void* CLuaShared_CloseLuaInterfaceTarget = vmt::get<void*>(pLuaShared, 5);

			Create("lua_shared->CLuaShared->CloseLuaInterface", CLuaShared_CloseLuaInterfaceTarget, (void*)CLuaShared_CloseLuaInterfaceHk, (void**)&CLuaShared_CloseLuaInterfaceOriginal);
		}

		ClientModeShared* pClientModeShared = interfaces::ClientMode;

		if (pClientModeShared) {
			void* ClientModeShared_CreateMoveTarget = vmt::get<void*>(pClientModeShared, 21);

			Create("client->ClientModeShared->CreateMove", ClientModeShared_CreateMoveTarget, (void*)ClientModeShared_CreateMoveHk, (void**)&ClientModeShared_CreateMoveOriginal);
		
			void* ClientModeShared_OverrideViewTarget = vmt::get<void*>(pClientModeShared, 16);

			Create("client->ClientModeShared->OverrideView", ClientModeShared_OverrideViewTarget, (void*)ClientModeShared_OverrideViewHk, (void**)&ClientModeShared_OverrideViewOriginal);
		}

		CHLClient* pHLClient = interfaces::Client;

		if (pHLClient) {
			void* CHLClient_CreateMoveTarget = vmt::get<void*>(pHLClient, 21);

			Create("client->CHLClient->CreateMove", CHLClient_CreateMoveTarget, (void*)HLClient_CreateMoveHk, (void**)&HLClient_CreateMoveOriginal);

			void* CHLClient_ViewRenderTarget = vmt::get<void*>(pHLClient, 26);

			Create("client->CHLClient->ViewRender", CHLClient_ViewRenderTarget, (void*)HLClient_ViewRenderHk, (void**)&HLClient_ViewRenderOriginal);
		}

		CInput* pInput = interfaces::Input;

		if (pInput) {
			void* Input_CreateMoveTarget = vmt::get<void*>(pInput, 3);

			Create("client->CInput->CreateMove", Input_CreateMoveTarget, (void*)Input_CreateMoveHk, (void**)&Input_CreateMoveOriginal);
		}

		IPanel* pPanel = interfaces::Panel;

		if (pPanel) {
			void* IPanel_PaintTraverseTarget = vmt::get<void*>(pPanel, 41);

			Create("vgui2->IPanel->PaintTraverse", IPanel_PaintTraverseTarget, (void*)IPanel_PaintTraverseHk, (void**)&IPanel_PaintTraverseOriginal);
		}

		CMaterialSystem* pMaterialSystem = interfaces::MaterialSystem;

		IMatRenderContext* pRenderContext = pMaterialSystem->GetRenderContext();
		
		if (pRenderContext) {
			void* IMatRenderContext_ReadPixelsTarget = vmt::get<void*>(pRenderContext, 11);

			// Create("IMatRenderContext->ReadPixels", IMatRenderContext_ReadPixelsTarget, (void*)IPanel_PaintTraverseHk, (void**)&IPanel_PaintTraverseOriginal);
		}

		void* Engine_CL_MoveTarget = (void*)FindPattern("engine.dll", "40 55 53 48 8D AC 24 ?? ?? ?? ?? B8 ?? ?? ?? ?? E8 ?? ?? ?? ?? 48 2B E0 0F 29 B4 24 ?? ?? ?? ??");

		Create("engine->CL_Move", Engine_CL_MoveTarget, (void*)Engine_CL_MoveHk, (void**)&Engine_CL_MoveOriginal);

		void* Whatever_LuaRenderCaptureTarget = (void*)FindPattern("client.dll", "40 55 53 48 8D 6C 24 ?? 48 81 EC ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 48 33 C4 48 89 45 2F");

		Create("client->real_render_Capture", Whatever_LuaRenderCaptureTarget, (void*)Whatever_LuaRenderCaptureHk, (void**)&Whatever_LuaRenderCaptureOriginal);



		void* Whatever_MakeLuaNULLEntityTarget = (void*)FindPattern("client.dll", "48 83 EC 48 48 8D 4C 24 ?? E8 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ??");

		Create("client->MakeLuaNULLEntity", Whatever_MakeLuaNULLEntityTarget, (void*)Whatever_MakeLuaNULLEntityHk, (void**)&Whatever_MakeLuaNULLEntityOriginal);

		void* HLTVCamera_CreateMoveTarget = (void*)FindPattern("client.dll", "48 85 D2 74 17 48 81 C1 ?? ?? ?? ?? 48 3B CA 74 0B 41 B8 ?? ?? ?? ?? E9 ?? ?? ?? ??");

		Create("client->HLTVCamera->CreateMove", HLTVCamera_CreateMoveTarget, (void*)HLTVCamera_CreateMoveHk, (void**)&HLTVCamera_CreateMoveOriginal);

		// Lua 'GetNWString' function
		void* Lua_GetNWString_Target = (void*)FindPattern("client.dll", "40 53 48 83 EC 20 48 8B D1 48 8B 49 78 48 8B 01 FF 90 ?? ?? ?? ?? FF 05 ?? ?? ?? ?? 33 D2 8D 4A 01 E8 ?? ?? ?7 ?? 48 8B 0D ?? ?? ?? ?? 48 8B D8 48 85 C0 48 8B 01 75 42 BA ?? ?? ?? ?? FF 90 ?? ?? ?? ?? 48 8B D8 48 85 C0 74 7D 48 8B 10 48 8B C8 FF 92 ?? ?? ?? ?? 84 C0 75 6D 48 8B 0D ?? ?? ?? ?? 48 8B D3 4C 8B 01 41 FF 90 ?? ?? ?? ?? B8 ?? ?? ?? ?? 48 83 C4 20 5B C3 BA ?? ?? ?? ?? FF 90 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ?? 48 8B D3 4C 8B C0 E8 ?? ?? ?? ?? 85 C0 75 47");

		Create("Lua->GetNWString", Lua_GetNWString_Target, (void*)Lua_GetNWString_Detour, (void**)&Lua_GetNWString_Original);

		// LuaNetworkedVars->LuaNetworkedVars
		void* LuaNetworkedVars_LuaNetworkedVars_Target = (void*)FindPattern("client.dll", "40 53 48 83 EC 20 48 8B D9 48 8D 41 1C");

		Create("client->LuaNetworkedVars->LuaNetworkedVars", LuaNetworkedVars_LuaNetworkedVars_Target, (void*)LuaNetworkedVars_LuaNetworkedVars_Hk, (void**)&LuaNetworkedVars_LuaNetworkedVars_Original);

		// LuaNetworkedVars->PushNetworkedVar
		void* LuaNetworkedVars_PushNetworkedVar_Target = (void*)FindPattern("client.dll", "48 89 5C 24 ?? 48 89 6C 24 ?? 48 89 74 24 ?? 57 48 83 EC 70 49 8B E8 48 8B F9 48 85 D2 74 58 48 8B 02 48 8B CA FF 50 10 8B 18 83 FB FF 74 48 8B F3 81 E6 ?? ?? ?? ?? 74 3E");

		Create("client->LuaNetworkedVars->PushNetworkedVar", LuaNetworkedVars_PushNetworkedVar_Target, (void*)LuaNetworkedVars_PushNetworkedVar_Hk, (void**)&LuaNetworkedVars_PushNetworkedVar_Original);

		// C_PlayerResource->C_PlayerResource 
		void* PlayerResource_PlayerResource_Target = (void*)FindPattern("client.dll", "48 89 6C 24 ?? 48 89 74 24 ?? 57 48 83 EC 20 8B E9 8B F2 B9 ?? ?? ?? ?? E8 ?? ?? ?? ?? 48 8B F8 48 85 C0 0F 84 ?? ?? ?? ?? 48 8B C8 48 89 5C 24 ?? E8 ?? ?? ?? ?? 48 8D 05 ?? ?? ?? ?? 33 D2");

		Create("client->C_PlayerResource->C_PlayerResource", PlayerResource_PlayerResource_Target, (void*)PlayerResource_PlayerResource_Hk, (void**)&PlayerResource_PlayerResource_Original);

		// vguimatsurface
		CMatSystemSurface* pMatSystemSurface = interfaces::Surface;

		if (pMatSystemSurface) {
			void* CMatSurface_PaintTraverseExTarget = vmt::get<void*>(pMatSystemSurface, 119);

			//Create("vguimatsurface->CMatSurface->PaintTraverseEx", CMatSurface_PaintTraverseExTarget, (void*)CMatSystemSurface_PaintTraverseExHk, (void**)&CMatSystemSurface_PaintTraverseExOriginal);
		}

		void* MatSystemSurface_OnScreenSizeChanged_Target = (void*)FindPattern("vguimatsurface.dll", "48 89 5C 24 ?? 48 89 74 24 ?? 57 48 83 EC 40 41 8B F8");

		Create("vguimatsurface->MatSystemSurface->OnScreenSizeChanged", MatSystemSurface_OnScreenSizeChanged_Target, (void*)MatSystemSurface_OnScreenSizeChanged_Detour, (void**)&MatSystemSurface_OnScreenSizeChanged_Original);





		//  

		//void* Whatever_speex_warning_intTarget = (void*)FindPattern("vaudio_speex.dll", "E8 ?? ?? ?? ?? EB C0");

		//Create("vaudio_speex->speex_warning_int", Whatever_speex_warning_intTarget, (void*)Whatever_speex_warning_intHk, (void**)&Whatever_speex_warning_intOriginal);
	}
}

int hooks::PushNetworkedVar(void* pLuaNetworkedVars, CBaseEntity* entity, const char* key) {
	return LuaNetworkedVars_PushNetworkedVar_Original(pLuaNetworkedVars, entity, key);
}