#pragma once

class CLuaShared
{
public:
	virtual ~CLuaShared() = 0;

	virtual void Init(void* (*)(const char*, int*), bool, void*, void*) = 0;
	virtual void Shutdown() = 0;
	virtual void DumpStats() = 0;
	virtual ILuaInterface* CreateLuaInterface(unsigned char, bool) = 0;
	virtual void CloseLuaInterface(ILuaInterface*) = 0;
	virtual ILuaInterface* GetLuaInterface(unsigned char) = 0;
	virtual void* LoadFile(void* path, void* pathId, bool fromDatatable, bool fromFile) = 0;
	virtual void* GetCache(void*);
	virtual void MountLua(const char*) = 0;
	virtual void MountLuaAdd(const char*, const char*) = 0;
	virtual void UnMountLua(const char*) = 0;
	virtual void SetFileContents(const char*, const char*) = 0;
	virtual void SetLuaFindHook(void*) = 0;
	virtual void FindScripts(void*, void*, void*) = 0;
	virtual const char* GetStackTraces() = 0;
	virtual void InvalidateCache(void*) = 0;
	virtual void EmptyCache() = 0;
};