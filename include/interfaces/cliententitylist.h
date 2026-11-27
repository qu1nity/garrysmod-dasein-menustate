#pragma once

class IClientEntityList {
public:
	virtual IClientNetworkable* GetClientNetworkable(int entIndex) = 0;
	virtual IClientNetworkable* GetClientNetworkableFromHandle(CBaseHandle hEnt) = 0;
	virtual IClientUnknown*		GetClientUnknownFromHandle(CBaseHandle hEnt) = 0;

	virtual CBaseEntity*		GetClientEntity(int entIndex) = 0;
	virtual CBaseEntity*		GetClientEntityFromHandle(CBaseHandle hEnt) = 0;

	virtual int					NumberOfEntities(bool bIncludeNonNetworkable) = 0;

	virtual int					GetHighestEntityIndex(void) = 0;

	virtual void				SetMaxEntities(int maxents) = 0;
	virtual int					GetMaxEntities() = 0;
};