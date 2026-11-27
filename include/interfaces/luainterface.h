#pragma once

class ILuaGameCallback;
class ILuaObject;
class ILuaThreadedCall;

class ILuaObject {
public:
	virtual void Set(ILuaObject* obj) = 0;
	virtual void SetFromStack(int i) = 0;
	virtual void UnReference() = 0;

	virtual int GetType() = 0;
	virtual const char* GetString() = 0;
	virtual float GetFloat() = 0;
	virtual int GetInt() = 0;
	virtual void* GetUserData() = 0;

	virtual void SetMember(const char* name) = 0;
	virtual void SetMember(const char* name, ILuaObject* obj) = 0;
	virtual void SetMember(const char* name, float val) = 0;
	virtual void SetMember(const char* name, bool val) = 0;
	virtual void SetMember(const char* name, const char* val) = 0;
	virtual void SetMember(const char* name, CFunc f) = 0;

	virtual bool GetMemberBool(const char* name, bool b = true) = 0;
	virtual int GetMemberInt(const char* name, int i = 0) = 0;
	virtual float GetMemberFloat(const char* name, float f = 0.0f) = 0;
	virtual const char* GetMemberStr(const char* name, const char* s = "") = 0;
	virtual void* GetMemberUserData(const char* name, void* u = 0) = 0;
	virtual void* GetMemberUserData(float name, void* u = 0) = 0;
	virtual ILuaObject* GetMember(const char* name, ILuaObject* obj) = 0;
	virtual ILuaObject* GetMember(ILuaObject* key, ILuaObject* obj) = 0;

	virtual void SetMetaTable(ILuaObject* obj) = 0;
	virtual void SetUserData(void* obj) = 0;

	virtual void Push() = 0;

	virtual bool isNil() = 0;
	virtual bool isTable() = 0;
	virtual bool isString() = 0;
	virtual bool isNumber() = 0;
	virtual bool isFunction() = 0;
	virtual bool isUserData() = 0;

	virtual ILuaObject* GetMember(float fKey, ILuaObject* obj) = 0;

	virtual void* Remove_Me_1(const char* name, void* = 0) = 0;

	virtual void SetMember(float fKey) = 0;
	virtual void SetMember(float fKey, ILuaObject* obj) = 0;
	virtual void SetMember(float fKey, float val) = 0;
	virtual void SetMember(float fKey, bool val) = 0;
	virtual void SetMember(float fKey, const char* val) = 0;
	virtual void SetMember(float fKey, CFunc f) = 0;

	virtual const char* GetMemberStr(float name, const char* s = "") = 0;

	virtual void SetMember(ILuaObject* k, ILuaObject* v) = 0;
	virtual bool GetBool() = 0;

	virtual bool PushMemberFast(int iStackPos) = 0;
	virtual void SetMemberFast(int iKey, int iValue) = 0;

	virtual void SetFloat(float val) = 0;
	virtual void SetString(const char* val) = 0;

	virtual double GetDouble() = 0;

	virtual void SetMember_FixKey(const char*, float) = 0;
	virtual void SetMember_FixKey(const char*, const char*) = 0;
	virtual void SetMember_FixKey(const char*, ILuaObject*) = 0;
	virtual void SetMember_FixKey(const char*, double) = 0;
	virtual void SetMember_FixKey(const char*, int) = 0;

	virtual bool isBool() = 0;

	virtual void SetMemberDouble(const char*, double) = 0;

	virtual void SetMemberNil(const char*) = 0;
	virtual void SetMemberNil(float) = 0;

	virtual bool RemoveMe() = 0;

	virtual void Init() = 0;

	virtual void SetFromGlobal(const char*) = 0;

	virtual int GetStringLen(unsigned int*) = 0;

	virtual unsigned int GetMemberUInt(const char*, unsigned int) = 0;

	virtual void SetMember(const char*, unsigned long long) = 0;
	virtual void SetMember(const char*, int) = 0;
	virtual void SetReference(int) = 0;

	virtual void RemoveMember(const char*) = 0;
	virtual void RemoveMember(float) = 0;

	virtual bool MemberIsNil(const char*) = 0;

	virtual void SetMemberDouble(float, double) = 0;
	virtual double GetMemberDouble(const char*, double) = 0;
	// NOTE: All members below do NOT exist in ILuaObjects returned from the menusystem!

	virtual CBaseEntity* GetMemberEntity(const char*, CBaseEntity*) = 0;
	virtual void SetMemberEntity(float, CBaseEntity*) = 0;
	virtual void SetMemberEntity(const char*, CBaseEntity*) = 0;
	virtual bool isEntity() = 0;
	virtual CBaseEntity* GetEntity() = 0;
	virtual void SetEntity(CBaseEntity*) = 0;

	virtual void SetMemberVector(const char*, Vector*) = 0;
	virtual void SetMemberVector(const char*, Vector&) = 0;
	virtual void SetMemberVector(float, Vector*) = 0;
	virtual Vector* GetMemberVector(const char*, const Vector*) = 0;
	virtual Vector* GetMemberVector(int) = 0;
	virtual Vector* GetVector() = 0;
	virtual bool isVector() = 0;

	virtual void SetMemberAngle(const char*, Angle*) = 0;
	virtual void SetMemberAngle(const char*, Angle&) = 0;
	virtual Angle* GetMemberAngle(const char*, Angle*) = 0;
	virtual Angle* GetAngle() = 0;
	virtual bool isAngle() = 0;

	virtual void SetMemberMatrix(const char*, VMatrix const*) = 0;
	virtual void SetMemberMatrix(const char*, VMatrix const&) = 0;
	virtual void SetMemberMatrix(float, VMatrix const*) = 0;
	virtual void SetMemberMatrix(int, VMatrix const*) = 0;

	virtual void SetMemberPhysObject(const char*, void*) = 0;
};

class CLuaObject : public ILuaObject
{
public:
	inline ILuaBase* GetLua() const
	{
		return m_pLua;
	}

	inline void SetLua(ILuaBase* Lua)
	{
		m_pLua = Lua;
	}

	inline int GetReference() const
	{
		return m_iReference;
	}

	inline int GetInternalType() const
	{
		return m_iType;
	}

private:
	bool m_bUserData;
	int m_iType;
	int m_iReference;
	ILuaBase* m_pLua;
};

class CCommand;

class ILuaInterface : public ILuaBase
{
public:
	virtual bool Init(ILuaGameCallback*, bool) = 0;
	virtual void Shutdown() = 0;
	virtual void Cycle() = 0;
	virtual ILuaObject* Global() = 0;
	virtual ILuaObject* GetObject(int index) = 0;
	virtual void PushLuaObject(ILuaObject* obj) = 0;
	virtual void PushLuaFunction(CFunc func) = 0;
	virtual void LuaError(const char* err, int index) = 0;
	virtual void TypeError(const char* name, int index) = 0;
	virtual void CallInternal(int args, int rets) = 0;
	virtual void CallInternalNoReturns(int args) = 0;
	virtual bool CallInternalGetBool(int args) = 0;
	virtual const char* CallInternalGetString(int args) = 0;
	virtual bool CallInternalGet(int args, ILuaObject* obj) = 0;
	virtual void NewGlobalTable(const char* name) = 0;
	virtual ILuaObject* NewTemporaryObject() = 0;
	virtual bool isUserData(int index) = 0;
	virtual ILuaObject* GetMetaTableObject(const char* name, int type) = 0;
	virtual ILuaObject* GetMetaTableObject(int index) = 0;
	virtual ILuaObject* GetReturn(int index) = 0;
	virtual bool IsServer() = 0;
	virtual bool IsClient() = 0;
	virtual bool IsMenu() = 0;
	virtual void DestroyObject(ILuaObject* obj) = 0;
	virtual ILuaObject* CreateObject() = 0;
	virtual void SetMember(ILuaObject* table, ILuaObject* key, ILuaObject* value) = 0;
	virtual ILuaObject* GetNewTable() = 0;
	virtual void SetMember(ILuaObject* table, float key) = 0;
	virtual void SetMember(ILuaObject* table, float key, ILuaObject* value) = 0;
	virtual void SetMember(ILuaObject* table, const char* key) = 0;
	virtual void SetMember(ILuaObject* table, const char* key, ILuaObject* value) = 0;
	virtual void SetType(unsigned char) = 0;
	virtual void PushLong(long num) = 0;
	virtual int GetFlags(int index) = 0;
	virtual bool FindOnObjectsMetaTable(int objIndex, int keyIndex) = 0;
	virtual bool FindObjectOnTable(int tableIndex, int keyIndex) = 0;
	virtual void SetMemberFast(ILuaObject* table, int keyIndex, int valueIndex) = 0;
	virtual bool RunString(const char* filename, const char* path, const char* stringToRun, bool run, bool showErrors) = 0;
	virtual bool IsEqual(ILuaObject* objA, ILuaObject* objB) = 0;
	virtual void Error(const char* err) = 0;
	virtual const char* GetStringOrError(int index) = 0;
	virtual bool RunLuaModule(const char* name) = 0;
	virtual bool FindAndRunScript(const char* filename, bool run, bool showErrors, const char* stringToRun, bool noReturns) = 0;
	virtual void SetPathID(const char* pathID) = 0;
	virtual const char* GetPathID() = 0;
	virtual void ErrorNoHalt(const char* fmt, ...) = 0;
	virtual void Msg(const char* fmt, ...) = 0;
	virtual void PushPath(const char* path) = 0;
	virtual void PopPath() = 0;
	virtual const char* GetPath() = 0;
	virtual int GetColor(int index) = 0;
	virtual void PushColor(void* color) = 0;
	virtual int GetStack(int level, void* dbg) = 0;
	virtual int GetInfo(const char* what, void* dbg) = 0;
	virtual const char* GetLocal(void* dbg, int n) = 0;
	virtual const char* GetUpvalue(int funcIndex, int n) = 0;
	virtual bool RunStringEx(const char* filename, const char* path, const char* stringToRun, bool run, bool printErrors, bool dontPushErrors, bool noReturns) = 0;
	virtual size_t GetDataString(int index, const char** str) = 0;
	virtual void ErrorFromLua(const char* fmt, ...) = 0;
	virtual const char* GetCurrentLocation() = 0;
	virtual void MsgColour(void* col, const char* fmt, ...) = 0;
	virtual void GetCurrentFile(void* outStr) = 0;
	virtual void CompileString(void* dumper, void* stringToCompile) = 0;
	virtual bool CallFunctionProtected(int, int, bool) = 0;
	virtual void Require(const char* name) = 0;
	virtual const char* GetActualTypeName(int type) = 0;
	virtual void PreCreateTable(int arrelems, int nonarrelems) = 0;
	virtual void PushPooledString(int index) = 0;
	virtual const char* GetPooledString(int index) = 0;
	virtual int AddThreadedCall(ILuaThreadedCall*) = 0;
	virtual void AppendStackTrace(char*, unsigned long) = 0;
	virtual void* CreateConVar(const char*, const char*, const char*, int) = 0;
	virtual void* CreateConCommand(const char*, const char*, int, void (*)(const CCommand&), int (*)(const char*, char(*)[128])) = 0;
	virtual const char* CheckStringOpt(int iStackPos, const char* def) = 0;
	virtual double CheckNumberOpt(int iStackPos, double def) = 0;
	virtual void RegisterMetaTable(const char* name, ILuaObject* tbl) = 0;
};