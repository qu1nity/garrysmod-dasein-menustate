#pragma once

enum ClientFrameStage_t
{
	FRAME_UNDEFINED = -1,		
	FRAME_START,
	FRAME_NET_UPDATE_START,
	FRAME_NET_UPDATE_POSTDATAUPDATE_START,
	FRAME_NET_UPDATE_POSTDATAUPDATE_END,
	FRAME_NET_UPDATE_END,
	FRAME_RENDER_START,
	FRAME_RENDER_END
};

class CGlobalVarsBase;
class CViewSetup;
class ClientClass;

class CHLClient 
{
public:
	virtual void* 			Init(void* (*)(char const*, int*), void* (*)(char const*, int*), CGlobalVarsBase*, void*) = 0;
	virtual void* 			PostInit(void) = 0;
	virtual void* 			Shutdown(void) = 0;
	virtual void* 			ReplayInit(void* (*)(char const*, int*)) = 0;
	virtual void* 			ReplayPostInit(void) = 0;
	virtual void* 			LevelInitPreEntity(char const*) = 0;
	virtual void* 			LevelInitPostEntity(void) = 0;
	virtual void* 			LevelShutdown(void) = 0;
	virtual ClientClass* 	GetAllClasses(void) = 0;
	virtual void* 			HudVidInit(void) = 0;
	virtual void* 			HudProcessInput(bool) = 0;
	virtual void* 			HudUpdate(bool) = 0;
	virtual void* 			HudReset(void) = 0;
	virtual void* 			HudText(char const*) = 0;
	virtual void 			IN_ActivateMouse(void) = 0;
	virtual void 			IN_DeactivateMouse(void) = 0;
	virtual void 			IN_Accumulate(void) = 0;
	virtual void 			IN_ClearStates(void) = 0;
	virtual bool 			IN_IsKeyDown(char const* keyName, bool& isdown) = 0;
	virtual void* 			IN_OnMouseWheeled(int) = 0;
	virtual void 			CreateMove(int sequence_number, float input_sample_frametime, bool active) = 0;
	virtual void* 			ExtraMouseSample(float, bool) = 0;
	virtual void* 			IN_KeyEvent(int, void*, char const*) = 0;
	virtual void* 			WriteUsercmdDeltaToBuffer(void*, int, int, bool) = 0;
	virtual void* 			EncodeUserCmdToBuffer(void*, int) = 0;
	virtual void* 			DecodeUserCmdFromBuffer(void*, int) = 0;
	virtual void* 			View_Render(void*) = 0;
	virtual void 			RenderView(const CViewSetup& view, int nClearFlags, int whatToDraw) = 0;
	virtual void 			View_Fade(void*) = 0;
	virtual void 			SetCrosshairAngle(Angle const&) = 0;
	virtual void 			InitSprite(void*, char const*) = 0;
	virtual void 			ShutdownSprite(void*) = 0;
	virtual int 			GetSpriteSize(void)const = 0;
	virtual void 			VoiceStatus(int entindex, int bTalking) = 0;
	virtual void* 			InstallStringTableCallback(char const*) = 0;
	virtual void 			FrameStageNotify(ClientFrameStage_t curStage) = 0;
	virtual bool 			DispatchUserMessage(int, void*) = 0;
	virtual void* 			SaveInit(int) = 0;
	virtual void* 			SaveWriteFields(void*, char const*, void*, void*, void*, int) = 0;
	virtual void* 			SaveReadFields(void*, char const*, void*, void*, void*, int) = 0;
	virtual void* 			PreSave(void*) = 0;
	virtual void* 			Save(void*) = 0;
	virtual void* 			WriteSaveHeaders(void*) = 0;
	virtual void* 			ReadRestoreHeaders(void*) = 0;
	virtual void* 			Restore(void*, bool) = 0;
	virtual void* 			DispatchOnRestore(void) = 0;
	virtual void* 			GetStandardRecvProxies(void) = 0;
	virtual void* 			WriteSaveGameScreenshot(char const*) = 0;
	virtual void* 			EmitSentenceCloseCaption(char const*) = 0;
	virtual void* 			EmitCloseCaption(char const*, float) = 0;
	virtual void* 			CanRecordDemo(char*, int)const = 0;
	virtual void* 			OnDemoRecordStart(char const*) = 0;
	virtual void* 			OnDemoRecordStop(void) = 0;
	virtual void* 			OnDemoPlaybackStart(char const*) = 0;
	virtual void* 			OnDemoPlaybackStop(void) = 0;
	virtual bool 			ShouldDrawDropdownConsole(void) = 0;
	virtual int 			GetScreenWidth(void) = 0;
	virtual int 			GetScreenHeight(void) = 0;
	virtual void* 			WriteSaveGameScreenshotOfSize(char const*, int, int, bool, bool) = 0;
	virtual bool 			GetPlayerView(CViewSetup&) = 0;
	virtual void* 			SetupGameProperties(void*) = 0;
	virtual void* 			GetPresenceID(char const*) = 0;
	virtual void* 			GetPropertyIdString(unsigned int) = 0;
	virtual void* 			GetPropertyDisplayString(unsigned int, unsigned int, char*, int) = 0;
	virtual void* 			InvalidateMdlCache(void) = 0;
	virtual void* 			IN_SetSampleTime(float) = 0;
	virtual void* 			ReloadFilesInList(void*) = 0;
	virtual void* 			StartStatsReporting(void*, bool) = 0;
	virtual void* 			HandleUiToggle(void) = 0;
	virtual bool 			ShouldAllowConsole(void) = 0;
	virtual void*			GetRenamedRecvTableInfos(void) = 0;
	virtual void*			GetClientUIMouthInfo(void) = 0;
	virtual void*			FileReceived(char const*, unsigned int) = 0;
	virtual void*			TranslateEffectForVisionFilter(char const*, char const*) = 0;
	virtual void*			ClientAdjustStartSoundParams(void*) = 0;
	virtual void*			DisconnectAttempt(void) = 0;
	virtual void*			GMOD_ReceiveServerMessage(void*, int) = 0;
	virtual void*			GMOD_DoSnapshots(void) = 0;
	virtual void*			GMOD_VoiceVolume(unsigned int, float) = 0;
	virtual void*			GMOD_OnDrawSkybox(void) = 0;
	virtual void*			IN_MouseWheelAnalog(int) = 0;
	virtual void*			GMOD_RequestLuaFiles(void) = 0;
	virtual void*			GMOD_SignOnStateChanged(int, int, int) = 0;
};

#define CLIENT_DLL_INTERFACE_VERSION "VClient017"