#pragma once

class CBaseHandle;

class IHandleEntity {
public:
	virtual ~IHandleEntity() {}

	virtual void				SetRefEHandle(const CBaseHandle& handle) = 0;
	virtual const CBaseHandle&  GetRefEHandle() const = 0;
};

enum ShouldTransmitState_t {
	SHOULDTRANSMIT_START = 0,
	SHOULDTRANSMIT_END
};

enum DataUpdateType_t {
	DATA_UPDATE_CREATED = 0,
	DATA_UPDATE_DATATABLE_CHANGED
};

class IClientUnknown;

class IClientNetworkable {
public:
	virtual IClientUnknown*		GetIClientUnknown() = 0;
	virtual void				Release() = 0;
	virtual ClientClass*		GetClientClass() = 0;
	virtual void				NotifyShouldTransmit(ShouldTransmitState_t state) = 0;
	virtual void				OnPreDataChanged(DataUpdateType_t updateType) = 0;
	virtual void				OnDataChanged(DataUpdateType_t updateType) = 0;
	virtual void				PreDataUpdate(DataUpdateType_t updateType) = 0;
	virtual void				PostDataUpdate(DataUpdateType_t updateType) = 0;
	virtual bool				IsDormant(void) = 0;
	virtual int					EntityIndex(void) const = 0;
	virtual void				ReceiveMessage(int classID, void* msg) = 0;
	virtual void*				GetDataTableBasePtr() = 0;
	virtual void				SetDestroyedOnRecreateEntities(void) = 0;
	virtual void				OnDataUnchangedInPVS() = 0;
};

struct model_t {
	int pad;
	char* name;
};

class IClientRenderable
{
public:
	virtual void*				GetIClientUnknown() = 0;
	virtual Vector const&		GetRenderOrigin() = 0;
	virtual Angle const&		GetRenderAngles() = 0;
	virtual bool				ShouldDraw() = 0;
	virtual bool				IsTransparent() = 0;
	virtual bool				UsesPowerOfTwoFrameBufferTexture() = 0;
	virtual bool				UsesFullFrameBufferTexture() = 0;
	virtual void*				GetShadowHandle() = 0;
	virtual void*				RenderHandle() = 0;
	virtual void*				GetModel() = 0;
	virtual int                 DrawModel(int flags, const void* instance) = 0;
	virtual int                 GetBody() = 0;
	virtual void                GetColorModulation(float* color) = 0;
	virtual bool                LODTest() = 0;
	virtual bool                SetupBones(matrix3x4_t* pBoneToWorldOut, int nMaxBones, int boneMask, float currentTime) = 0;
	virtual void                SetupWeights(const matrix3x4_t* pBoneToWorld, int nFlexWeightCount, float* pFlexWeights, float* pFlexDelayedWeights) = 0;
	virtual void                DoAnimationEvents(void) = 0;
	virtual void*				GetPVSNotifyInterface() = 0;
	virtual void                GetRenderBounds(Vector& mins, Vector& maxs) = 0;
	virtual void                GetRenderBoundsWorldspace(Vector& mins, Vector& maxs) = 0;
	virtual void                GetShadowRenderBounds(Vector& mins, Vector& maxs, int shadowType) = 0;
	virtual bool                ShouldReceiveProjectedTextures(int flags) = 0;
	virtual bool                GetShadowCastDistance(float* pDist, int shadowType) const = 0;
	virtual bool                GetShadowCastDirection(Vector* pDirection, int shadowType) const = 0;
	virtual bool                IsShadowDirty() = 0;
	virtual void                MarkShadowDirty(bool bDirty) = 0;
	virtual IClientRenderable*	GetShadowParent() = 0;
	virtual IClientRenderable*	FirstShadowChild() = 0;
	virtual IClientRenderable*	NextShadowPeer() = 0;
	virtual int					ShadowCastType() = 0;
	virtual void				CreateModelInstance() = 0;
	virtual void*				GetModelInstance() = 0;
	virtual const matrix3x4_t&	RenderableToWorldTransform() = 0;
	virtual int                 LookupAttachment(const char* pAttachmentName) = 0;
	virtual bool				GetAttachment(int number, Vector& origin, QAngle& angles) = 0;
	virtual bool                GetAttachment(int number, matrix3x4_t& matrix) = 0;
	virtual float*				GetRenderClipPlane(void) = 0;
	virtual int					GetSkin() = 0;
	virtual void                OnThreadedDrawSetup() = 0;
	virtual bool                UsesFlexDelayedWeights() = 0;
	virtual void                RecordToolMessage() = 0;
	virtual bool                ShouldDrawForSplitScreenUser(int nSlot) = 0;
	virtual signed char         OverrideAlphaModulation(signed char nAlpha) = 0;
	virtual signed char         OverrideShadowAlphaModulation(signed char nAlpha) = 0;
};

class CCollisionProperty {
public:
	virtual Vector& 			GetEntityHandle(void) = 0;
	virtual Vector& 			OBBMinsPreScaled(void)const = 0;
	virtual Vector& 			OBBMaxsPreScaled(void)const = 0;
	virtual Vector& 			OBBMins(void)const = 0;
	virtual Vector& 			OBBMaxs(void)const = 0;
	virtual void 				WorldSpaceTriggerBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs)const = 0;
	virtual bool 				TestCollision(void*, unsigned int mask, void*) = 0;
	virtual bool 				TestHitboxes(void*, unsigned int mask, void*) = 0;
	virtual int 				GetCollisionModelIndex(void) = 0;
	virtual void* 				GetCollisionModel(void) = 0;
	virtual void* 				GetCollisionOrigin(void)const = 0;
	virtual void* 				GetCollisionAngles(void)const = 0;
	virtual void* 				CollisionToWorldTransform(void)const = 0;
	virtual void* 				GetSolid(void)const = 0;
	virtual void* 				GetSolidFlags(void)const = 0;
	virtual void* 				GetIClientUnknown(void) = 0;
	virtual void* 				GetCollisionGroup(void)const = 0;
	virtual void* 				WorldSpaceSurroundingBounds(Vector*, Vector*) = 0;
	virtual void* 				ShouldTouchTrigger(int)const = 0;
	virtual void* 				GetRootParentToWorldTransform(void)const = 0;
};

class CBaseEntity;

class IClientUnknown : public IHandleEntity {
public:
	virtual CCollisionProperty*	GetCollideable() = 0;
	virtual IClientNetworkable* GetClientNetworkable() = 0;
	virtual IClientRenderable*  GetClientRenderable() = 0;
	virtual void*				GetIClientEntity() = 0;
	virtual CBaseEntity*		GetBaseEntity() = 0;
	virtual void*				GetClientThinkable() = 0;
};

class IClientEntity : public IClientUnknown {
public:  
	virtual const Vector&		GetAbsOrigin(void) const = 0;
	virtual const Angle&		GetAbsAngles(void) const = 0;
	virtual void*				GetMouth(void) = 0;
	virtual void*				GetSoundSpatialization(SpatializationInfo_t&) = 0;
};

class CBaseAnimating;
class CBaseCombatWeapon;

class CBaseEntity : public IClientEntity {
public:
	IClientUnknown* GetClientUnknown() {
		return reinterpret_cast<IClientUnknown*>(this);
	}

public:
	CBaseAnimating* GetBaseAnimating() {
		return vmt::call<CBaseAnimating*>(this, 39);
	}

	int GetTeamNumber() {
		return vmt::call<int>(this, 77);
	}

	int GetHealth() {
		return vmt::call<int>(this, 108);
	}

	int GetMaxHealth() {
		return vmt::call<int>(this, 109);
	}

	bool IsAlive() {
		return vmt::call<bool>(this, 129);
	}

	void GetEyePos(Vector& vEyePos) {
		return vmt::call<void>(this, 139, &vEyePos);
	}

	CBaseEntity* GetObserverTarget() {
		return vmt::call<CBaseEntity*>(this, 294);
	}

	bool IsDormant() {
		return *(bool*)((uintptr_t)this + 0x1FA);
	}

	int GetFlags() {
		return *(int*)((uintptr_t)this + 0x440);
	}

	char GetMoveType() {
		return *(char*)((uintptr_t)this + 0x1F4);
	}

	char GetEffects() {
		return *(char*)((uintptr_t)this + 0xB0);
	}

	int GetObserverMode() {
		return *(int*)((uintptr_t)this + 0x2CC4);
	}

	int GetHitboxSet() {
		return *(int*)((uintptr_t)this + 0x16D8);
	}

public:
	template <typename templateType>
	templateType GetNetVar(const char* netvarName) {
		int offset = NetVars::VarMap[netvarName];

		return *reinterpret_cast<templateType*>(reinterpret_cast<uintptr_t>(this) + offset);
	}

	template <typename templateType>
	void SetNetVar(const char* netvarName, templateType typeVar) {
		int offset = NetVars::VarMap[netvarName];

		*reinterpret_cast<templateType*>(reinterpret_cast<uintptr_t>(this) + offset) = typeVar;
	}

	const char* GetClassname() {
		using GetClassnameFn = const char*(__fastcall*)(void*);
		static GetClassnameFn _GetClassname = (GetClassnameFn)GetAbsAddr((uintptr_t)FindPattern("client.dll", "E8 ?? ?? ?? ?? 4D 8B 47 10"), 1, 6);

		return _GetClassname(this);
	}

	void InvalidateBoneCache() {
		using InvalidateBoneCacheFn = void(__fastcall*)(void*);
		static InvalidateBoneCacheFn _InvalidateBoneCache = (InvalidateBoneCacheFn)GetAbsAddr((uintptr_t)FindPattern("client.dll", "E8 ?? ?? ?? ?? 48 8B 06 8B D3"), 1, 6);

		return _InvalidateBoneCache(this);
	}
	
	CBaseCombatWeapon* GetActiveWeapon() {
		using GetActiveWeaponFn = CBaseCombatWeapon*(__fastcall*)(void*);
		static GetActiveWeaponFn _GetActiveWeapon = (GetActiveWeaponFn)FindPattern("client.dll", "40 53 48 83 EC 20 48 3B 0D ?? ?? ?? ??");

		return _GetActiveWeapon(this);
	}
};

class CBaseAnimating : public CBaseEntity {
public:
	void GetBonePosition(int boneId, Vector& origin, Angle& angles) {
		using GetBonePositionFn = void(__fastcall*)(void*, int, Vector&, Angle&);
		static GetBonePositionFn _GetBonePosition = (GetBonePositionFn)GetAbsAddr((uintptr_t)FindPattern("client.dll", "E8 ?? ?? ?? ?? 4C 8B 0F 48 63 CE"), 1, 6);
	
		return _GetBonePosition(this, boneId, origin, angles);
	}

	int LookupBone(const char* boneName) {
		using LookupBoneFn = int(__fastcall*)(void*, const char*);
		static LookupBoneFn _LookupBone = (LookupBoneFn)GetAbsAddr((uintptr_t)FindPattern("client.dll", "E8 ?? ?? ?? ?? 83 F8 FF 74 28"), 1, 5);

		return _LookupBone(this, boneName);
	}
	
};

class CBaseCombatWeapon : public CBaseAnimating {
public:
	const char* GetPrintName() {
		return vmt::call<const char*>(this, 367);
	}
};