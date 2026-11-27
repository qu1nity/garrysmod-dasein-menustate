#pragma once

class CClientEntityList
{
public:
	virtual IClientNetworkable* GetClientNetworkable(int index) = 0;
	virtual IClientNetworkable* GetClientNetworkableFromHandle(CBaseHandle handle) = 0;
	virtual IClientUnknown*		GetClientUnknownFromHandle(CBaseHandle handle) = 0;

	virtual IClientEntity*		GetClientEntity(int index) = 0;
	virtual IClientEntity*		GetClientEntityFromHandle(CBaseHandle handle) = 0;

	virtual int					NumberOfEntities(bool bIncludeNonNetworkable) = 0;

	virtual int					GetHighestEntityIndex(void) = 0;

	virtual void				SetMaxEntities(int nMax) = 0;
	virtual int					GetMaxEntities() = 0;
};

#define VCLIENTENTITYLIST_INTERFACE_VERSION	"VClientEntityList003"