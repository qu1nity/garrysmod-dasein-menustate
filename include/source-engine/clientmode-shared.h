#pragma once

enum HeadtrackMovementMode_t
{
	HMM_SHOOTFACE_MOVEFACE = 0,		
	HMM_SHOOTFACE_MOVETORSO,		
	HMM_SHOOTMOUSE_MOVEFACE,		
	HMM_SHOOTBOUNDEDMOUSE_LOOKFACE_MOVEFACE,
	HMM_SHOOTBOUNDEDMOUSE_LOOKFACE_MOVEMOUSE,
	HMM_SHOOTMOVELOOKMOUSEFACE,		
	HMM_SHOOTMOVEMOUSE_LOOKFACE,	
	HMM_SHOOTMOVELOOKMOUSE,			
	HMM_LAST,
	HMM_NOOVERRIDE = HMM_LAST		
};

class ClientModeShared
{
public:
	virtual ~ClientModeShared();

	virtual void		Init();
	virtual void		InitViewport();
	virtual void		VGui_Shutdown();
	virtual void		Shutdown();
	virtual void		LevelInit(const char* newmap);
	virtual void		LevelShutdown(void);
	virtual void		Enable();
	virtual void		Disable();
	virtual void		Layout();
	virtual void		ReloadScheme(bool flushLowLevel);
	virtual void		OverrideView(CViewSetup* pSetup);
	virtual bool		ShouldDrawDetailObjects();
	virtual bool		ShouldDrawEntity(void* pEnt);
	virtual bool		ShouldDrawLocalPlayer(void* pPlayer);
	virtual bool		ShouldDrawViewModel();
	virtual bool		ShouldDrawParticles();
	virtual bool		ShouldDrawCrosshair(void);
	virtual bool		ShouldBlackoutAroundHUD();

	virtual HeadtrackMovementMode_t ShouldOverrideHeadtrackControl();

	virtual void		AdjustEngineViewport(int& x, int& y, int& width, int& height);
	virtual void		PreRender(CViewSetup* pSetup);
	virtual void		PostRender();
	virtual void		PostRenderVGui();
	virtual void		ProcessInput(bool bActive);
	virtual bool		CreateMove(float flInputSampleTime, void* cmd);
	virtual void		Update();
	virtual int			KeyInput(int down, ButtonCode_t keynum, const char* pszCurrentBinding);
	virtual int			HudElementKeyInput(int down, ButtonCode_t keynum, const char* pszCurrentBinding);
	virtual void		OverrideMouseInput(float* x, float* y);
	virtual void		StartMessageMode(int iMessageModeType);
	virtual void*		GetMessagePanel();
	virtual void		ActivateInGameVGuiContext(void* pPanel);
	virtual void		DeactivateInGameVGuiContext();
	virtual bool		ShouldDrawFog(void);
	virtual float		GetViewModelFOV(void);
	virtual void*		GetViewport();
	virtual void*		GetViewportAnimationController();
	virtual void		FireGameEvent(void* event);
	virtual bool		CanRecordDemo(char* errorMsg, int length);
	virtual int			HandleSpectatorKeyInput(int down, ButtonCode_t keynum, const char* pszCurrentBinding);
	virtual void		ComputeVguiResConditions(void* pkvConditions);
	virtual wchar_t*	GetServerName();
	virtual void		SetServerName(wchar_t* name);
	virtual wchar_t*	GetMapName();
	virtual void		SetMapName(wchar_t* name);
	virtual bool		DoPostScreenSpaceEffects(const CViewSetup* pSetup);
	virtual void		DisplayReplayMessage(const char* pLocalizeName, float flDuration, bool bUrgent, const char* pSound, bool bDlg);
	virtual bool		IsInfoPanelAllowed();
	virtual void		InfoPanelDisplayed();
	virtual bool		IsHTMLInfoPanelAllowed();
	virtual void		OnDemoRecordStart(char const* pDemoBaseName);
	virtual void		OnDemoRecordStop();
};