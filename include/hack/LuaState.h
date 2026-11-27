#pragma once

namespace Hack
{
	namespace LuaState 
	{
		inline bool bSupressVMEvents = false;

		extern int SetupHook(ILuaInterface* pLuaInterface, const char* eventName);
		extern bool CallHook(ILuaInterface* pLuaInterface, int iArgs, int iResults, int iStackSize);

		extern void PushCFunction(ILuaInterface* pLuaInterface, const char* functionName, CFunction functionCallback, int iStackPos = -3);

		extern void Startup(ILuaInterface* pLuaInterface);
		extern void CreateClasses(ILuaInterface* pLuaInterface);
	}

	namespace LuaAPI
	{
		extern int LoadString(luaState*);
		extern int PushSpecial(luaState*);
		extern int RunStringEx(luaState*);
		extern int SupressVMEvents(luaState*);

		extern int ConVarGetFlags(luaState*);
		extern int ConVarSetFlags(luaState*);
	}

	namespace LuaLib {
		namespace EntityList {
			extern int GetEntity(luaState*);
			extern int GetCount(luaState*);
			extern int GetHighestEntityIndex(luaState*);
		}
	}

	namespace LuaClass {
		extern int MetaIndex(luaState*);
		extern int MetaNewIndex(luaState*);

		namespace UserCmd {
			extern int MetaToString(luaState*);

			extern int CommandNumber(luaState*);
			extern int SetCommandNumber(luaState*);

			extern int TickCount(luaState*);
			extern int SetTickCount(luaState*);

			extern int GetViewAngles(luaState*);
			extern int SetViewAngles(luaState*);

			extern int GetForwardMove(luaState*);
			extern int SetForwardMove(luaState*);

			extern int GetSideMove(luaState*);
			extern int SetSideMove(luaState*);

			extern int GetUpMove(luaState*);
			extern int SetUpMove(luaState*);

			extern int GetButtons(luaState*);
			extern int HasButtons(luaState*);

			extern int SetButtons(luaState*);
			extern int AddButtons(luaState*);
			extern int RemoveButtons(luaState*);
			extern int ClearButtons(luaState*);

			extern int GetImpulse(luaState*);
			extern int SetImpulse(luaState*);

			extern int SelectWeapon(luaState*);

			extern int GetRandomSeed(luaState*);
			extern int SetRandomSeed(luaState*);

			extern int ForceRandomSeed(luaState*);

			extern int GetMouseX(luaState*);
			extern int SetMouseX(luaState*);

			extern int GetMouseY(luaState*);
			extern int SetMouseY(luaState*);

			extern int GetMouseWheel(luaState*);
			extern int SetMouseWheel(luaState*);

			extern int HasBeenPredicted(luaState*);

			extern int GetWorldClicking(luaState*);
			extern int SetWorldClicking(luaState*);

			extern int GetWorldClickDirection(luaState*);
			extern int SetWorldClickDirection(luaState*);

			extern int IsTyping(luaState*);
			extern int SetTyping(luaState*);

			extern int IsForced(luaState*);

			extern int GetChecksum(luaState*);
		}

		namespace Entity {
			extern int MetaToString(luaState*);

			/* IClientNetworkable */
			extern int EntityIndex(luaState*);

			extern int GetClass(luaState*);

			extern int IsDormant(luaState*);

			/* ICollideable */
			extern int OBBMinsPreScaled(luaState*);
			extern int OBBMaxsPreScaled(luaState*);
			extern int OBBCenterPreScaled(luaState*);

			extern int OBBMins(luaState*);
			extern int OBBMaxs(luaState*);
			extern int OBBCenter(luaState*);

			extern int GetCollisionOrigin(luaState*);
			extern int SetCollisionOrigin(luaState*);

			extern int GetCollisionAngles(luaState*);
			extern int SetCollisionAngles(luaState*);

			extern int CollisionToWorldTransform(luaState*);

			extern int GetSolid(luaState*);
			extern int SetSolid(luaState*);

			extern int GetSolidFlags(luaState*);
			extern int SetSolidFlags(luaState*);

			extern int GetCollisionGroup(luaState*);
			extern int SetCollisionGroup(luaState*);

			/* IClientRenderable */
			extern int GetRenderOrigin(luaState*);
			extern int SetRenderOrigin(luaState*);

			extern int GetRenderBounds(luaState*);
			extern int GetRenderBoundsWorldspace(luaState*);

			extern int GetRenderAngles(luaState*);
			extern int SetRenderAngles(luaState*);

			extern int ShouldDraw(luaState*);

			extern int IsTwoPass(luaState*);
			extern int IsTransparent(luaState*);

			extern int IgnoresZBuffer(luaState*);

			extern int UsesPowerOfTwoFrameBufferTexture(luaState*);
			extern int UsesFullFrameBufferTexture(luaState*);

			extern int ShouldReceiveProjectedTextures(luaState*);

			extern int RenderableToWorldTransform(luaState*);

			extern int IsShadowDirty(luaState*);
			extern int MarkShadowDirty(luaState*);

			extern int GetShadowCastDistance(luaState*);
			extern int GetShadowCastDirection(luaState*);

			extern int ShadowCastType(luaState*);

			extern int LookupAttachment(luaState*);
			extern int GetAttachment(luaState*);

			extern int GetBody(luaState*);
			extern int SetBody(luaState*);

			extern int GetSkin(luaState*);
			extern int SetSkin(luaState*);

			extern int GetFxBlend(luaState*);
			extern int SetFxBlend(luaState*);

			extern int GetModel(luaState*);

			extern int DrawModel(luaState*);

			/* IClientEntity */
			extern int GetAbsOrigin(luaState*);
			extern int SetAbsOrigin(luaState*);

			extern int GetAbsAngles(luaState*);
			extern int SetAbsAngles(luaState*);

			/* CBaseEntity */
			extern int GetNetworkOrigin(luaState*);
			extern int SetNetworkOrigin(luaState*);

			extern int GetNetworkAngles(luaState*);
			extern int SetNetworkAngles(luaState*);
		}
	}
}