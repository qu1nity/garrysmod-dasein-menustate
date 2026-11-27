#include "../../Include/Include.h"

/* CLuaShared->CloseLuaInterface */
using CLuaShared_CloseLuaInterface_Fn = void(__fastcall*)(CLuaShared*, ILuaInterface*);
CLuaShared_CloseLuaInterface_Fn CLuaShared_CloseLuaInterface_Original = nullptr;

void __fastcall CLuaShared_CloseLuaInterface_Detour(CLuaShared* _this, ILuaInterface* pLuaInterface)
{
	ILuaInterface* pMenuState = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

	std::cout << "[Debug] Lua interface closed <0x" << std::hex << pLuaInterface << ">" << std::endl;

	if (pMenuState)
	{
		int iStackSize = Hack::LuaState::SetupHook(pMenuState, "CloseLuaInterface");

		if (iStackSize >= 0)
		{
			if (pLuaInterface->IsClient())
			{
				pMenuState->PushNumber(Lua::STATE_CLIENT);
			}
			else if (pLuaInterface->IsServer())
			{
				pMenuState->PushNumber(Lua::STATE_SERVER);
			}
			else if (pLuaInterface->IsMenu())
			{
				pMenuState->PushNumber(Lua::STATE_MENU);
			}
			else
			{
				pMenuState->PushNumber(-1);
			}

			Hack::LuaState::CallHook(pMenuState, 1, 0, iStackSize);
		}
	}

	CLuaShared_CloseLuaInterface_Original(_this, pLuaInterface);
}

/* CLuaShared->CreateLuaInterface */
using CLuaShared_CreateLuaInterface_Fn = ILuaInterface*(__fastcall*)(CLuaShared*, int, bool);
CLuaShared_CreateLuaInterface_Fn CLuaShared_CreateLuaInterface_Original = nullptr;

ILuaInterface* __fastcall CLuaShared_CreateLuaInterface_Detour(CLuaShared* _this, int iLuaState, bool bNew)
{
	ILuaInterface* pRetLuaInterface = CLuaShared_CreateLuaInterface_Original(_this, iLuaState, bNew);

	std::cout << "[Debug] Lua interface created [" << iLuaState << "] <0x" << std::hex << pRetLuaInterface << ">" << std::endl;

	ILuaInterface* pMenuState = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

	if (pMenuState)
	{
		int iStackSize = Hack::LuaState::SetupHook(pMenuState, "CreateLuaInterface");

		if (iStackSize >= 0)
		{
			pMenuState->PushNumber(iLuaState);
			pMenuState->PushBool(bNew);

			Hack::LuaState::CallHook(pMenuState, 2, 0, iStackSize);
		}
	}

	return pRetLuaInterface;
}

/* CLuaInterface->RunStringEx */
using CLuaInterface_RunStringEx_Fn = bool(__fastcall*)(ILuaInterface*, const char*, const char*, const char*, bool, bool, bool, bool);
CLuaInterface_RunStringEx_Fn CLuaInterface_RunStringEx_Original = nullptr;

bool __fastcall CLuaInterface_RunStringEx_Detour(ILuaInterface* _this, const char* filename, const char* path, const char* stringToRun, bool bRun, bool bPrintErrors, bool bDontPushErrors, bool bNoReturns)
{
	ILuaInterface* pMenuState = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

	if (pMenuState)
	{
		int iStackSize = Hack::LuaState::SetupHook(pMenuState, "RunStringEx");

		if (iStackSize >= 0)
		{
			if (_this->IsClient())
			{
				pMenuState->PushNumber(Lua::STATE_CLIENT);
			}
			else if (_this->IsServer())
			{
				pMenuState->PushNumber(Lua::STATE_SERVER);
			}
			else if (_this->IsMenu())
			{
				pMenuState->PushNumber(Lua::STATE_MENU);
			}
			else
			{
				pMenuState->PushNumber(-1);
			}

			pMenuState->PushString(filename);
			pMenuState->PushString(stringToRun);

			Hack::LuaState::CallHook(pMenuState, 3, 1, iStackSize);

			if (pMenuState->IsType(-1, Lua::String))
				stringToRun = pMenuState->GetString(-1);

			pMenuState->Pop(pMenuState->Top() - iStackSize);
		}
	}

	return CLuaInterface_RunStringEx_Original(_this, filename, path, stringToRun, bRun, bPrintErrors, bDontPushErrors, bNoReturns);
}

/* MakeLuaNULLEntity */
using MakeLuaNULLEntity_Fn = void(__fastcall*)(void);
MakeLuaNULLEntity_Fn MakeLuaNULLEntity_Original = nullptr;

void __fastcall MakeLuaNULLEntity_Detour(void) 
{
	ILuaInterface* pMenuState = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

	if (pMenuState)
	{
		int iStackSize = Hack::LuaState::SetupHook(pMenuState, "MakeLuaNULLEntity");

		if (iStackSize >= 0)
			Hack::LuaState::CallHook(pMenuState, 0, 0, iStackSize);
	}

	std::cout << "[Debug] NULL entity created" << std::endl;

	MakeLuaNULLEntity_Original();
}

/* lj_vmevent_call */
using lj_vmevent_call_Fn = int(__fastcall*)(void*, ptrdiff_t);
lj_vmevent_call_Fn lj_vmevent_call_Original = nullptr;

int __fastcall lj_vmevent_call_Detour(void* pLuaState, ptrdiff_t argBase)
{
	if (!Hack::LuaState::bSupressVMEvents)
		return lj_vmevent_call_Original(pLuaState, argBase);

	return 0;
}




















/* vgui2: VPanelWrapper->IPanel->PaintTraverse */
using VPanelWrapper_PaintTraverse_Fn = void(__fastcall*)(VPanelWrapper*, VPanel*, bool, bool);
VPanelWrapper_PaintTraverse_Fn VPanelWrapper_PaintTraverse_Original = nullptr;

void __fastcall VPanelWrapper_PaintTraverse_Detour(VPanelWrapper* panelWrapper, VPanel* panel, bool forceRepaint, bool allowForce) 
{
	VPanelWrapper_PaintTraverse_Original(panelWrapper, panel, forceRepaint, allowForce);

	const char* panelName = panelWrapper->GetName(panel);

	ILuaInterface* pLuaInterface = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

	if (pLuaInterface)
	{
		int iStackSize = Hack::LuaState::SetupHook(pLuaInterface, "PaintTraverse");

		if (iStackSize >= 0)
			pLuaInterface->PushString(panelName);

			Hack::LuaState::CallHook(pLuaInterface, 1, 0, iStackSize);
	}
}

/* vguimatsurface: CMatSystemSurface->OnScreenSizeChanged */
using CMatSystemSurface_OnScreenSizeChanged_Fn = int(__fastcall*)(CMatSystemSurface*, int, int);
CMatSystemSurface_OnScreenSizeChanged_Fn CMatSystemSurface_OnScreenSizeChanged_Original = nullptr;

int __fastcall CMatSystemSurface_OnScreenSizeChanged_Detour(CMatSystemSurface* matSystemSurface, int oldWidth , int oldHeight)
{
	CEngineClient* engineClient = Hack::Interfaces::EngineClient;

	if (!engineClient)
		return CMatSystemSurface_OnScreenSizeChanged_Original(matSystemSurface, oldWidth, oldHeight);

	int newScreenWidth, newScreenHeight;

	engineClient->GetScreenSize(newScreenWidth, newScreenHeight);

	ILuaInterface* pMenuState = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

	if (pMenuState)
	{
		int iStackSize = Hack::LuaState::SetupHook(pMenuState, "OnScreenSizeChanged");

		if (iStackSize >= 0)
		{
			pMenuState->PushNumber(oldWidth);
			pMenuState->PushNumber(oldHeight);
			pMenuState->PushNumber(newScreenWidth);
			pMenuState->PushNumber(newScreenHeight);

			Hack::LuaState::CallHook(pMenuState, 4, 0, iStackSize);
		}
	}

	return CMatSystemSurface_OnScreenSizeChanged_Original(matSystemSurface, oldWidth, oldHeight);
}

/* vguimatsurface: CMatSystemSurface->PaintTraverseEx */
using CMatSystemSurface_PaintTraverseEx_Fn = void(__fastcall*)(CMatSystemSurface*, VPanel*, bool);
CMatSystemSurface_PaintTraverseEx_Fn CMatSystemSurface_PaintTraverseEx_Original = nullptr;

void __fastcall CMatSystemSurface_PaintTraverseEx_Detour(CMatSystemSurface* matSystemSurface, VPanel* panel, bool paintPopups) 
{
	VPanelWrapper* panelWrapper = Hack::Interfaces::PanelWrapper;

	if (panelWrapper)
	{
		const char* panelName = panelWrapper->GetName(panel);

		ILuaInterface* pLuaInterface = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

		if (pLuaInterface)
		{
			int iStackSize = Hack::LuaState::SetupHook(pLuaInterface, "PaintTraverseEx");

			if (iStackSize >= 0)
			{
				pLuaInterface->PushString(panelName);

				Hack::LuaState::CallHook(pLuaInterface, 1, 0, iStackSize);
			}
		}
	}
	
	CMatSystemSurface_PaintTraverseEx_Original(matSystemSurface, panel, paintPopups);
}

/* engine.dll: CNetChan->SendNetMsg */
using CNetChan_SendNetMsg_Fn = bool(__fastcall*)(void*, void*, bool, bool);
CNetChan_SendNetMsg_Fn CNetChan_SendNetMsg_Original = nullptr;

bool __fastcall CNetChan_SendNetMsg_Detour(void* netChannel, void* netMessage, bool forceReliable, bool voice)
{
	ILuaInterface* pLuaInterface = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

	if (pLuaInterface)
	{
		int iStackSize = Hack::LuaState::SetupHook(pLuaInterface, "SendNetMsg");

		if (iStackSize >= 0)
		{
			pLuaInterface->PushBool(forceReliable);
			pLuaInterface->PushBool(voice);

			Hack::LuaState::CallHook(pLuaInterface, 2, 0, iStackSize);
		}
	}

	return CNetChan_SendNetMsg_Original(netChannel, netMessage, forceReliable, voice);
}

/* client.dll: CHLClient->CreateMove */
using CHLClient_CreateMove_Fn = void(__fastcall*)(CHLClient*, int, float, bool);
CHLClient_CreateMove_Fn CHLClient_CreateMove_Original = nullptr;

void __fastcall CHLClient_CreateMove_Detour(CHLClient* hlClient, int sequenceNumber, float inputSampleFrameTime, bool active)
{
	CHLClient_CreateMove_Original(hlClient, sequenceNumber, inputSampleFrameTime, active);

	ILuaInterface* pLuaInterface = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

	if (pLuaInterface)
	{
		int iStackSize = Hack::LuaState::SetupHook(pLuaInterface, "PostCreateMove");

		if (iStackSize >= 0)
		{
			pLuaInterface->PushNumber(sequenceNumber);
			pLuaInterface->PushNumber(inputSampleFrameTime);
			pLuaInterface->PushBool(active);

			Hack::LuaState::CallHook(pLuaInterface, 3, 0, iStackSize);
		}
	}
}

/* client.dll: CHLClient->FrameStageNotify */
using CHLClient_FrameStageNotify_Fn = void(__fastcall*)(CHLClient*, ClientFrameStage_t);
CHLClient_FrameStageNotify_Fn CHLClient_FrameStageNotify_Original = nullptr;

void __fastcall CHLClient_FrameStageNotify_Detour(CHLClient* hlClient, ClientFrameStage_t frameStage)
{	
	CHLClient_FrameStageNotify_Original(hlClient, frameStage);

	ILuaInterface* pLuaInterface = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

	if (pLuaInterface)
	{
		int iStackSize = Hack::LuaState::SetupHook(pLuaInterface, "FrameStageNotify");

		if (iStackSize >= 0)
		{
			pLuaInterface->PushNumber(frameStage);

			Hack::LuaState::CallHook(pLuaInterface, 1, 0, iStackSize);
		}
	}
}

/* client.dll: ClientModeShared->OverrideView */
using ClientModeShared_OverrideView_Fn = bool(__fastcall*)(ClientModeShared*, CViewSetup*);
ClientModeShared_OverrideView_Fn ClientModeShared_OverrideView_Original = nullptr;

bool __fastcall ClientModeShared_OverrideView_Detour(ClientModeShared* clientModeShared, CViewSetup* viewSetup)
{
	bool result = ClientModeShared_OverrideView_Original(clientModeShared, viewSetup);

	ILuaInterface* pLuaInterface = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

	if (pLuaInterface)
	{
		int iStackSize = Hack::LuaState::SetupHook(pLuaInterface, "OverrideView");

		if (iStackSize >= 0)
		{
			pLuaInterface->PushVector(viewSetup->origin);
			pLuaInterface->PushAngle(viewSetup->angles);
			pLuaInterface->PushNumber(viewSetup->fov);

			Hack::LuaState::CallHook(pLuaInterface, 3, 3, iStackSize);

			if (pLuaInterface->IsType(-3, Lua::Vector))
				viewSetup->origin = pLuaInterface->GetVector(-3);

			if (pLuaInterface->IsType(-2, Lua::Angle))
				viewSetup->angles = pLuaInterface->GetAngle(-2);

			if (pLuaInterface->IsType(-1, Lua::Number))
				viewSetup->fov = static_cast<float>(pLuaInterface->GetNumber(-1));

			pLuaInterface->Pop(pLuaInterface->Top() - iStackSize);
		}
	}

	return result;
}

/* client.dll: ClientModeShared->CreateMove */
using ClientModeShared_CreateMove_Fn = bool(__fastcall*)(ClientModeShared*, float*, CUserCmd*);
ClientModeShared_CreateMove_Fn ClientModeShared_CreateMove_Original = nullptr;

bool __fastcall ClientModeShared_CreateMove_Detour(ClientModeShared* clientModeShared, float* inputSampleFrameTime, CUserCmd* userCommand)
{
	ILuaInterface* pLuaInterface = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

	if (pLuaInterface)
	{
		int iStackSize = Hack::LuaState::SetupHook(pLuaInterface, "PreCreateMove");

		if (iStackSize >= 0)
		{
			pLuaInterface->PushUserType(userCommand, Lua::UserCmd);

			Hack::LuaState::CallHook(pLuaInterface, 1, 0, iStackSize);
		}
	}

	return ClientModeShared_CreateMove_Original(clientModeShared, inputSampleFrameTime, userCommand);
}

/* gameoverlayrenderer64.dll: IDirect3DDevice9->EndScene */
using IDirect3DDevice9_EndScene_Fn = HRESULT(__stdcall*)(IDirect3DDevice9*);
IDirect3DDevice9_EndScene_Fn IDirect3DDevice9_EndScene_Original = nullptr;

static IDirect3DStateBlock9* pixelState = nullptr;
static std::mutex hookMutex;

HRESULT __stdcall IDirect3DDevice9_EndScene_Detour(IDirect3DDevice9* pD3dDevice)
{
	HRESULT result = IDirect3DDevice9_EndScene_Original(pD3dDevice);

	const void* returnAddress = _ReturnAddress();

	static const void* gameoverlayReturnAddress = 0;

	if (!gameoverlayReturnAddress) {
		MEMORY_BASIC_INFORMATION info;
		VirtualQuery(returnAddress, &info, sizeof(MEMORY_BASIC_INFORMATION));

		char moduleName[MAX_PATH];
		GetModuleFileNameA((HMODULE)info.AllocationBase, moduleName, MAX_PATH);

		if (strstr(moduleName, "gameoverlay"))
			gameoverlayReturnAddress = returnAddress;
	}

	hookMutex.lock();

	ILuaInterface* pMenuState = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

	if (pMenuState)
	{
		int iStackSize = Hack::LuaState::SetupHook(pMenuState, returnAddress == gameoverlayReturnAddress ? "GameOverlayEndScene" : "EndScene");

		if (iStackSize >= 0)
			Hack::LuaState::CallHook(pMenuState, 0, 0, iStackSize);
	}

	hookMutex.unlock();

	/*
	if (returnAddress == gameOverlayHook)
	{
		pD3dDevice->CreateStateBlock(D3DSBT_ALL, &pixelState);

		pixelState->Capture();

		IDirect3DVertexDeclaration9* vertexDeclaration = NULL;
		pD3dDevice->GetVertexDeclaration(&vertexDeclaration);

		IDirect3DVertexShader9* vertexShader = NULL;
		pD3dDevice->GetVertexShader(&vertexShader);

		pD3dDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
		pD3dDevice->SetRenderState(D3DRS_FOGENABLE, FALSE);
		pD3dDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
		pD3dDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);

		pD3dDevice->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
		pD3dDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
		pD3dDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
		pD3dDevice->SetRenderState(D3DRS_STENCILENABLE, FALSE);

		pD3dDevice->SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, TRUE);
		pD3dDevice->SetRenderState(D3DRS_ANTIALIASEDLINEENABLE, TRUE);

		pD3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
		pD3dDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
		pD3dDevice->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
		pD3dDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
		pD3dDevice->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_INVDESTALPHA);
		pD3dDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
		pD3dDevice->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_ONE);

		pD3dDevice->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
		pD3dDevice->SetRenderState(D3DRS_COLORWRITEENABLE, 0xffffffff);

		pD3dDevice->SetFVF(D3DFVF_XYZRHW | D3DFVF_TEX1);

		pD3dDevice->SetPixelShader(NULL);
		pD3dDevice->SetVertexShader(NULL);

		pD3dDevice->SetTexture(0, NULL);

		color_t color(255, 0, 0);

		Vertex_t pVertex[4];
		pVertex[0] = Vertex_t(0, 0, color);
		pVertex[1] = Vertex_t(250, 0, color);
		pVertex[2] = Vertex_t(0, 250, color);
		pVertex[3] = Vertex_t(250, 250, color);

		pD3dDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, pVertex, sizeof(Vertex_t));
		
		pixelState->Apply();
		pixelState->Release();

		pD3dDevice->SetVertexDeclaration(vertexDeclaration);
		pD3dDevice->SetVertexShader(vertexShader);
	}
	*/

	return result;
}

/* gameoverlayrenderer64.dll: IDirect3DDevice9->Present */
using IDirect3DDevice9_Present_Fn = HRESULT(__stdcall*)(IDirect3DDevice9*, CONST RECT*, CONST RECT*, HWND, CONST RGNDATA*);
IDirect3DDevice9_Present_Fn IDirect3DDevice9_Present_Original = nullptr;

HRESULT __stdcall IDirect3DDevice9_Present_Detour(IDirect3DDevice9* pD3dDevice, CONST RECT* src, CONST RECT* dest, HWND wnd, CONST RGNDATA* dirtyRegion)
{
	hookMutex.lock();

	ILuaInterface* pMenuState = Hack::Interfaces::LuaShared->GetLuaInterface(Lua::STATE_MENU);

	if (pMenuState)
	{
		int iStackSize = Hack::LuaState::SetupHook(pMenuState, "RenderPresent");

		if (iStackSize >= 0)
			Hack::LuaState::CallHook(pMenuState, 0, 0, iStackSize);
	}

	hookMutex.unlock();

	return IDirect3DDevice9_Present_Original(pD3dDevice, src, dest, wnd, dirtyRegion);
}

namespace Hack::Hooks
{
	bool Initialize() {
		if (MH_Initialize() != MH_OK)
			return false;

		void* CLuaShared_CreateLuaInterface_Target = Utility::VMT::Get<void*>(Hack::Interfaces::LuaShared, 4);

		if (!Create("CLuaShared->CreateLuaInterface", CLuaShared_CreateLuaInterface_Target, (void*)CLuaShared_CreateLuaInterface_Detour, (void**)&CLuaShared_CreateLuaInterface_Original))
			return false;

		void* CLuaShared_CloseLuaInterface_Target = Utility::VMT::Get<void*>(Hack::Interfaces::LuaShared, 5);

		if (!Create("CLuaShared->CloseLuaInterface", CLuaShared_CloseLuaInterface_Target, (void*)CLuaShared_CloseLuaInterface_Detour, (void**)&CLuaShared_CloseLuaInterface_Original))
			return false;

		void* CLuaInterface_RunStringEx_Target = (void*)Utility::FindPattern("lua_shared.dll", "40 55 53 56 57 41 54 41 56 41 57 48 8D AC 24 ?? ?? ?? ?? 48 81 EC ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 48 33 C4 48 89 85 ?? ?? ?? ?? 49 8B F1");

		if (!Create("CLuaInterface->RunStringEx", CLuaInterface_RunStringEx_Target, (void*)CLuaInterface_RunStringEx_Detour, (void**)&CLuaInterface_RunStringEx_Original))
			return false;
		
		void* VPanelWrapper_PaintTraverse_Target = (void*)Utility::FindPattern("vgui2.dll", "48 89 5C 24 ?? 57 48 83 EC 20 48 8B 01 41 0F B6 D9");

		if (!Create("VPanelWrapper->PaintTraverse", VPanelWrapper_PaintTraverse_Target, (void*)VPanelWrapper_PaintTraverse_Detour, (void**)&VPanelWrapper_PaintTraverse_Original))
			return false;

		void* CMatSystemSurface_OnScreenSizeChanged_Target = (void*)Utility::FindPattern("vguimatsurface.dll", "48 89 5C 24 ?? 48 89 74 24 ?? 57 48 83 EC 40 41 8B F8");

		if (!Create("CMatSystemSurface->OnScreenSizeChanged", CMatSystemSurface_OnScreenSizeChanged_Target, (void*)CMatSystemSurface_OnScreenSizeChanged_Detour, (void**)&CMatSystemSurface_OnScreenSizeChanged_Original))
			return false;

		void* CMatSystemSurface_PaintTraverseEx_Target = (void*)Utility::FindPattern("vguimatsurface.dll", "48 89 5C 24 ?? 48 89 6C 24 ?? 56 57 41 54 41 56 41 57 48 83 EC 30 0F 29 74 24 ??");

		if (!Create("CMatSystemSurface->PaintTraverseEx", CMatSystemSurface_PaintTraverseEx_Target, (void*)CMatSystemSurface_PaintTraverseEx_Detour, (void**)&CMatSystemSurface_PaintTraverseEx_Original))
			return false;

		void* CNetChan_SendNetMsg_Target = (void*)Utility::FindPattern("engine.dll", "48 89 5C 24 ?? 48 89 6C 24 ?? 48 89 7C 24 ?? 41 56 48 83 EC 20 48 8B D9 45 0F B6 F1");

		if (!Create("CNetChan->SendNetMsg", CNetChan_SendNetMsg_Target, (void*)CNetChan_SendNetMsg_Detour, (void**)&CNetChan_SendNetMsg_Original))
			return false;

		void* CHLClient_CreateMove_Target = (void*)Utility::FindPattern("client.dll", "48 89 5C 24 ?? 48 89 74 24 ?? 57 48 83 EC 40 8B F2 0F 29 74 24 ??");

		if (!Create("CHLClient->CreateMove", CHLClient_CreateMove_Target, (void*)CHLClient_CreateMove_Detour, (void**)&CHLClient_CreateMove_Original))
			return false;

		void* CHLClient_FrameStageNotify_Target = (void*)Utility::FindPattern("client.dll", "48 83 EC 28 89 15 ?? ?? ?? ??");

		if (!Create("CHLClient->FrameStageNotify", CHLClient_FrameStageNotify_Target, (void*)CHLClient_FrameStageNotify_Detour, (void**)&CHLClient_FrameStageNotify_Original))
			return false;

		void* ClientModeShared_OverrideView_Target = Utility::VMT::Get<void*>(Hack::Interfaces::ClientMode, 16);

		if (!Create("ClientModeShared->OverrideView", ClientModeShared_OverrideView_Target, (void*)ClientModeShared_OverrideView_Detour, (void**)&ClientModeShared_OverrideView_Original))
			return false;

		void* ClientModeShared_CreateMove_Target = Utility::VMT::Get<void*>(Hack::Interfaces::ClientMode, 21);

		if (!Create("ClientModeShared->CreateMove", ClientModeShared_CreateMove_Target, (void*)ClientModeShared_CreateMove_Detour, (void**)&ClientModeShared_CreateMove_Original))
			return false;

		void* MakeLuaNULLEntity_Target = (void*)Utility::FindPattern("client.dll", "48 83 EC 48 48 8D 4C 24 ?? E8 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ??");

		Create("MakeLuaNULLEntity", MakeLuaNULLEntity_Target, (void*)MakeLuaNULLEntity_Detour, (void**)&MakeLuaNULLEntity_Original);

		void* lj_vmevent_call_Target = (void*)Utility::FindPattern("lua_shared.dll", "48 89 5C 24 ?? 48 89 6C 24 ?? 48 89 74 24 ?? 57 48 83 EC 20 48 8B 79 10 45 33 C9 48 8B D9 0F B6 87 ?? ?? ?? ??");

		Create("lj_vmevent_call", lj_vmevent_call_Target, (void*)lj_vmevent_call_Detour, (void**)&lj_vmevent_call_Original);

		/*
		void* IDirect3DDevice9_EndScene_Target = Utility::VMT::Get<void*>(Hack::Interfaces::D3dDevice, 42);

		if (!Create("IDirect3DDevice9->EndScene", IDirect3DDevice9_EndScene_Target, (void*)IDirect3DDevice9_EndScene_Detour, (void**)&IDirect3DDevice9_EndScene_Original))
			return false;

		void* IDirect3DDevice9_Present_Target = Utility::VMT::Get<void*>(Hack::Interfaces::D3dDevice, 17);

		if (!Create("IDirect3DDevice9->Present", IDirect3DDevice9_Present_Target, (void*)IDirect3DDevice9_Present_Detour, (void**)&IDirect3DDevice9_Present_Original))
			return false;
		*/

		return true;
	}

	bool Create(const char* hookName, void* pTarget, void* pDetour, void** pOriginal) {
		MH_STATUS status = MH_CreateHook(pTarget, pDetour, pOriginal);

		if (status == MH_OK) {
			status = MH_EnableHook(pTarget);

			if (status == MH_OK) {
				std::cout << "[Hooks] Detour created: " << hookName << ", <0x" << std::hex << pTarget << ">" << std::endl;

				return true;
			}
		}

		SetConsoleTextAttribute(hConsole, BACKGROUND_RED);

		std::cout << "[Hooks] Failed to detour " << hookName << ", status " << status << std::endl;

		SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY);

		return false;
	}
}