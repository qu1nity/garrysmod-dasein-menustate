#include "windows.h"

#include <fstream>

#include "../include/sdk.h"

LUA_FUNCTION(Read) {
	LUA->CheckString(1);

	const char* path = LUA->GetString();
	std::ifstream file;
	file.open(path, std::ios_base::binary | std::ios_base::ate);
	if (!file.good()) {
		LUA->PushBool(false);
		return 1;
	}

	auto fileSize = file.tellg();

	// Prevent heap corruption
	if (fileSize == 0) {
		LUA->PushBool(true);
		LUA->PushString("");
		return 2;
	}

	char* buffer = new char[fileSize] {0};
	file.seekg(std::ios::beg);
	file.read(buffer, fileSize);
	file.close();

	LUA->PushBool(true);
	LUA->PushString(buffer, fileSize);

	delete[] buffer;

	return 2;
}

LUA_FUNCTION(Write) {
	LUA->CheckString(1);
	LUA->CheckString(2);

	const char* path = LUA->GetString(1);
	std::ofstream file;
	file.open(path, std::ios_base::binary);
	if (!file.good()) {
		LUA->PushBool(false);
		return 1;
	}

	unsigned int dataSize = 0;
	const char* data = LUA->GetString(2, &dataSize);
	file.write(data, dataSize);
	file.close();

	LUA->PushBool(true);

	return 1;
}


/* Lua NetChannel constructor */
LUA_FUNCTION(NetChannel_Constructor) {
	INetChannel* pNetChan = interfaces::EngineClient->GetNetChannelInfo();

	if (!pNetChan)
		return 0;

	UserData* userdata = (UserData*)LUA->NewUserdata(sizeof(UserData));
	userdata->data = pNetChan;
	userdata->type = iNetChannelType;

	LUA->CreateMetaTableType("NetChannel", iNetChannelType);
	LUA->SetMetaTable(-2);

	return 1;
}

/* Lua NetChannel class */
#define LUA_CHECK_NETCHAN()																\
	LUA->CheckType(1, iNetChannelType);													\
	INetChannel* pNetChan = LUA->GetUserType<INetChannel>(1, iNetChannelType);			\
	if (!pNetChan) return 0;															\

LUA_FUNCTION(NetChannel_tostring) {
	LUA_CHECK_NETCHAN();

	char str[48];

	sprintf_s(str, "NetChannel [%s]", pNetChan->GetAddress());

	LUA->PushString(str);

	return 1;
}

LUA_FUNCTION(NetChannel_GetName) {
	LUA_CHECK_NETCHAN();

	LUA->PushString(pNetChan->GetName());

	return 1;
}

LUA_FUNCTION(NetChannel_GetAddress) {
	LUA_CHECK_NETCHAN();

	LUA->PushString(pNetChan->GetAddress());

	return 1;
}

LUA_FUNCTION(NetChannel_GetTime) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->GetTime());

	return 1;
}

LUA_FUNCTION(NetChannel_GetTimeConnected) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->GetTimeConnected());

	return 1;
}

LUA_FUNCTION(NetChannel_GetBufferSize) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->GetBufferSize());

	return 1;
}

LUA_FUNCTION(NetChannel_GetDataRate) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->GetDataRate());

	return 1;
}

LUA_FUNCTION(NetChannel_IsLoopback) {
	LUA_CHECK_NETCHAN();

	LUA->PushBool(pNetChan->IsLoopback());

	return 1;
}

LUA_FUNCTION(NetChannel_IsTimingOut) {
	LUA_CHECK_NETCHAN();

	LUA->PushBool(pNetChan->IsTimingOut());

	return 1;
}

LUA_FUNCTION(NetChannel_IsPlayback) {
	LUA_CHECK_NETCHAN();

	LUA->PushBool(pNetChan->IsPlayback());

	return 1;
}

LUA_FUNCTION(NetChannel_GetLatency) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);

	LUA->PushNumber(pNetChan->GetLatency(flow));

	return 1;
}

LUA_FUNCTION(NetChannel_GetAvgLatency) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);

	LUA->PushNumber(pNetChan->GetAvgLatency(flow));

	return 1;
}

LUA_FUNCTION(NetChannel_GetAvgLoss) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);

	LUA->PushNumber(pNetChan->GetAvgLoss(flow));

	return 1;
}

LUA_FUNCTION(NetChannel_GetAvgChoke) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);

	LUA->PushNumber(pNetChan->GetAvgChoke(flow));

	return 1;
}

LUA_FUNCTION(NetChannel_GetAvgData) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);

	LUA->PushNumber(pNetChan->GetAvgData(flow));

	return 1;
}

LUA_FUNCTION(NetChannel_GetAvgPackets) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);

	LUA->PushNumber(pNetChan->GetAvgPackets(flow));

	return 1;
}

LUA_FUNCTION(NetChannel_GetTotalData) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);

	LUA->PushNumber(pNetChan->GetTotalData(flow));

	return 1;
}

LUA_FUNCTION(NetChannel_GetSequenceNr) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);

	LUA->PushNumber(pNetChan->GetSequenceNr(flow));

	return 1;
}

LUA_FUNCTION(NetChannel_IsValidPacket) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);
	const int frameNumber = LUA->CheckNumber(3);

	LUA->PushBool(pNetChan->IsValidPacket(flow, frameNumber));

	return 1;
}

LUA_FUNCTION(NetChannel_GetPacketTime) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);
	const int frameNumber = LUA->CheckNumber(3);

	LUA->PushNumber(pNetChan->GetPacketTime(flow, frameNumber));

	return 1;
}

LUA_FUNCTION(NetChannel_GetPacketBytes) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);
	const int frameNumber = LUA->CheckNumber(3);
	const int group = LUA->CheckNumber(4);

	LUA->PushNumber(pNetChan->GetPacketBytes(flow, frameNumber, group));

	return 1;
}

LUA_FUNCTION(NetChannel_GetStreamProgress) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);

	int received, total;

	LUA->PushBool(pNetChan->GetStreamProgress(flow, &received, &total));
	LUA->PushNumber(received);
	LUA->PushNumber(total);

	return 3;
}

LUA_FUNCTION(NetChannel_GetTimeSinceLastReceived) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->GetTimeSinceLastReceived());

	return 1;
}

LUA_FUNCTION(NetChannel_GetCommandInterpolationAmount) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);
	const int frameNumber = LUA->CheckNumber(3);

	LUA->PushNumber(pNetChan->GetCommandInterpolationAmount(flow, frameNumber));

	return 1;
}

LUA_FUNCTION(NetChannel_GetPacketResponseLatency) {
	LUA_CHECK_NETCHAN();

	const int flow = LUA->CheckNumber(2);
	const int frameNumber = LUA->CheckNumber(3);

	int latency, choke;

	pNetChan->GetPacketResponseLatency(flow, frameNumber, &latency, &choke);

	LUA->PushNumber(latency);
	LUA->PushNumber(choke);

	return 2;
}

LUA_FUNCTION(NetChannel_GetRemoteFramerate) {
	LUA_CHECK_NETCHAN();

	float frameTime, frameTimeDeviation;

	pNetChan->GetRemoteFramerate(&frameTime, &frameTimeDeviation);

	LUA->PushNumber(frameTime);
	LUA->PushNumber(frameTimeDeviation);

	return 2;
}

LUA_FUNCTION(NetChannel_GetTimeoutSeconds) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->GetTimeoutSeconds());

	return 1;
}

LUA_FUNCTION(NetChannel_GetDropNumber) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->GetDropNumber());

	return 1;
}

LUA_FUNCTION(NetChannel_GetSocket) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->GetSocket());

	return 1;
}

LUA_FUNCTION(NetChannel_GetChallengeNr) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->GetChallengeNr());

	return 1;
}

LUA_FUNCTION(NetChannel_GetSequenceData) {
	LUA_CHECK_NETCHAN();

	int nOutSequenceNr, nInSequenceNr, nOutSequenceNrAck;

	pNetChan->GetSequenceData(nOutSequenceNr, nInSequenceNr, nOutSequenceNrAck);

	LUA->PushNumber(nOutSequenceNr);
	LUA->PushNumber(nInSequenceNr);
	LUA->PushNumber(nOutSequenceNrAck);

	return 3;
}

LUA_FUNCTION(NetChannel_GetOutSequenceNr) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->m_nOutSequenceNr);

	return 1;
}

LUA_FUNCTION(NetChannel_GetInSequenceNr) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->m_nInSequenceNr);

	return 1;
}

LUA_FUNCTION(NetChannel_GetOutSequenceNrAck) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->m_nOutSequenceNrAck);

	return 1;
}

LUA_FUNCTION(NetChannel_GetChokedPackets) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->m_nChokedPackets);

	return 1;
}

LUA_FUNCTION(NetChannel_GetPacketDrop) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->m_PacketDrop);

	return 1;
}

LUA_FUNCTION(NetChannel_SetSequenceData) {
	LUA_CHECK_NETCHAN();

	int nOutSequenceNr = 0;

	if (LUA->IsType(2, Lua::Number))
		nOutSequenceNr = LUA->GetNumber(2);

	int nInSequenceNr = 0;

	if (LUA->IsType(3, Lua::Number))
		nInSequenceNr = LUA->GetNumber(3);

	int nOutSequenceNrAck = 0;

	if (LUA->IsType(4, Lua::Number))
		nOutSequenceNrAck = LUA->GetNumber(4);

	pNetChan->SetSequenceData(nOutSequenceNr, nInSequenceNr, nOutSequenceNrAck);

	return 0;
}

LUA_FUNCTION(NetChannel_SetOutSequenceNr) {
	LUA_CHECK_NETCHAN();

	pNetChan->m_nOutSequenceNr = LUA->CheckNumber(2);

	return 0;
}

LUA_FUNCTION(NetChannel_SetInSequenceNr) {
	LUA_CHECK_NETCHAN();

	pNetChan->m_nInSequenceNr = LUA->CheckNumber(2);

	return 0;
}

LUA_FUNCTION(NetChannel_SetOutSequenceNrAck) {
	LUA_CHECK_NETCHAN();

	pNetChan->m_nOutSequenceNrAck = LUA->CheckNumber(2);

	return 0;
}

LUA_FUNCTION(NetChannel_SetChokedPackets) {
	LUA_CHECK_NETCHAN();

	pNetChan->m_nChokedPackets = LUA->CheckNumber(2);

	return 0;
}

LUA_FUNCTION(NetChannel_SetPacketDrop) {
	LUA_CHECK_NETCHAN();

	pNetChan->m_PacketDrop = LUA->CheckNumber(2);

	return 0;
}

LUA_FUNCTION(NetChannel_CanPacket) {
	LUA_CHECK_NETCHAN();

	LUA->PushBool(pNetChan->CanPacket());

	return 1;
}

LUA_FUNCTION(NetChannel_IsOverflowed) {
	LUA_CHECK_NETCHAN();

	LUA->PushBool(pNetChan->IsOverflowed());

	return 1;
}

LUA_FUNCTION(NetChannel_IsTimedOut) {
	LUA_CHECK_NETCHAN();

	LUA->PushBool(pNetChan->IsTimedOut());

	return 1;
}

LUA_FUNCTION(NetChannel_HasPendingReliableData) {
	LUA_CHECK_NETCHAN();

	LUA->PushBool(pNetChan->HasPendingReliableData());

	return 1;
}

LUA_FUNCTION(NetChannel_GetNumBitsWritten) {
	LUA_CHECK_NETCHAN();

	bool bReliable = false;

	if (LUA->IsType(2, Lua::Bool))
		bReliable = LUA->GetBool(2);

	LUA->PushNumber(pNetChan->GetNumBitsWritten(bReliable));

	return 1;
}

LUA_FUNCTION(NetChannel_GetMaxRoutablePayloadSize) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->GetMaxRoutablePayloadSize());

	return 1;
}

LUA_FUNCTION(NetChannel_GetProtocolVersion) {
	LUA_CHECK_NETCHAN();

	LUA->PushNumber(pNetChan->GetProtocolVersion());

	return 1;
}

LUA_FUNCTION(NetChannel_SetDataRate) {
	LUA_CHECK_NETCHAN();

	const float flRate = LUA->CheckNumber(2);

	pNetChan->SetDataRate(flRate);

	return 0;
}

LUA_FUNCTION(NetChannel_StartStreaming) {
	LUA_CHECK_NETCHAN();

	const unsigned int challengeNr = LUA->CheckNumber(2);

	LUA->PushBool(pNetChan->StartStreaming(challengeNr));

	return 1;
}

LUA_FUNCTION(NetChannel_ResetStreaming) {
	LUA_CHECK_NETCHAN();

	pNetChan->ResetStreaming();

	return 0;
}

LUA_FUNCTION(NetChannel_SetTimeout) {
	LUA_CHECK_NETCHAN();

	const unsigned int flSeconds = LUA->CheckNumber(2);

	pNetChan->SetTimeout(flSeconds);

	return 1;
}

LUA_FUNCTION(NetChannel_SetChallengeNr) {
	LUA_CHECK_NETCHAN();

	const unsigned int challengeNr = LUA->CheckNumber(2);

	pNetChan->SetChallengeNr(challengeNr);

	return 1;
}

LUA_FUNCTION(NetChannel_Reset) {
	LUA_CHECK_NETCHAN();

	pNetChan->Reset();

	return 0;
}

LUA_FUNCTION(NetChannel_Clear) {
	LUA_CHECK_NETCHAN();

	pNetChan->Clear();

	return 0;
}

LUA_FUNCTION(NetChannel_Shutdown) {
	LUA_CHECK_NETCHAN();

	const char* reason = LUA->CheckString(2);

	pNetChan->Shutdown(reason);

	return 0;
}

LUA_FUNCTION(NetChannel_SendFile) {
	LUA_CHECK_NETCHAN();

	const char* fileName = LUA->CheckString(2);
	const unsigned int transferId = LUA->CheckNumber(3);

	LUA->PushBool(pNetChan->SendFile(fileName, transferId));

	return 1;
}

LUA_FUNCTION(NetChannel_DenyFile) {
	LUA_CHECK_NETCHAN();

	const char* fileName = LUA->CheckString(2);
	const unsigned int transferId = LUA->CheckNumber(3);

	pNetChan->DenyFile(fileName, transferId);

	return 1;
}

LUA_FUNCTION(NetChannel_RequestFile) {
	LUA_CHECK_NETCHAN();

	const char* fileName = LUA->CheckString(2);

	LUA->PushNumber(pNetChan->RequestFile(fileName));

	return 1;
}

/* Lua VMatrix constructor */
LUA_FUNCTION(Matrix_constructor) {
	VMatrix matrix;

	UserData* userdata = (UserData*)LUA->NewUserdata(sizeof(UserData));
	userdata->data = &matrix;
	userdata->type = Lua::Matrix;

	LUA->CreateMetaTableType("VMatrix", Lua::Matrix);
	LUA->SetMetaTable(-2);

	return 1;
}

/* Lua VMatrix class */
#define LUA_CHECK_MATRIX()																\
	LUA->CheckType(1, Lua::Matrix);														\
	VMatrix* pMatrix = LUA->GetUserType<VMatrix>(1, Lua::Matrix);						\
	if (!pMatrix) return 0;																\

LUA_FUNCTION(Matrix_tostring) {
	LUA_CHECK_MATRIX();

	char ret[256];

	sprintf_s(
		ret,
		"[%.5f,\t%.5f,\t%.5f,\t%.5f]\n[%.5f,\t%.5f,\t%.5f,\t%.5f]\n[%.5f,\t%.5f,\t%.5f,\t%.5f]\n[%.5f,\t%.5f,\t%.5f,\t%.5f]",
		pMatrix[0][0],
		pMatrix[0][1],
		pMatrix[0][2],
		pMatrix[0][3],

		pMatrix[1][0],
		pMatrix[1][1],
		pMatrix[1][2],
		pMatrix[1][3],

		pMatrix[2][0],
		pMatrix[2][1],
		pMatrix[2][2],
		pMatrix[2][3],

		pMatrix[3][0],
		pMatrix[3][1],
		pMatrix[3][2],
		pMatrix[3][3]
	);

	LUA->PushString(ret);

	return 1;
}

LUA_FUNCTION(Matrix_GetTranslation) {
	LUA_CHECK_MATRIX();

	Vector vTranslation;

	vTranslation.x = *pMatrix[0][3];
	vTranslation.y = *pMatrix[1][3];
	vTranslation.z = *pMatrix[2][3];

	LUA->PushVector(vTranslation);

	return 1;
}

LUA_FUNCTION(Matrix_GetAngles) {
	LUA_CHECK_MATRIX();

	Angle qAngles;

	float forward[3];
	float left[3];
	float up[3];

	forward[0] = *pMatrix[0][0];
	forward[1] = *pMatrix[1][0];
	forward[2] = *pMatrix[2][0];
	left[0] = *pMatrix[0][1];
	left[1] = *pMatrix[1][1];
	left[2] = *pMatrix[2][1];
	up[2] = *pMatrix[2][2];

	float xyDist = sqrtf(forward[0] * forward[0] + forward[1] * forward[1]);

	if (xyDist > 0.001f) {
		qAngles.y = RAD2DEG(atan2f(forward[1], forward[0]));
		qAngles.p = RAD2DEG(atan2f(-forward[2], xyDist));
		qAngles.r = RAD2DEG(atan2f(left[2], up[2]));
	}
	else {
		qAngles.y = RAD2DEG(atan2f(-left[0], left[1]));
		qAngles.p = RAD2DEG(atan2f(-forward[2], xyDist));
		qAngles.r = 0;
	}

	LUA->PushAngle(qAngles);

	return 1;
}

/* Lua Entity constructor */
LUA_FUNCTION(Entity_Constructor) {
	const int entityIndex = LUA->CheckNumber(1);

	CBaseEntity* pEntity = interfaces::ClientEntityList->GetClientEntity(entityIndex);

	if (!pEntity)
		return 0;

	UserData* userdata = (UserData*)LUA->NewUserdata(sizeof(UserData));
	userdata->data = pEntity;
	userdata->type = Lua::Entity;

	LUA->CreateMetaTableType("Entity", Lua::Entity);
	LUA->SetMetaTable(-2);

	return 1;
}

/* Lua Entity class */
#define LUA_CHECK_ENTITY()																\
	LUA->CheckType(1, Lua::Entity);														\
	CBaseEntity* pEntity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);				\
	if (!pEntity) return 0;																\

LUA_FUNCTION(Entity_tostring) {
	LUA_CHECK_ENTITY();

	IClientNetworkable* pClientNetworkable = pEntity->GetClientNetworkable();
	const int entityIndex = pClientNetworkable->EntityIndex();

	char str[16];

	sprintf_s(str, "Entity [%i]", entityIndex);

	LUA->PushString(str);

	return 1;
}

LUA_FUNCTION(Entity_IsValid) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* pEntity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	LUA->PushBool(!!pEntity);

	return 1;
}

LUA_FUNCTION(Entity_GetEntityIndex) {
	LUA_CHECK_ENTITY();

	IClientNetworkable* pClientNetworkable = pEntity->GetClientNetworkable();

	if (!pClientNetworkable)
		return 0;

	LUA->PushNumber(pClientNetworkable->EntityIndex());

	return 1;
}

LUA_FUNCTION(Entity_GetClass) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* pEntity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	LUA->PushString(pEntity->GetClassname());

	return 1;
}

LUA_FUNCTION(Entity_GetNetVarBool) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* entity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	if (!entity)
		return 0;

	const char* netvarName = LUA->CheckString(2);

	LUA->PushBool(entity->GetNetVar<bool>(netvarName));

	return 1;
}

LUA_FUNCTION(Entity_GetNetVarInt) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* entity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	if (!entity)
		return 0;

	const char* netvarName = LUA->CheckString(2);

	LUA->PushNumber(entity->GetNetVar<int>(netvarName));

	return 1;
}

LUA_FUNCTION(Entity_GetNetVarFloat) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* entity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	if (!entity)
		return 0;

	const char* netvarName = LUA->CheckString(2);

	LUA->PushNumber(entity->GetNetVar<float>(netvarName));

	return 1;
}

LUA_FUNCTION(Entity_GetNetVarString) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* entity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	if (!entity)
		return 0;

	const char* netvarName = LUA->CheckString(2);

	LUA->PushString(entity->GetNetVar<const char*>(netvarName));

	return 1;
}

LUA_FUNCTION(Entity_GetNetVarVector) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* entity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	if (!entity)
		return 0;

	const char* netvarName = LUA->CheckString(2);

	LUA->PushVector(entity->GetNetVar<Vector>(netvarName));

	return 1;
}

LUA_FUNCTION(Entity_SetNetVarBool) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* entity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	if (!entity)
		return 0;

	const char* netvarName = LUA->CheckString(2);

	LUA->CheckType(3, Lua::Bool);
	bool bVar = LUA->GetBool(3);

	entity->SetNetVar(netvarName, bVar);

	return 1;
}

LUA_FUNCTION(Entity_SetNetVarInt) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* entity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	if (!entity)
		return 0;

	const char* netvarName = LUA->CheckString(2);

	int iVar = LUA->CheckNumber(3);

	entity->SetNetVar(netvarName, iVar);

	return 1;
}

LUA_FUNCTION(Entity_SetNetVarFloat) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* entity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	if (!entity)
		return 0;

	const char* netvarName = LUA->CheckString(2);

	float flVar = LUA->CheckNumber(3);

	entity->SetNetVar(netvarName, flVar);

	return 1;
}

LUA_FUNCTION(Entity_SetNetVarString) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* entity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	if (!entity)
		return 0;

	const char* netvarName = LUA->CheckString(2);

	const char* strVar = LUA->CheckString(3);

	entity->SetNetVar(netvarName, strVar);

	return 1;
}

LUA_FUNCTION(Entity_SetNetVarVector) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* entity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	if (!entity)
		return 0;

	const char* netvarName = LUA->CheckString(2);

	LUA->CheckType(3, Lua::Vector);
	Vector vecVar = LUA->GetVector(3);

	entity->SetNetVar(netvarName, vecVar);

	return 1;
}

LUA_FUNCTION(Entity_GetActiveWeapon) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* pEntity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	if (!pEntity)
		return 0;

	CBaseEntity* pWeapon = pEntity->GetActiveWeapon();

	if (!pWeapon)
		return 0;

	UserData* userdata = (UserData*)LUA->NewUserdata(sizeof(UserData));
	userdata->data = pWeapon;
	userdata->type = Lua::Entity;

	LUA->CreateMetaTableType("Entity", Lua::Entity);
	LUA->SetMetaTable(-2);

	return 1;
}

LUA_FUNCTION(Entity_GetNetworkedVar) {
	LUA->CheckType(1, Lua::Entity);

	CBaseEntity* pEntity = LUA->GetUserType<CBaseEntity>(1, Lua::Entity);

	if (!pEntity)
		return 0;

	ILuaInterface* pClientState = interfaces::LuaClient;

	if (!pClientState)
		return 0;

	const char* key = LUA->CheckString(2);

	bool bOk = LuaNetworkedVars::PushNetworkedVar(pEntity, key);

	LUA->PushBool(bOk);

	return 1;
}

LUA_FUNCTION(Entity_GetPos) {
	LUA_CHECK_ENTITY();

	Vector vOrigin = pEntity->GetAbsOrigin();

	LUA->PushVector(vOrigin);

	return 1;
}

#define ENTITY_CHECK_STUDIOHDR()											\
	IClientRenderable* pClientRenderable = pEntity->GetClientRenderable();	\
	if (!pClientRenderable) return 0;										\
	model_t* pModel = (model_t*)pClientRenderable->GetModel();				\
	if (!pModel) return 0;													\
	studiohdr_t* studioHdr = interfaces::ModelInfo->GetStudioModel(pModel);	\
	if (!studioHdr) return 0;												\


LUA_FUNCTION(Entity_GetModel) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	LUA->PushString(studioHdr->name);

	return 1;
}

LUA_FUNCTION(Entity_GetBoneCount) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	LUA->PushNumber(studioHdr->numbones);

	return 1;
}

LUA_FUNCTION(Entity_BoneHasFlag) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	int boneId = LUA->CheckNumber(2);
	int iFlags = LUA->CheckNumber(3);

	if (boneId >= 0 && boneId < studioHdr->numbones) {
		mstudiobone_t* studioBone = studioHdr->GetBone(boneId);

		LUA->PushBool(studioBone->flags & iFlags);

		return 1;
	}

	return 0;
}

LUA_FUNCTION(Entity_GetBoneName) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	int boneId = LUA->CheckNumber(2);

	if (boneId >= 0 && boneId < studioHdr->numbones) {
		mstudiobone_t* studioBone = studioHdr->GetBone(boneId);

		if (studioBone) {
			LUA->PushString(studioBone->GetName());

			return 1;
		}
	}

	LUA->PushString("__INVALIDBONE__");

	return 1;
}

LUA_FUNCTION(Entity_GetBoneContents) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	int boneId = LUA->CheckNumber(2);

	if (boneId >= 0 && boneId < studioHdr->numbones) {
		mstudiobone_t* studioBone = studioHdr->GetBone(boneId);

		if (studioBone) {
			LUA->PushNumber(studioBone->contents);

			return 1;
		}
	}

	return 0;
}

LUA_FUNCTION(Entity_GetBoneParent) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	int boneId = LUA->CheckNumber(2);

	if (boneId >= 0 && boneId < studioHdr->numbones) {
		mstudiobone_t* studioBone = studioHdr->GetBone(boneId);

		if (studioBone) {
			LUA->PushNumber(studioBone->parent);

			return 1;
		}
	}

	return 0;
}

LUA_FUNCTION(Entity_GetBoneMatrix) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	int boneId = LUA->CheckNumber(2);

	if (boneId >= 0 && boneId < studioHdr->numbones) {
		pEntity->InvalidateBoneCache();

		matrix3x4_t boneToWorld[256];

		if (!pEntity->GetClientRenderable()->SetupBones(boneToWorld, 256, 0x0007FF00, interfaces::GlobalVars->curtime))
			return 0;

		LUA->PushUserType_Value<matrix3x4_t>(boneToWorld[boneId], Lua::Matrix);

		return 1;
	}

	return 0;
}

LUA_FUNCTION(Entity_LookupBone) {
	LUA_CHECK_ENTITY();

	const char* boneName = LUA->CheckString(2);

	LUA->PushNumber(((CBaseAnimating*)pEntity)->LookupBone(boneName));

	return 1;
}

LUA_FUNCTION(Entity_GetBonePosition) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	int boneId = LUA->CheckNumber(2);

	Vector origin;
	Angle angles;

	((CBaseAnimating*)pEntity)->GetBonePosition(boneId, origin, angles);

	LUA->PushVector(origin);
	LUA->PushAngle(angles);

	return 2;
}

LUA_FUNCTION(Entity_GetHitboxSet) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	int hitboxSet = pEntity->GetHitboxSet();

	if (hitboxSet != 0 and !hitboxSet)
		return 0;

	mstudiohitboxset_t* studioHitboxSet = studioHdr->GetHitboxSet(hitboxSet);

	if (!studioHitboxSet)
		return 0;

	LUA->PushNumber(hitboxSet);

	const char* hitboxSetName = studioHitboxSet->GetName();

	LUA->PushString(hitboxSetName);

	return 2;
}

LUA_FUNCTION(Entity_GetHitboxSetCount) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	LUA->PushNumber(studioHdr->numhitboxsets);

	return 1;
}

LUA_FUNCTION(Entity_GetHitBoxCount) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	int hitboxSet = LUA->CheckNumber(2);

	mstudiohitboxset_t* studioHitboxSet = studioHdr->GetHitboxSet(hitboxSet);

	if (!studioHitboxSet) 
		return 0;

	LUA->PushNumber(studioHitboxSet->numhitboxes);

	return 1;
}

LUA_FUNCTION(Entity_GetHitBoxBone) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	int hitboxId = LUA->CheckNumber(2);
	int hitboxSet = LUA->CheckNumber(3);

	mstudiohitboxset_t* studioHitboxSet = studioHdr->GetHitboxSet(hitboxSet);

	if (!studioHitboxSet)
		return 0;

	mstudiobbox_t* studioHitbox = studioHitboxSet->GetHitbox(hitboxId);

	if (!studioHitbox)
		return 0;

	LUA->PushNumber(studioHitbox->bone);

	return 1;
}

LUA_FUNCTION(Entity_GetHitBoxBounds) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	int hitboxId = LUA->CheckNumber(2);
	int hitboxSet = LUA->CheckNumber(3);

	mstudiohitboxset_t* studioHitboxSet = studioHdr->GetHitboxSet(hitboxSet);

	if (!studioHitboxSet)
		return 0;

	mstudiobbox_t* studioHitbox = studioHitboxSet->GetHitbox(hitboxId);

	if (!studioHitbox)
		return 0;

	LUA->PushVector(studioHitbox->bbmin);
	LUA->PushVector(studioHitbox->bbmax);

	return 2;
}

LUA_FUNCTION(Entity_GetHitBoxHitGroup) {
	LUA_CHECK_ENTITY();

	ENTITY_CHECK_STUDIOHDR();

	int hitboxId = LUA->CheckNumber(2);
	int hitboxSet = LUA->CheckNumber(3);

	mstudiohitboxset_t* studioHitboxSet = studioHdr->GetHitboxSet(hitboxSet);

	if (!studioHitboxSet)
		return 0;

	mstudiobbox_t* studioHitbox = studioHitboxSet->GetHitbox(hitboxId);

	if (!studioHitbox)
		return 0;

	LUA->PushNumber(studioHitbox->group);

	return 1;
}

LUA_FUNCTION(Entity_GetBoundingBox) {
	LUA_CHECK_ENTITY();

	IClientUnknown* pUnknown = pEntity->GetClientUnknown();
	CCollisionProperty* pCollisionProperty = pUnknown->GetCollideable();

	Vector vOrigin = pEntity->GetAbsOrigin();

	Vector vMins = pCollisionProperty->OBBMins();
	vMins += vOrigin;

	Vector vMaxs = pCollisionProperty->OBBMaxs();
	vMaxs += vOrigin;

	LUA->PushVector(vMins);
	LUA->PushVector(vMaxs);

	return 2;
}

LUA_FUNCTION(Entity_LookupAttachment) {
	LUA_CHECK_ENTITY();

	const char* attachmentName = LUA->CheckString(2);

	IClientUnknown* pUnknown = pEntity->GetClientUnknown();

	if (!pUnknown)
		return 0;

	IClientRenderable* pClientRenderable = pUnknown->GetClientRenderable();

	if (!pClientRenderable)
		return 0;

	const int attachmentIndex = pClientRenderable->LookupAttachment(attachmentName);

	if (attachmentIndex < 0) {
		LUA->PushBool(false);

		return 1;
	}

	LUA->PushNumber(attachmentIndex);

	return 1;
}

LUA_FUNCTION(Entity_GetAttachment) {
	LUA_CHECK_ENTITY();

	const int attachmentIndex = LUA->CheckNumber(2);

	IClientUnknown* pUnknown = pEntity->GetClientUnknown();

	if (!pUnknown)
		return 0;

	IClientRenderable* pClientRenderable = pUnknown->GetClientRenderable();

	if (!pClientRenderable)
		return 0;

	Vector vOrigin;
	Angle qAngle;

	const bool bIsValid = pClientRenderable->GetAttachment(attachmentIndex, vOrigin, qAngle);

	if (!bIsValid) {
		LUA->PushBool(false);

		return 1;
	}

	LUA->PushVector(vOrigin);
	LUA->PushAngle(qAngle);

	return 2;
}

LUA_FUNCTION(Entity_IsAlive) {
	LUA_CHECK_ENTITY();

	const bool bIsAlive = pEntity->IsAlive();

	LUA->PushBool(bIsAlive);

	return 1;
}

LUA_FUNCTION(Entity_IsDormant) {
	LUA_CHECK_ENTITY();

	const bool bIsDormant = pEntity->IsDormant();

	LUA->PushBool(bIsDormant);

	return 1;
}

LUA_FUNCTION(Entity_GetTeam) {
	LUA_CHECK_ENTITY();

	const int iTeam = pEntity->GetTeamNumber();

	LUA->PushNumber(iTeam);

	return 1;
}

LUA_FUNCTION(Entity_GetObserverMode) {
	LUA_CHECK_ENTITY();

	const int iObserverMode = pEntity->GetObserverMode();

	LUA->PushNumber(iObserverMode);

	return 1;
}

LUA_FUNCTION(Entity_GetObserverTarget) {
	LUA_CHECK_ENTITY();

	CBaseEntity* pObserverTarget = pEntity->GetObserverTarget();

	if (!pObserverTarget)
		return 0;

	UserData* userdata = (UserData*)LUA->NewUserdata(sizeof(UserData));
	userdata->data = pObserverTarget;
	userdata->type = Lua::Entity;

	LUA->CreateMetaTableType("Entity", Lua::Entity);
	LUA->SetMetaTable(-2);

	return 1;
}

LUA_FUNCTION(Entity_GetHealth) {
	LUA_CHECK_ENTITY();

	LUA->PushNumber(pEntity->GetHealth());

	return 1;
}

LUA_FUNCTION(Entity_GetMaxHealth) {
	LUA_CHECK_ENTITY();

	LUA->PushNumber(pEntity->GetMaxHealth());

	return 1;
}

LUA_FUNCTION(Entity_GetArmor) {
	LUA_CHECK_ENTITY();

	IClientNetworkable* pClientNetworkable = pEntity->GetClientNetworkable();

	if (!pClientNetworkable)
		return 0;

	int entityIndex = pClientNetworkable->EntityIndex();

	if (!entityIndex)
		return 0;


	int iArmor = PlayerResource::GetArmor(entityIndex);

	LUA->PushNumber(iArmor);

	return 1;
}

LUA_FUNCTION(Entity_GetMoveType) {
	LUA_CHECK_ENTITY();

	LUA->PushNumber(pEntity->GetMoveType());

	return 1;
}

LUA_FUNCTION(Entity_GetEffects) {
	LUA_CHECK_ENTITY();

	LUA->PushNumber(pEntity->GetEffects());

	return 1;
}

LUA_FUNCTION(Entity_GetFlags) {
	LUA_CHECK_ENTITY();

	LUA->PushNumber(pEntity->GetFlags());

	return 1;
}

LUA_FUNCTION(Entity_GetEyePos) {
	LUA_CHECK_ENTITY();

	Vector vec;

	pEntity->GetEyePos(vec);

	LUA->PushVector(vec);

	return 1;
}

LUA_FUNCTION(Entity_IsVisible) {
	LUA_CHECK_ENTITY();

	LUA->CheckType(2, Lua::Vector);

	Vector vStart = LUA->GetVector(2);

	LUA->CheckType(3, Lua::Vector);

	Vector vEnd = LUA->GetVector(3);

	bool bVisible = interfaces::EngineTrace->IsVisible(pEntity, vStart, vEnd);

	LUA->PushBool(bVisible);

	return 1;
}

/* ILuaShared / ILuaBase / ILuaInterface: functions */
#define CHECK_LUASTATE()																\
	LUA->CheckType(1, iLuaStateType);													\
	ILuaInterface* pLuaInterface = LUA->GetUserType<ILuaInterface>(1, iLuaStateType);	\
	if (!pLuaInterface) return 0;														\

LUA_FUNCTION(LuaState_GetState) {
	const int stateIndex = LUA->CheckNumber(1);

	ILuaInterface* stateInterface = interfaces::LuaShared->GetLuaInterface(stateIndex);

	if (stateInterface) {
		UserData* userdata = (UserData*)LUA->NewUserdata(sizeof(UserData));
		userdata->data = stateInterface;
		userdata->type = iLuaStateType;

		LUA->CreateMetaTableType("LuaState", iLuaStateType);
		LUA->SetMetaTable(-2);

		return 1;
	}

	LUA->PushBool(false);

	return 1;
}

LUA_FUNCTION(LuaState_Top) {
	CHECK_LUASTATE();

	LUA->PushNumber(pLuaInterface->Top());

	return 1;
}

LUA_FUNCTION(LuaState_Push) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	pLuaInterface->Push(iStackPos);

	return 0;
}

LUA_FUNCTION(LuaState_Pop) {
	CHECK_LUASTATE();

	const int iAmount = LUA->CheckNumber(2);

	pLuaInterface->Pop(iAmount);

	return 0;
}

LUA_FUNCTION(LuaState_GetTable) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	pLuaInterface->GetTable(iStackPos);

	return 0;
}

LUA_FUNCTION(LuaState_GetField) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);
	const char* strName = LUA->CheckString(3);

	pLuaInterface->GetField(iStackPos, strName);

	return 0;
}

LUA_FUNCTION(LuaState_SetField) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);
	const char* strName = LUA->CheckString(3);

	pLuaInterface->SetField(iStackPos, strName);

	return 0;
}

LUA_FUNCTION(LuaState_CreateTable) {
	CHECK_LUASTATE();

	pLuaInterface->CreateTable();

	return 0;
}

LUA_FUNCTION(LuaState_SetTable) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	pLuaInterface->SetTable(iStackPos);

	return 0;
}

LUA_FUNCTION(LuaState_SetMetaTable) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	pLuaInterface->SetMetaTable(iStackPos);

	return 0;
}

LUA_FUNCTION(LuaState_GetMetaTable) {
	CHECK_LUASTATE();

	const int iMetaType = LUA->CheckNumber(2); // TODO: Figure this shit out plz, 'iMetaType' seems to be wrong name for an argument

	LUA->PushBool(pLuaInterface->GetMetaTable(iMetaType));

	return 1;
}

LUA_FUNCTION(LuaState_Call) {
	CHECK_LUASTATE();

	const int iArgs = LUA->CheckNumber(2);
	const int iResults = LUA->CheckNumber(3);

	pLuaInterface->Call(iArgs, iResults);

	return 0;
}

LUA_FUNCTION(LuaState_PCall) {
	CHECK_LUASTATE();

	const int iArgs = LUA->CheckNumber(2);
	const int iResults = LUA->CheckNumber(3);
	const int iErrorFunc = LUA->CheckNumber(4);

	LUA->PushNumber(pLuaInterface->PCall(iArgs, iResults, iErrorFunc));

	return 1;
}

LUA_FUNCTION(LuaState_Equal) {
	CHECK_LUASTATE();

	const int iA = LUA->CheckNumber(2);
	const int iB = LUA->CheckNumber(3);

	LUA->PushNumber(pLuaInterface->Equal(iA, iB));

	return 1;
}

LUA_FUNCTION(LuaState_RawEqual) {
	CHECK_LUASTATE();

	const int iA = LUA->CheckNumber(2);
	const int iB = LUA->CheckNumber(3);

	LUA->PushNumber(pLuaInterface->RawEqual(iA, iB));

	return 1;
}

LUA_FUNCTION(LuaState_Insert) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	pLuaInterface->Insert(iStackPos);

	return 0;
}

LUA_FUNCTION(LuaState_Remove) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	pLuaInterface->Remove(iStackPos);

	return 0;
}

LUA_FUNCTION(LuaState_Next) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	LUA->PushNumber(pLuaInterface->Next(iStackPos));

	return 1;
}

LUA_FUNCTION(LuaState_CheckType) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);
	const int iType = LUA->CheckNumber(3);

	pLuaInterface->CheckType(iStackPos, iType);

	return 0;
}

LUA_FUNCTION(LuaState_RawGet) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	pLuaInterface->RawGet(iStackPos);

	return 0;
}

LUA_FUNCTION(LuaState_RawSet) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	pLuaInterface->RawSet(iStackPos);

	return 0;
}

LUA_FUNCTION(LuaState_GetString) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	LUA->PushString(pLuaInterface->GetString(iStackPos));

	return 1;
}

LUA_FUNCTION(LuaState_GetNumber) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	LUA->PushNumber(pLuaInterface->GetNumber(iStackPos));

	return 1;
}

LUA_FUNCTION(LuaState_GetBool) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	LUA->PushBool(pLuaInterface->GetBool(iStackPos));

	return 1;
}

LUA_FUNCTION(LuaState_PushNil) {
	CHECK_LUASTATE();

	pLuaInterface->PushNil();

	return 0;
}

LUA_FUNCTION(LuaState_PushString) {
	CHECK_LUASTATE();

	const char* str = LUA->CheckString(2);

	pLuaInterface->PushString(str);

	return 0;
}

LUA_FUNCTION(LuaState_PushNumber) {
	CHECK_LUASTATE();

	const double num = LUA->CheckNumber(2);

	pLuaInterface->PushNumber(num);

	return 0;
}

LUA_FUNCTION(LuaState_PushBool) {
	CHECK_LUASTATE();

	LUA->CheckType(2, Lua::Bool);

	const bool bVar = LUA->GetBool(2);

	pLuaInterface->PushBool(bVar);

	return 0;
}

LUA_FUNCTION(LuaState_ReferenceCreate) {
	CHECK_LUASTATE();

	LUA->PushNumber(pLuaInterface->ReferenceCreate());

	return 1;
}

LUA_FUNCTION(LuaState_ReferenceFree) {
	CHECK_LUASTATE();

	const int iReference = LUA->CheckNumber(2);
	
	pLuaInterface->ReferenceFree(iReference);

	return 0;
}

LUA_FUNCTION(LuaState_ReferencePush) {
	CHECK_LUASTATE();

	const int iReference = LUA->CheckNumber(2);

	pLuaInterface->ReferencePush(iReference);

	return 0;
}

LUA_FUNCTION(LuaState_PushSpecial) {
	CHECK_LUASTATE();

	const int iType = LUA->CheckNumber(2);

	pLuaInterface->PushSpecial(iType);

	return 0;
}

LUA_FUNCTION(LuaState_IsType) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);
	const int iType = LUA->CheckNumber(3);

	LUA->PushBool(pLuaInterface->IsType(iStackPos, iType));

	return 1;
}

LUA_FUNCTION(LuaState_GetType) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	LUA->PushNumber(pLuaInterface->GetType(iStackPos));

	return 1;
}

LUA_FUNCTION(LuaState_GetTypeName) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	LUA->PushString(pLuaInterface->GetTypeName(iStackPos));

	return 1;
}

LUA_FUNCTION(LuaState_GetActualTypeName) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	LUA->PushString(pLuaInterface->GetActualTypeName(pLuaInterface->GetType(iStackPos)));

	return 1;
}

LUA_FUNCTION(LuaState_CreateMetaTableType) {
	CHECK_LUASTATE();

	const char* strName = LUA->CheckString(2);
	const int iType = LUA->CheckNumber(3);

	pLuaInterface->CreateMetaTableType(strName, iType);

	return 0;
}

LUA_FUNCTION(LuaState_CheckString) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	LUA->PushString(pLuaInterface->CheckString(iStackPos));

	return 1;
}

LUA_FUNCTION(LuaState_CheckNumber) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	LUA->PushNumber(pLuaInterface->CheckNumber(iStackPos));

	return 1;
}

LUA_FUNCTION(LuaState_ObjLen) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	LUA->PushNumber(pLuaInterface->ObjLen(iStackPos));

	return 1;
}

LUA_FUNCTION(LuaState_GetAngle) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	LUA->PushAngle(pLuaInterface->GetAngle(iStackPos));

	return 1;
}

LUA_FUNCTION(LuaState_GetVector) {
	CHECK_LUASTATE();

	const int iStackPos = LUA->CheckNumber(2);

	LUA->PushVector(pLuaInterface->GetVector(iStackPos));

	return 1;
}

LUA_FUNCTION(LuaState_PushAngle) {
	CHECK_LUASTATE();

	LUA->CheckType(2, Lua::Angle);

	const Angle ang = LUA->GetAngle(2);

	pLuaInterface->PushAngle(ang);

	return 0;
}

LUA_FUNCTION(LuaState_PushVector) {
	CHECK_LUASTATE();

	LUA->CheckType(2, Lua::Vector);

	const Vector vec = LUA->GetVector(2);

	pLuaInterface->PushVector(vec);

	return 0;
}

LUA_FUNCTION(LuaState_CreateMetaTable) {
	CHECK_LUASTATE();

	const char* str = LUA->CheckString(2);

	LUA->PushNumber(pLuaInterface->CreateMetaTable(str));

	return 1;
}

LUA_FUNCTION(LuaState_PushMetaTable) {
	CHECK_LUASTATE();

	const int iType = LUA->CheckNumber(2);

	LUA->PushBool(pLuaInterface->PushMetaTable(iType));

	return 1;
}

LUA_FUNCTION(LuaState_IsServer) {
	CHECK_LUASTATE();

	LUA->PushBool(pLuaInterface->IsServer());

	return 1;
}

LUA_FUNCTION(LuaState_IsClient) {
	CHECK_LUASTATE();

	LUA->PushBool(pLuaInterface->IsClient());

	return 1;
}

LUA_FUNCTION(LuaState_IsMenu) {
	CHECK_LUASTATE();

	LUA->PushBool(pLuaInterface->IsMenu());

	return 1;
}

LUA_FUNCTION(LuaState_RunStringEx) {
	CHECK_LUASTATE();

	const char* filePath = LUA->CheckString(2);
	const char* stringToRun = LUA->CheckString(3);

	LUA->PushBool(pLuaInterface->RunStringEx(filePath, "", stringToRun, true, false, true, false));

	return 1;
}

/* CGlobalVars: functions */
LUA_FUNCTION(GlobalVars_GetRealTime) {
	LUA->PushNumber(interfaces::GlobalVars->realtime);

	return 1;
}

LUA_FUNCTION(GlobalVars_GetFrameCount) {
	LUA->PushNumber(interfaces::GlobalVars->framecount);

	return 1;
}

LUA_FUNCTION(GlobalVars_GetAbsFrameTime) {
	LUA->PushNumber(interfaces::GlobalVars->absoluteframetime);

	return 1;
}

LUA_FUNCTION(GlobalVars_GetCurTime) {
	LUA->PushNumber(interfaces::GlobalVars->curtime);

	return 1;
}

LUA_FUNCTION(GlobalVars_GetFrameTime) {
	LUA->PushNumber(interfaces::GlobalVars->frametime);

	return 1;
}

LUA_FUNCTION(GlobalVars_SetRealTime) {
	interfaces::GlobalVars->realtime = LUA->CheckNumber(1);

	return 0;
}

LUA_FUNCTION(GlobalVars_SetFrameCount) {
	interfaces::GlobalVars->framecount = LUA->CheckNumber(1);

	return 0;
}

LUA_FUNCTION(GlobalVars_SetAbsFrameTime) {
	interfaces::GlobalVars->absoluteframetime = LUA->CheckNumber(1);

	return 0;
}

LUA_FUNCTION(GlobalVars_SetCurTime) {
	interfaces::GlobalVars->curtime = LUA->CheckNumber(1);

	return 0;
}

LUA_FUNCTION(GlobalVars_SetFrameTime) {
	interfaces::GlobalVars->frametime = LUA->CheckNumber(1);

	return 0;
}

/* IClientEntityList: functions */
LUA_FUNCTION(ClientEntityList_GetUsedEntities) {
	if (interfaces::ClientEntityList == nullptr)
		return 0;

	bool bIncludeNonNetworkable = true;

	if (LUA->IsType(-1, Lua::Bool))
		bIncludeNonNetworkable = LUA->GetBool(-1);

	LUA->PushNumber(interfaces::ClientEntityList->NumberOfEntities(bIncludeNonNetworkable));

	return 1;
}

LUA_FUNCTION(ClientEntityList_GetHighestEntityIndex) {
	if (interfaces::ClientEntityList == nullptr)
		return 0;

	LUA->PushNumber(interfaces::ClientEntityList->GetHighestEntityIndex());

	return 1;
}

LUA_FUNCTION(ClientEntityList_GetMaxEntities) {
	if (interfaces::ClientEntityList == nullptr)
		return 0;

	LUA->PushNumber(interfaces::ClientEntityList->GetMaxEntities());

	return 1;	
}

LUA_FUNCTION(ClientEntityList_GetLocalPlayer) {
	if (interfaces::ClientEntityList == nullptr)
		return 0;

	const int iLocalPlayer = interfaces::EngineClient->GetLocalPlayer();

	if (iLocalPlayer == 0)
		return 0;

	LUA->PushNumber(iLocalPlayer);

	return 1;
}

/* CEngineClient: functions */

// TODO: Make library for console shit such as Cbuf_AddText, Cbuf_Execute instead of using poor EngineClient

// ServerCmd: sends command string to server 
LUA_FUNCTION(EngineClient_RunServerCommand) {
	const char* commandString = LUA->CheckString(1);

	bool bReliable = true;

	if (LUA->IsType(2, Lua::Bool))
		bReliable = LUA->GetBool(2);

	interfaces::EngineClient->ServerCmd(commandString, bReliable);

	return 0;
}

// ClientCmd_Unrestricted, ExecuteClientCmd: runs specified command string 
LUA_FUNCTION(EngineClient_RunClientCommand) {
	const char* commandString = LUA->CheckString(1);

	if (LUA->IsType(2, Lua::Bool)) {
		const bool bExecute = LUA->GetBool(2);

		if (bExecute) {
			interfaces::EngineClient->ExecuteClientCmd(commandString);

			return 0;
		}
	}
		
	interfaces::EngineClient->ClientCmd_Unrestricted(commandString);

	return 0;
}

// GetPlayerInfo: returns table filled with engine player info (name, userid, steamid...)
LUA_FUNCTION(EngineClient_GetPlayerInfo) {
	if (interfaces::EngineClient == nullptr)
		return 0;

	const int playerIndex = LUA->CheckNumber(1);

	player_info_s playerInfo;
	const bool bRet = interfaces::EngineClient->GetPlayerInfo(playerIndex, &playerInfo);

	if (not bRet)
		return 0;

	LUA->CreateTable();
	{
		LUA->PushString(playerInfo.name);
		LUA->SetField(-2, "name");

		LUA->PushNumber(playerInfo.userID);
		LUA->SetField(-2, "userid");

		LUA->PushString(playerInfo.guid);
		LUA->SetField(-2, "steamid");

		LUA->PushBool(playerInfo.fakeplayer);
		LUA->SetField(-2, "fakeplayer");

		LUA->PushBool(playerInfo.ishltv);
		LUA->SetField(-2, "hltv");
	}

	return 1;
}

// GetLocalPlayer: returns 'cl.m_nPlayerSlot + 1'
LUA_FUNCTION(EngineClient_GetLocalPlayer) {
	const int iLocalPlayer = interfaces::EngineClient->GetLocalPlayer();

	LUA->PushNumber(iLocalPlayer);

	return 1;
}

// GetLastTimeStamp: returns 'cl.m_flLastServerTickTime'
LUA_FUNCTION(EngineClient_GetLastTimeStamp) {
	const float flLastServerTickTime = interfaces::EngineClient->GetLastTimeStamp();

	LUA->PushNumber(flLastServerTickTime);

	return 1;
}

// GetViewAngles: copies 'cl.viewangles'
LUA_FUNCTION(EngineClient_GetViewAngles) {
	Angle viewAngles;

	interfaces::EngineClient->GetViewAngles(viewAngles);

	LUA->PushAngle(viewAngles);

	return 1;
}

// SetViewAngles: sets 'cl.viewangles' to specified value 
LUA_FUNCTION(EngineClient_SetViewAngles) {
	LUA->CheckType(1, Lua::Angle);

	Angle viewAngles = LUA->GetAngle(1);

	interfaces::EngineClient->SetViewAngles(viewAngles);

	return 0;
}

// GetMaxClients: returns 'cl.m_nMaxClients'
LUA_FUNCTION(EngineClient_GetMaxClients) {
	const int nMaxClients = interfaces::EngineClient->GetMaxClients();

	LUA->PushNumber(nMaxClients);

	return 1;
}

// IsDrawingLoadingImage: returns 'scr_drawloading'
LUA_FUNCTION(EngineClient_IsDrawingLoadingImage) {
	const bool bIsDrawingLoadingImage = interfaces::EngineClient->IsDrawingLoadingImage();

	LUA->PushBool(bIsDrawingLoadingImage);

	return 1;
}

// IsBoxVisible: returns true if the box is in a cluster that is visible in the visbits
LUA_FUNCTION(EngineClient_IsBoxVisible) {
	LUA->CheckType(1, Lua::Vector);
	LUA->CheckType(2, Lua::Vector);

	const Vector vMins = LUA->GetVector(1);
	const Vector vMaxs = LUA->GetVector(1);

	const bool bIsBoxVisible = interfaces::EngineClient->IsBoxVisible(vMins, vMaxs);

	LUA->PushBool(bIsBoxVisible);

	return 1;
}

// IsBoxInViewCluster: returns result similar to 'IsBoxVisible' but uses 'Map_VisCurrentCluster' instead of 'Map_VisCurrent' internally 
LUA_FUNCTION(EngineClient_IsBoxInViewCluster) {
	LUA->CheckType(1, Lua::Vector);
	LUA->CheckType(2, Lua::Vector);

	const Vector vMins = LUA->GetVector(1);
	const Vector vMaxs = LUA->GetVector(1);

	const bool bIsBoxInViewCluster = interfaces::EngineClient->IsBoxInViewCluster(vMins, vMaxs);

	LUA->PushBool(bIsBoxInViewCluster);

	return 1;
}

// IsBoxInFrustum (CullBox): returns true if specified bounding box is in view frustum 
LUA_FUNCTION(EngineClient_IsBoxInFrustum) {
	LUA->CheckType(1, Lua::Vector);
	LUA->CheckType(2, Lua::Vector);

	const Vector vMins = LUA->GetVector(1);
	const Vector vMaxs = LUA->GetVector(1);

	const bool bCullBox = interfaces::EngineClient->CullBox(vMins, vMaxs);

	LUA->PushBool(!bCullBox);

	return 1;
}

// GetGameDirectory: returns game directory 
LUA_FUNCTION(EngineClient_GetGameDirectory) {
	const char* gamedir = interfaces::EngineClient->GetGameDirectory();

	LUA->PushString(gamedir);

	return 1;
}

// GetWorldToScreenMatrix: returns worldToScreen matrix 
LUA_FUNCTION(EngineClient_GetWorldToScreenMatrix) {
	VMatrix worldToView, viewToProjection, worldToPixels;
	interfaces::RenderView->GetMatricesForView(*interfaces::ViewRender->GetViewSetup(), &worldToView, &viewToProjection, &g_vmWorlToScreen, &worldToPixels);

	LUA->PushUserType_Value<VMatrix>(g_vmWorlToScreen, Lua::Matrix);

	return 1;
} 

// GetWorldToScreen: works similar to 'ToScreen' but returns x, y instead of ToScreenData table 
LUA_FUNCTION(EngineClient_GetWorldToScreen)	{
	LUA->CheckType(1, Lua::Vector);

	Vector vWorldPos = LUA->GetVector(1);

	const VMatrix& vmWorldToScreen = g_vmWorlToScreen;
	  
	float flWidth = vmWorldToScreen[3][0] * vWorldPos.x + vmWorldToScreen[3][1] * vWorldPos.y + vmWorldToScreen[3][2] * vWorldPos.z + vmWorldToScreen[3][3];

	float x = vmWorldToScreen[0][0] * vWorldPos.x + vmWorldToScreen[0][1] * vWorldPos.y + vmWorldToScreen[0][2] * vWorldPos.z + vmWorldToScreen[0][3];
	float y = vmWorldToScreen[1][0] * vWorldPos.x + vmWorldToScreen[1][1] * vWorldPos.y + vmWorldToScreen[1][2] * vWorldPos.z + vmWorldToScreen[1][3];

	if (flWidth >= 0.001f) {
		float flInvWidth = 1.0f / flWidth;

		x *= flInvWidth;
		y *= flInvWidth;
	}

	int ScreenW, ScreenH;
	interfaces::EngineClient->GetScreenSize(ScreenW, ScreenH);

	x = (ScreenW * 0.5) + (x * 0.5 * ScreenW);
	y = (ScreenH * 0.5) - (y * 0.5 * ScreenH);

	LUA->PushNumber(x);
	LUA->PushNumber(y);

	return 2;
}

// IsPaused: returns true if game is paused
LUA_FUNCTION(EngineClient_IsPaused) {
	const bool bIsPaused = interfaces::EngineClient->IsPaused();

	LUA->PushBool(bIsPaused);

	return 1;
}

// IsTakingScreenshot: returns true if we're taking screenshot this frame 
LUA_FUNCTION(EngineClient_IsTakingScreenshot) {
	const bool bIsTakingScreenshot = interfaces::EngineClient->IsTakingScreenshot();

	LUA->PushBool(bIsTakingScreenshot);

	return 1;
}

// GetScreenAspectRatio: returns aspect ration 
LUA_FUNCTION(EngineClient_GetScreenAspectRatio) {
	const float flAspectRation = interfaces::EngineClient->GetScreenAspectRatio();

	LUA->PushNumber(flAspectRation);

	return 1;
}

/* Lua ConVar library */
LUA_FUNCTION(ConVar_SetFlags) {
	if (!interfaces::ConVar) {
		((ILuaInterface*)LUA)->Msg("Function call aborted, CCvar interface was nullptr.");

		return 0;
	}

	const char* conVarName = LUA->CheckString(1);

	ConVar* pConVar = interfaces::ConVar->FindVar(conVarName);

	if (pConVar) {
		pConVar->nflags = LUA->CheckNumber(2);

		LUA->PushBool(true);

		return 1;
	}

	LUA->PushBool(false);

	return 1;
}

/* NetVars library */
LUA_FUNCTION(NetVars_Dump) {
	NetVars::Initialize();

	return 0;
}

LUA_FUNCTION(NetVars_Clear) {
	NetVars::VarMap.clear();

	return 0;
}

LUA_FUNCTION(NetVars_GetCount) {
	LUA->PushNumber(NetVars::VarMap.size());

	return 1;
}

LUA_FUNCTION(NetVars_Get) {
	const char* netvarKey = LUA->CheckString(1);

	int offset = NetVars::VarMap[netvarKey];

	if (!offset) {
		LUA->PushNumber(0);

		return 1;
	}

	LUA->PushNumber(offset);

	return 1;
}

/* MetaTable default */
LUA_FUNCTION(metatable_index) {
	LUA->GetMetaTable(1);
	LUA->Push(2);

	LUA->RawGet(-2);

	if (!LUA->IsType(-1, Lua::Nil))
		return 1;

	lua_shared::lua_getfenv(LUA->GetLuaState(), 1);
	LUA->Push(2);

	LUA->RawGet(-2);

	return 1;
}

LUA_FUNCTION(metatable_newindex) {
	lua_shared::lua_getfenv(LUA->GetLuaState(), 1);
	LUA->Push(2);
	LUA->Push(3);

	LUA->RawSet(-3);

	return 0;
}

/* CUserCmd: functions */
LUA_FUNCTION(UserCmd_tostring) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		char buff[128];

		sprintf_s(buff, "CUserCmd [%i]", usercmd->command_number);

		LUA->PushString(buff);

		return 1;
	}

	return 0;
}

#define LUA_FUNCTION_USERCMD_GET(name, key)											\
	LUA_FUNCTION(UserCmd_##name) {													\
		LUA->CheckType(1, Lua::UserCmd);											\
		CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);			\
		if (usercmd) {																\
			LUA->PushNumber(usercmd->key);											\
			return 1;																\
		}																			\
		return 0;																	\
	}																				\

#define LUA_FUNCTION_USERCMD_SET(name, key)											\
	LUA_FUNCTION(UserCmd_##name) {													\
		LUA->CheckType(1, Lua::UserCmd);											\
		CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);			\
		if (usercmd) {																\
			usercmd->key = LUA->CheckNumber(2);										\
		}																			\
		return 0;																	\
	}																				\


LUA_FUNCTION(UserCmd_IsForced) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		LUA->PushBool(usercmd->forced);

		return 1;
	}

	return 0;
}

LUA_FUNCTION_USERCMD_GET(GetCommandNumber, command_number)

LUA_FUNCTION_USERCMD_GET(GetTickCount, tick_count)
LUA_FUNCTION_USERCMD_SET(SetTickCount, tick_count)

LUA_FUNCTION_USERCMD_GET(GetButtons, buttons)
LUA_FUNCTION_USERCMD_SET(SetButtons, buttons)

LUA_FUNCTION(UserCmd_KeyDown) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		const int flags = LUA->CheckNumber(2);

		LUA->PushBool(usercmd->HasButtons(flags));

		return 1;
	}

	return 0;
}

LUA_FUNCTION(UserCmd_AddKey) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		const int flags = LUA->CheckNumber(2);

		usercmd->SetButtons(flags);
	}

	return 0;
}

LUA_FUNCTION(UserCmd_RemoveKey) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		const int flags = LUA->CheckNumber(2);

		usercmd->RemoveButtons(flags);
	}

	return 0;
}

LUA_FUNCTION(UserCmd_ClearButtons) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		usercmd->buttons = 0;
	}

	return 0;
}

LUA_FUNCTION_USERCMD_GET(GetImpulse , impulse)
LUA_FUNCTION_USERCMD_SET(SetImpulse, impulse)

LUA_FUNCTION_USERCMD_GET(GetForwardMove, forwardmove)
LUA_FUNCTION_USERCMD_SET(SetForwardMove, forwardmove)

LUA_FUNCTION_USERCMD_GET(GetSideMove, sidemove)
LUA_FUNCTION_USERCMD_SET(SetSideMove, sidemove)

LUA_FUNCTION_USERCMD_GET(GetUpMove, upmove)
LUA_FUNCTION_USERCMD_SET(SetUpMove, upmove)

LUA_FUNCTION(UserCmd_ClearMovement) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		usercmd->forwardmove = 0;
		usercmd->sidemove = 0;
		usercmd->upmove = 0;
	}

	return 0;
}

LUA_FUNCTION_USERCMD_GET(GetMouseX, mousedx)
LUA_FUNCTION_USERCMD_SET(SetMouseX, mousedx)

LUA_FUNCTION_USERCMD_GET(GetMouseY, mousedy)
LUA_FUNCTION_USERCMD_SET(SetMouseY, mousedy)

LUA_FUNCTION_USERCMD_GET(GetMouseWheel, scroll_wheel_speed)
LUA_FUNCTION_USERCMD_SET(SetMouseWheel, scroll_wheel_speed)

LUA_FUNCTION(UserCmd_IsValid) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	LUA->PushBool(usercmd != nullptr);

	return 1;
}

LUA_FUNCTION(UserCmd_IsTyping) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);	

	if (usercmd) {
		LUA->PushBool(usercmd->is_typing);		

		return 1;																
	}		

	return 0;																	
}

LUA_FUNCTION(UserCmd_SetTyping) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		usercmd->is_typing = LUA->GetBool(2);
	}

	return 0;
}


LUA_FUNCTION(UserCmd_GetViewAngles) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		LUA->PushAngle(usercmd->viewangles);

		return 1;
	}

	return 0;
}

LUA_FUNCTION(UserCmd_SetViewAngles) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		LUA->CheckType(2, Lua::Angle);

		usercmd->viewangles = LUA->GetAngle(2);
	}

	return 0;
}

LUA_FUNCTION(UserCmd_GetWorldClicking) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		LUA->PushBool(usercmd->world_clicking);

		return 1;
	}

	return 0;
}

LUA_FUNCTION(UserCmd_SetWorldClicking) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		LUA->CheckType(2, Lua::Bool);

		usercmd->world_clicking = LUA->GetBool(2);
	}

	return 0;
}

LUA_FUNCTION(UserCmd_GetWorldClickDirection) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		LUA->PushVector(usercmd->world_click_direction);

		return 1;
	}

	return 0;
}

LUA_FUNCTION(UserCmd_SetWorldClickDirection) {
	LUA->CheckType(1, Lua::UserCmd);

	CUserCmd* usercmd = LUA->GetUserType<CUserCmd>(1, Lua::UserCmd);

	if (usercmd) {
		LUA->CheckType(2, Lua::Vector);

		usercmd->world_click_direction = LUA->GetVector(2);
	}

	return 0;
}

LUA_FUNCTION(gui_EnableScreenClicker) {
	if (!g_pOverlayPopupPanel)
		return 0;

	LUA->CheckType(1, Lua::Bool);

	bool bValue = LUA->GetBool(1);

	interfaces::Panel->SetKeyBoardInputEnabled(g_pOverlayPopupPanel, bValue);
	interfaces::Panel->SetMouseInputEnabled(g_pOverlayPopupPanel, bValue);

	return 0;
}

int __stdcall DllMain(HINSTANCE hModuleDll, DWORD dwReason, void* reserved) {
	if (dwReason == DLL_PROCESS_DETACH) {
		Framework::Deinitialize();
	}

	if (dwReason == DLL_PROCESS_ATTACH) {
		Framework::Initialize(hModuleDll);

		ILuaInterface* pLuaMenu = interfaces::LuaMenu;

		pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);

		/* Global functions & constructors */
		pLuaMenu->PushCFunction(Read);
		pLuaMenu->SetField(-2, "ReadFile");

		pLuaMenu->PushCFunction(Write);
		pLuaMenu->SetField(-2, "WriteFile");

		pLuaMenu->PushCFunction(Matrix_constructor);
		pLuaMenu->SetField(-2, "Matrix");

		pLuaMenu->PushCFunction(Entity_Constructor);
		pLuaMenu->SetField(-2, "Entity");

		pLuaMenu->PushCFunction(NetChannel_Constructor);
		pLuaMenu->SetField(-2, "GetNetChannel");

		/* IClientEntityList: library */
		pLuaMenu->CreateTable();
		{
			pLuaMenu->PushCFunction(ClientEntityList_GetUsedEntities);
			pLuaMenu->SetField(-2, "GetUsedEntities");

			pLuaMenu->PushCFunction(ClientEntityList_GetHighestEntityIndex);
			pLuaMenu->SetField(-2, "GetHighestEntityIndex");

			pLuaMenu->PushCFunction(ClientEntityList_GetMaxEntities);
			pLuaMenu->SetField(-2, "GetMaxEntities");

			pLuaMenu->PushCFunction(ClientEntityList_GetLocalPlayer);
			pLuaMenu->SetField(-2, "GetLocalPlayer");
		}
		pLuaMenu->SetField(-2, "entitylist");

		/* CEngineClient: library */
		pLuaMenu->CreateTable();
		{
			pLuaMenu->PushCFunction(EngineClient_RunServerCommand);
			pLuaMenu->SetField(-2, "RunServerCommand");

			pLuaMenu->PushCFunction(EngineClient_RunClientCommand);
			pLuaMenu->SetField(-2, "RunClientCommand");

			pLuaMenu->PushCFunction(EngineClient_GetPlayerInfo);
			pLuaMenu->SetField(-2, "GetPlayerInfo");

			pLuaMenu->PushCFunction(EngineClient_GetLastTimeStamp);
			pLuaMenu->SetField(-2, "GetLastTimeStamp");

			pLuaMenu->PushCFunction(EngineClient_GetLocalPlayer);
			pLuaMenu->SetField(-2, "GetLocalPlayer");

			pLuaMenu->PushCFunction(EngineClient_GetViewAngles);
			pLuaMenu->SetField(-2, "GetViewAngles");

			pLuaMenu->PushCFunction(EngineClient_SetViewAngles);
			pLuaMenu->SetField(-2, "SetViewAngles");

			pLuaMenu->PushCFunction(EngineClient_GetMaxClients);
			pLuaMenu->SetField(-2, "GetMaxClients");

			pLuaMenu->PushCFunction(EngineClient_IsDrawingLoadingImage);
			pLuaMenu->SetField(-2, "IsDrawingLoadingImage");

			pLuaMenu->PushCFunction(EngineClient_IsBoxVisible);
			pLuaMenu->SetField(-2, "IsBoxVisible");

			pLuaMenu->PushCFunction(EngineClient_IsBoxInViewCluster);
			pLuaMenu->SetField(-2, "IsBoxInViewCluster");
			
			pLuaMenu->PushCFunction(EngineClient_IsBoxInFrustum);
			pLuaMenu->SetField(-2, "IsBoxInFrustum");
			
			pLuaMenu->PushCFunction(EngineClient_GetGameDirectory);
			pLuaMenu->SetField(-2, "GetGameDirectory");

			pLuaMenu->PushCFunction(EngineClient_GetWorldToScreenMatrix);
			pLuaMenu->SetField(-2, "GetWorldToScreenMatrix");

			pLuaMenu->PushCFunction(EngineClient_GetWorldToScreen);
			pLuaMenu->SetField(-2, "WorldToScreen");

			pLuaMenu->PushCFunction(EngineClient_IsPaused);
			pLuaMenu->SetField(-2, "IsPaused");

			pLuaMenu->PushCFunction(EngineClient_IsTakingScreenshot);
			pLuaMenu->SetField(-2, "IsTakingScreenshot");

			pLuaMenu->PushCFunction(EngineClient_GetScreenAspectRatio);
			pLuaMenu->SetField(-2, "GetScreenAspectRatio");
		}
		pLuaMenu->SetField(-2, "engineclient");

		/* ConVar */
		pLuaMenu->CreateTable();
		{
			pLuaMenu->PushCFunction(ConVar_SetFlags);
			pLuaMenu->SetField(-2, "SetFlags");
		}
		pLuaMenu->SetField(-2, "convar");

		/* NetVars library */
		pLuaMenu->CreateTable();
		{
			pLuaMenu->PushCFunction(NetVars_Dump);
			pLuaMenu->SetField(-2, "Dump");

			pLuaMenu->PushCFunction(NetVars_Clear);
			pLuaMenu->SetField(-2, "Clear");

			pLuaMenu->PushCFunction(NetVars_GetCount);
			pLuaMenu->SetField(-2, "GetCount");

			pLuaMenu->PushCFunction(NetVars_Get);
			pLuaMenu->SetField(-2, "Get");
		}
		pLuaMenu->SetField(-2, "netvars");

		/* LuaState library */
		pLuaMenu->CreateTable();
		{
			pLuaMenu->PushCFunction(LuaState_GetState);
			pLuaMenu->SetField(-2, "Get");
		}
		pLuaMenu->SetField(-2, "luastate");

		/* GlobalVars library */
		pLuaMenu->CreateTable();
		{
			pLuaMenu->PushCFunction(GlobalVars_GetRealTime);
			pLuaMenu->SetField(-2, "GetRealTime");

			pLuaMenu->PushCFunction(GlobalVars_GetFrameCount);
			pLuaMenu->SetField(-2, "GetFrameCount");

			pLuaMenu->PushCFunction(GlobalVars_GetAbsFrameTime);
			pLuaMenu->SetField(-2, "GetAbsFrameTime");

			pLuaMenu->PushCFunction(GlobalVars_GetCurTime);
			pLuaMenu->SetField(-2, "GetCurTime");

			pLuaMenu->PushCFunction(GlobalVars_GetFrameTime);
			pLuaMenu->SetField(-2, "GetFrameTime");

			pLuaMenu->PushCFunction(GlobalVars_SetRealTime);
			pLuaMenu->SetField(-2, "SetRealTime");

			pLuaMenu->PushCFunction(GlobalVars_SetFrameCount);
			pLuaMenu->SetField(-2, "SetFrameCount");

			pLuaMenu->PushCFunction(GlobalVars_SetAbsFrameTime);
			pLuaMenu->SetField(-2, "SetAbsFrameTime");

			pLuaMenu->PushCFunction(GlobalVars_SetCurTime);
			pLuaMenu->SetField(-2, "SetCurTime");

			pLuaMenu->PushCFunction(GlobalVars_SetFrameTime);
			pLuaMenu->SetField(-2, "SetFrameTime");
		}
		pLuaMenu->SetField(-2, "globalvars");

		pLuaMenu->Pop();

		/* LuaState class */
		iLuaStateType = pLuaMenu->CreateMetaTable("LuaState");
		{
			pLuaMenu->PushCFunction(metatable_index);
			pLuaMenu->SetField(-2, "__index");

			pLuaMenu->PushCFunction(LuaState_Top);
			pLuaMenu->SetField(-2, "Top");

			pLuaMenu->PushCFunction(LuaState_Push);
			pLuaMenu->SetField(-2, "Push");

			pLuaMenu->PushCFunction(LuaState_Pop);
			pLuaMenu->SetField(-2, "Pop");

			pLuaMenu->PushCFunction(LuaState_GetTable);
			pLuaMenu->SetField(-2, "GetTable");

			pLuaMenu->PushCFunction(LuaState_GetField);
			pLuaMenu->SetField(-2, "GetField");

			pLuaMenu->PushCFunction(LuaState_SetField);
			pLuaMenu->SetField(-2, "SetField");

			pLuaMenu->PushCFunction(LuaState_CreateTable);
			pLuaMenu->SetField(-2, "CreateTable");

			pLuaMenu->PushCFunction(LuaState_SetTable);
			pLuaMenu->SetField(-2, "SetTable");

			pLuaMenu->PushCFunction(LuaState_SetMetaTable);
			pLuaMenu->SetField(-2, "SetMetaTable");

			pLuaMenu->PushCFunction(LuaState_GetMetaTable);
			pLuaMenu->SetField(-2, "GetMetaTable");

			pLuaMenu->PushCFunction(LuaState_Call);
			pLuaMenu->SetField(-2, "Call");

			pLuaMenu->PushCFunction(LuaState_PCall);
			pLuaMenu->SetField(-2, "PCall");

			pLuaMenu->PushCFunction(LuaState_Equal);
			pLuaMenu->SetField(-2, "Equal");

			pLuaMenu->PushCFunction(LuaState_RawEqual);
			pLuaMenu->SetField(-2, "RawEqual");

			pLuaMenu->PushCFunction(LuaState_Insert);
			pLuaMenu->SetField(-2, "Insert");

			pLuaMenu->PushCFunction(LuaState_Remove);
			pLuaMenu->SetField(-2, "Remove");

			pLuaMenu->PushCFunction(LuaState_Next);
			pLuaMenu->SetField(-2, "Next");

			pLuaMenu->PushCFunction(LuaState_CheckType);
			pLuaMenu->SetField(-2, "CheckType");

			pLuaMenu->PushCFunction(LuaState_RawGet);
			pLuaMenu->SetField(-2, "RawGet");

			pLuaMenu->PushCFunction(LuaState_RawSet);
			pLuaMenu->SetField(-2, "RawSet");

			pLuaMenu->PushCFunction(LuaState_GetString);
			pLuaMenu->SetField(-2, "GetString");

			pLuaMenu->PushCFunction(LuaState_GetNumber);
			pLuaMenu->SetField(-2, "GetNumber");

			pLuaMenu->PushCFunction(LuaState_GetBool);
			pLuaMenu->SetField(-2, "GetBool");

			pLuaMenu->PushCFunction(LuaState_PushNil);
			pLuaMenu->SetField(-2, "PushNil");

			pLuaMenu->PushCFunction(LuaState_PushString);
			pLuaMenu->SetField(-2, "PushString");

			pLuaMenu->PushCFunction(LuaState_PushNumber);
			pLuaMenu->SetField(-2, "PushNumber");

			pLuaMenu->PushCFunction(LuaState_PushBool);
			pLuaMenu->SetField(-2, "PushBool");

			pLuaMenu->PushCFunction(LuaState_ReferenceCreate);
			pLuaMenu->SetField(-2, "ReferenceCreate");

			pLuaMenu->PushCFunction(LuaState_ReferenceFree);
			pLuaMenu->SetField(-2, "ReferenceFree");

			pLuaMenu->PushCFunction(LuaState_ReferencePush);
			pLuaMenu->SetField(-2, "ReferencePush");

			pLuaMenu->PushCFunction(LuaState_PushSpecial);
			pLuaMenu->SetField(-2, "PushSpecial");

			pLuaMenu->PushCFunction(LuaState_IsType);
			pLuaMenu->SetField(-2, "IsType");

			pLuaMenu->PushCFunction(LuaState_GetType);
			pLuaMenu->SetField(-2, "GetType");

			pLuaMenu->PushCFunction(LuaState_GetTypeName);
			pLuaMenu->SetField(-2, "GetTypeName");

			pLuaMenu->PushCFunction(LuaState_GetActualTypeName);
			pLuaMenu->SetField(-2, "GetActualTypeName");

			pLuaMenu->PushCFunction(LuaState_CreateMetaTableType);
			pLuaMenu->SetField(-2, "CreateMetaTableType");

			pLuaMenu->PushCFunction(LuaState_CheckString);
			pLuaMenu->SetField(-2, "CheckString");

			pLuaMenu->PushCFunction(LuaState_CheckNumber);
			pLuaMenu->SetField(-2, "CheckNumber");

			pLuaMenu->PushCFunction(LuaState_ObjLen);
			pLuaMenu->SetField(-2, "ObjLen");

			pLuaMenu->PushCFunction(LuaState_GetAngle);
			pLuaMenu->SetField(-2, "GetAngle");

			pLuaMenu->PushCFunction(LuaState_GetVector);
			pLuaMenu->SetField(-2, "GetVector");

			pLuaMenu->PushCFunction(LuaState_PushAngle);
			pLuaMenu->SetField(-2, "PushAngle");

			pLuaMenu->PushCFunction(LuaState_PushVector);
			pLuaMenu->SetField(-2, "PushVector");

			pLuaMenu->PushCFunction(LuaState_CreateMetaTable);
			pLuaMenu->SetField(-2, "CreateMetaTable");

			pLuaMenu->PushCFunction(LuaState_PushMetaTable);
			pLuaMenu->SetField(-2, "PushMetaTable");

			pLuaMenu->PushCFunction(LuaState_IsServer);
			pLuaMenu->SetField(-2, "IsServer");

			pLuaMenu->PushCFunction(LuaState_IsClient);
			pLuaMenu->SetField(-2, "IsClient");

			pLuaMenu->PushCFunction(LuaState_IsMenu);
			pLuaMenu->SetField(-2, "IsMenu");

			pLuaMenu->PushCFunction(LuaState_RunStringEx);
			pLuaMenu->SetField(-2, "RunStringEx");
		}
		pLuaMenu->Pop();

		/* NetChannel class */
		iNetChannelType = pLuaMenu->CreateMetaTable("NetChannel");
		{
			pLuaMenu->PushCFunction(metatable_index);
			pLuaMenu->SetField(-2, "__index");

			pLuaMenu->PushCFunction(NetChannel_tostring);
			pLuaMenu->SetField(-2, "__tostring");

			pLuaMenu->PushCFunction(NetChannel_GetName);
			pLuaMenu->SetField(-2, "GetName");

			pLuaMenu->PushCFunction(NetChannel_GetAddress);
			pLuaMenu->SetField(-2, "GetAddress");

			pLuaMenu->PushCFunction(NetChannel_GetTimeConnected);
			pLuaMenu->SetField(-2, "GetTimeConnected");

			pLuaMenu->PushCFunction(NetChannel_GetBufferSize);
			pLuaMenu->SetField(-2, "GetBufferSize");

			pLuaMenu->PushCFunction(NetChannel_GetDataRate);
			pLuaMenu->SetField(-2, "GetDataRate");

			pLuaMenu->PushCFunction(NetChannel_IsLoopback);
			pLuaMenu->SetField(-2, "IsLoopback");

			pLuaMenu->PushCFunction(NetChannel_IsTimingOut);
			pLuaMenu->SetField(-2, "IsTimingOut");

			pLuaMenu->PushCFunction(NetChannel_IsPlayback);
			pLuaMenu->SetField(-2, "IsPlayback");

			pLuaMenu->PushCFunction(NetChannel_GetLatency);
			pLuaMenu->SetField(-2, "GetLatency");

			pLuaMenu->PushCFunction(NetChannel_GetAvgLatency);
			pLuaMenu->SetField(-2, "GetAvgLatency");

			pLuaMenu->PushCFunction(NetChannel_GetAvgLoss);
			pLuaMenu->SetField(-2, "GetAvgLoss");

			pLuaMenu->PushCFunction(NetChannel_GetAvgChoke);
			pLuaMenu->SetField(-2, "GetAvgChoke");

			pLuaMenu->PushCFunction(NetChannel_GetAvgData);
			pLuaMenu->SetField(-2, "GetAvgData");

			pLuaMenu->PushCFunction(NetChannel_GetAvgPackets);
			pLuaMenu->SetField(-2, "GetAvgPackets");

			pLuaMenu->PushCFunction(NetChannel_GetTotalData);
			pLuaMenu->SetField(-2, "GetTotalData");

			pLuaMenu->PushCFunction(NetChannel_GetSequenceNr);
			pLuaMenu->SetField(-2, "GetSequenceNr");

			pLuaMenu->PushCFunction(NetChannel_IsValidPacket);
			pLuaMenu->SetField(-2, "IsValidPacket");

			pLuaMenu->PushCFunction(NetChannel_GetPacketTime);
			pLuaMenu->SetField(-2, "GetPacketTime");

			pLuaMenu->PushCFunction(NetChannel_GetPacketBytes);
			pLuaMenu->SetField(-2, "GetPacketBytes");

			pLuaMenu->PushCFunction(NetChannel_GetStreamProgress);
			pLuaMenu->SetField(-2, "GetStreamProgress");

			pLuaMenu->PushCFunction(NetChannel_GetTimeSinceLastReceived);
			pLuaMenu->SetField(-2, "GetTimeSinceLastReceived");

			pLuaMenu->PushCFunction(NetChannel_GetCommandInterpolationAmount);
			pLuaMenu->SetField(-2, "GetCommandInterpolationAmount");

			pLuaMenu->PushCFunction(NetChannel_GetPacketResponseLatency);
			pLuaMenu->SetField(-2, "GetPacketResponseLatency");

			pLuaMenu->PushCFunction(NetChannel_GetRemoteFramerate);
			pLuaMenu->SetField(-2, "GetRemoteFramerate");

			pLuaMenu->PushCFunction(NetChannel_GetTimeoutSeconds);
			pLuaMenu->SetField(-2, "GetTimeoutSeconds");

			pLuaMenu->PushCFunction(NetChannel_GetDropNumber);
			pLuaMenu->SetField(-2, "GetDropNumber");

			pLuaMenu->PushCFunction(NetChannel_GetSocket);
			pLuaMenu->SetField(-2, "GetSocket");

			pLuaMenu->PushCFunction(NetChannel_GetChallengeNr);
			pLuaMenu->SetField(-2, "GetChallengeNr");

			pLuaMenu->PushCFunction(NetChannel_GetSequenceData);
			pLuaMenu->SetField(-2, "GetSequenceData");

			pLuaMenu->PushCFunction(NetChannel_GetOutSequenceNr);
			pLuaMenu->SetField(-2, "GetOutSequenceNr");

			pLuaMenu->PushCFunction(NetChannel_GetInSequenceNr);
			pLuaMenu->SetField(-2, "GetInSequenceNr");

			pLuaMenu->PushCFunction(NetChannel_GetOutSequenceNrAck);
			pLuaMenu->SetField(-2, "GetOutSequenceNrAck");

			pLuaMenu->PushCFunction(NetChannel_GetChokedPackets);
			pLuaMenu->SetField(-2, "GetChokedPackets");

			pLuaMenu->PushCFunction(NetChannel_GetPacketDrop);
			pLuaMenu->SetField(-2, "GetPacketDrop");

			pLuaMenu->PushCFunction(NetChannel_SetSequenceData);
			pLuaMenu->SetField(-2, "SetSequenceData");

			pLuaMenu->PushCFunction(NetChannel_SetOutSequenceNr);
			pLuaMenu->SetField(-2, "SetOutSequenceNr");

			pLuaMenu->PushCFunction(NetChannel_SetInSequenceNr);
			pLuaMenu->SetField(-2, "SetInSequenceNr");

			pLuaMenu->PushCFunction(NetChannel_SetOutSequenceNrAck);
			pLuaMenu->SetField(-2, "SetOutSequenceNrAck");

			pLuaMenu->PushCFunction(NetChannel_SetChokedPackets);
			pLuaMenu->SetField(-2, "SetChokedPackets");

			pLuaMenu->PushCFunction(NetChannel_SetPacketDrop);
			pLuaMenu->SetField(-2, "SetPacketDrop");

			pLuaMenu->PushCFunction(NetChannel_CanPacket);
			pLuaMenu->SetField(-2, "CanPacket");

			pLuaMenu->PushCFunction(NetChannel_IsOverflowed);
			pLuaMenu->SetField(-2, "IsOverflowed");

			pLuaMenu->PushCFunction(NetChannel_IsTimedOut);
			pLuaMenu->SetField(-2, "IsTimedOut");

			pLuaMenu->PushCFunction(NetChannel_HasPendingReliableData);
			pLuaMenu->SetField(-2, "HasPendingReliableData");

			pLuaMenu->PushCFunction(NetChannel_GetNumBitsWritten);
			pLuaMenu->SetField(-2, "GetNumBitsWritten");

			pLuaMenu->PushCFunction(NetChannel_GetMaxRoutablePayloadSize);
			pLuaMenu->SetField(-2, "GetMaxRoutablePayloadSize");

			pLuaMenu->PushCFunction(NetChannel_GetProtocolVersion);
			pLuaMenu->SetField(-2, "GetProtocolVersion");

			pLuaMenu->PushCFunction(NetChannel_SetDataRate);
			pLuaMenu->SetField(-2, "SetDataRate");

			pLuaMenu->PushCFunction(NetChannel_StartStreaming);
			pLuaMenu->SetField(-2, "StartStreaming");

			pLuaMenu->PushCFunction(NetChannel_ResetStreaming);
			pLuaMenu->SetField(-2, "ResetStreaming");

			pLuaMenu->PushCFunction(NetChannel_SetTimeout);
			pLuaMenu->SetField(-2, "SetTimeout");

			pLuaMenu->PushCFunction(NetChannel_SetChallengeNr);
			pLuaMenu->SetField(-2, "SetChallengeNr");

			pLuaMenu->PushCFunction(NetChannel_Reset);
			pLuaMenu->SetField(-2, "Reset");

			pLuaMenu->PushCFunction(NetChannel_Clear);
			pLuaMenu->SetField(-2, "Clear");

			pLuaMenu->PushCFunction(NetChannel_Shutdown);
			pLuaMenu->SetField(-2, "Shutdown");

			pLuaMenu->PushCFunction(NetChannel_SendFile);
			pLuaMenu->SetField(-2, "SendFile");

			pLuaMenu->PushCFunction(NetChannel_DenyFile);
			pLuaMenu->SetField(-2, "DenyFile");

			pLuaMenu->PushCFunction(NetChannel_RequestFile);
			pLuaMenu->SetField(-2, "RequestFile");
		}
		pLuaMenu->Pop();

		/* VMatrix class */
		pLuaMenu->CreateMetaTableType("VMatrix", Lua::Matrix);
		{
			pLuaMenu->PushCFunction(metatable_index);
			pLuaMenu->SetField(-2, "__index");

			pLuaMenu->PushCFunction(Matrix_tostring);
			pLuaMenu->SetField(-2, "__tostring");

			pLuaMenu->PushCFunction(Matrix_GetTranslation);
			pLuaMenu->SetField(-2, "GetTranslation");

			pLuaMenu->PushCFunction(Matrix_GetAngles);
			pLuaMenu->SetField(-2, "GetAngles");
		}
		pLuaMenu->Pop();

		/* Entity class */
		pLuaMenu->CreateMetaTableType("Entity", Lua::Entity);
		{
			pLuaMenu->PushCFunction(metatable_index);
			pLuaMenu->SetField(-2, "__index");

			pLuaMenu->PushCFunction(Entity_tostring);
			pLuaMenu->SetField(-2, "__tostring");

			pLuaMenu->PushCFunction(Entity_IsValid);
			pLuaMenu->SetField(-2, "IsValid");

			pLuaMenu->PushCFunction(Entity_GetEntityIndex);
			pLuaMenu->SetField(-2, "GetEntityIndex");

			pLuaMenu->PushCFunction(Entity_GetClass);
			pLuaMenu->SetField(-2, "GetClass");

			pLuaMenu->PushCFunction(Entity_GetModel);
			pLuaMenu->SetField(-2, "GetModel");

			pLuaMenu->PushCFunction(Entity_GetBoneCount);
			pLuaMenu->SetField(-2, "GetBoneCount");

			pLuaMenu->PushCFunction(Entity_BoneHasFlag);
			pLuaMenu->SetField(-2, "BoneHasFlag");

			pLuaMenu->PushCFunction(Entity_GetBoneName);
			pLuaMenu->SetField(-2, "GetBoneName");

			pLuaMenu->PushCFunction(Entity_GetBoneContents);
			pLuaMenu->SetField(-2, "GetBoneContents");

			pLuaMenu->PushCFunction(Entity_GetBoneParent);
			pLuaMenu->SetField(-2, "GetBoneParent");

			pLuaMenu->PushCFunction(Entity_GetBoneMatrix);
			pLuaMenu->SetField(-2, "GetBoneMatrix");

			pLuaMenu->PushCFunction(Entity_LookupBone);
			pLuaMenu->SetField(-2, "LookupBone");

			pLuaMenu->PushCFunction(Entity_GetBonePosition);
			pLuaMenu->SetField(-2, "GetBonePosition");

			pLuaMenu->PushCFunction(Entity_GetHitboxSet);
			pLuaMenu->SetField(-2, "GetHitboxSet");

			pLuaMenu->PushCFunction(Entity_GetHitboxSetCount);
			pLuaMenu->SetField(-2, "GetHitboxSetCount");

			pLuaMenu->PushCFunction(Entity_GetHitBoxCount);
			pLuaMenu->SetField(-2, "GetHitBoxCount");

			pLuaMenu->PushCFunction(Entity_GetHitBoxBone);
			pLuaMenu->SetField(-2, "GetHitBoxBone");

			pLuaMenu->PushCFunction(Entity_GetHitBoxBounds);
			pLuaMenu->SetField(-2, "GetHitBoxBounds");

			pLuaMenu->PushCFunction(Entity_GetHitBoxHitGroup);
			pLuaMenu->SetField(-2, "GetHitBoxHitGroup");

			pLuaMenu->PushCFunction(Entity_GetNetVarBool);
			pLuaMenu->SetField(-2, "GetNetVarBool");

			pLuaMenu->PushCFunction(Entity_GetNetVarInt);
			pLuaMenu->SetField(-2, "GetNetVarInt");

			pLuaMenu->PushCFunction(Entity_GetNetVarFloat);
			pLuaMenu->SetField(-2, "GetNetVarFloat");

			pLuaMenu->PushCFunction(Entity_GetNetVarString);
			pLuaMenu->SetField(-2, "GetNetVarString");

			pLuaMenu->PushCFunction(Entity_GetNetVarVector);
			pLuaMenu->SetField(-2, "GetNetVarVector");

			pLuaMenu->PushCFunction(Entity_SetNetVarBool);
			pLuaMenu->SetField(-2, "SetNetVarBool");

			pLuaMenu->PushCFunction(Entity_SetNetVarInt);
			pLuaMenu->SetField(-2, "SetNetVarInt");

			pLuaMenu->PushCFunction(Entity_SetNetVarFloat);
			pLuaMenu->SetField(-2, "SetNetVarFloat");

			pLuaMenu->PushCFunction(Entity_SetNetVarString);
			pLuaMenu->SetField(-2, "SetNetVarString");

			pLuaMenu->PushCFunction(Entity_SetNetVarVector);
			pLuaMenu->SetField(-2, "SetNetVarVector");

			pLuaMenu->PushCFunction(Entity_GetActiveWeapon);
			pLuaMenu->SetField(-2, "GetActiveWeapon");

			pLuaMenu->PushCFunction(Entity_GetNetworkedVar);
			pLuaMenu->SetField(-2, "GetNetworkedVar");
			
			pLuaMenu->PushCFunction(Entity_GetPos);
			pLuaMenu->SetField(-2, "GetPos");

			pLuaMenu->PushCFunction(Entity_GetBoundingBox);
			pLuaMenu->SetField(-2, "GetBoundingBox");

			pLuaMenu->PushCFunction(Entity_IsAlive);
			pLuaMenu->SetField(-2, "IsAlive");

			pLuaMenu->PushCFunction(Entity_IsDormant);
			pLuaMenu->SetField(-2, "IsDormant");

			pLuaMenu->PushCFunction(Entity_GetObserverMode);
			pLuaMenu->SetField(-2, "GetObserverMode");

			pLuaMenu->PushCFunction(Entity_GetObserverTarget);
			pLuaMenu->SetField(-2, "GetObserverTarget");

			pLuaMenu->PushCFunction(Entity_GetTeam);
			pLuaMenu->SetField(-2, "GetTeam");

			pLuaMenu->PushCFunction(Entity_GetHealth);
			pLuaMenu->SetField(-2, "GetHealth");

			pLuaMenu->PushCFunction(Entity_GetMaxHealth);
			pLuaMenu->SetField(-2, "GetMaxHealth");

			pLuaMenu->PushCFunction(Entity_GetArmor);
			pLuaMenu->SetField(-2, "GetArmor");

			pLuaMenu->PushCFunction(Entity_GetMoveType);
			pLuaMenu->SetField(-2, "GetMoveType");

			pLuaMenu->PushCFunction(Entity_GetEffects);
			pLuaMenu->SetField(-2, "GetEffects");
			
			pLuaMenu->PushCFunction(Entity_GetFlags);
			pLuaMenu->SetField(-2, "GetFlags");

			pLuaMenu->PushCFunction(Entity_GetEyePos);
			pLuaMenu->SetField(-2, "GetEyePos");

			pLuaMenu->PushCFunction(Entity_LookupAttachment);
			pLuaMenu->SetField(-2, "LookupAttachment");

			pLuaMenu->PushCFunction(Entity_GetAttachment);
			pLuaMenu->SetField(-2, "GetAttachment");

			pLuaMenu->PushCFunction(Entity_IsVisible);
			pLuaMenu->SetField(-2, "IsVisible");
		}
		pLuaMenu->Pop();

		/* CUserCmd class */
		pLuaMenu->CreateMetaTableType("CUserCmd", Lua::UserCmd);
		{
			pLuaMenu->PushCFunction(metatable_index);
			pLuaMenu->SetField(-2, "__index");

			pLuaMenu->PushCFunction(UserCmd_tostring);
			pLuaMenu->SetField(-2, "__tostring");

			pLuaMenu->PushCFunction(UserCmd_IsValid);
			pLuaMenu->SetField(-2, "IsValid");

			pLuaMenu->PushCFunction(UserCmd_IsForced);
			pLuaMenu->SetField(-2, "IsForced");

			pLuaMenu->PushCFunction(UserCmd_GetCommandNumber);
			pLuaMenu->SetField(-2, "GetCommandNumber");

			pLuaMenu->PushCFunction(UserCmd_GetTickCount);
			pLuaMenu->SetField(-2, "GetTickCount");

			pLuaMenu->PushCFunction(UserCmd_SetTickCount);
			pLuaMenu->SetField(-2, "SetTickCount");

			pLuaMenu->PushCFunction(UserCmd_GetButtons);
			pLuaMenu->SetField(-2, "GetButtons");

			pLuaMenu->PushCFunction(UserCmd_SetButtons);
			pLuaMenu->SetField(-2, "SetButtons");

			pLuaMenu->PushCFunction(UserCmd_KeyDown);
			pLuaMenu->SetField(-2, "KeyDown");

			pLuaMenu->PushCFunction(UserCmd_AddKey);
			pLuaMenu->SetField(-2, "AddKey");

			pLuaMenu->PushCFunction(UserCmd_RemoveKey);
			pLuaMenu->SetField(-2, "RemoveKey");

			pLuaMenu->PushCFunction(UserCmd_ClearButtons);
			pLuaMenu->SetField(-2, "ClearButtons");

			pLuaMenu->PushCFunction(UserCmd_GetImpulse);
			pLuaMenu->SetField(-2, "GetImpulse");

			pLuaMenu->PushCFunction(UserCmd_SetImpulse);
			pLuaMenu->SetField(-2, "SetImpulse");

			pLuaMenu->PushCFunction(UserCmd_GetForwardMove);
			pLuaMenu->SetField(-2, "GetForwardMove");

			pLuaMenu->PushCFunction(UserCmd_SetForwardMove);
			pLuaMenu->SetField(-2, "SetForwardMove");

			pLuaMenu->PushCFunction(UserCmd_GetSideMove);
			pLuaMenu->SetField(-2, "GetSideMove");

			pLuaMenu->PushCFunction(UserCmd_SetSideMove);
			pLuaMenu->SetField(-2, "SetSideMove");

			pLuaMenu->PushCFunction(UserCmd_GetUpMove);
			pLuaMenu->SetField(-2, "GetUpMove");

			pLuaMenu->PushCFunction(UserCmd_SetUpMove);
			pLuaMenu->SetField(-2, "SetUpMove");

			pLuaMenu->PushCFunction(UserCmd_ClearMovement);
			pLuaMenu->SetField(-2, "ClearMovement");

			pLuaMenu->PushCFunction(UserCmd_GetMouseX);
			pLuaMenu->SetField(-2, "GetMouseX");

			pLuaMenu->PushCFunction(UserCmd_SetMouseX);
			pLuaMenu->SetField(-2, "SetMouseX");

			pLuaMenu->PushCFunction(UserCmd_GetMouseY);
			pLuaMenu->SetField(-2, "GetMouseY");

			pLuaMenu->PushCFunction(UserCmd_SetMouseY);
			pLuaMenu->SetField(-2, "SetMouseY");

			pLuaMenu->PushCFunction(UserCmd_GetMouseWheel);
			pLuaMenu->SetField(-2, "GetMouseWheel");

			pLuaMenu->PushCFunction(UserCmd_SetMouseWheel);
			pLuaMenu->SetField(-2, "SetMouseWheel");

			pLuaMenu->PushCFunction(UserCmd_IsTyping);
			pLuaMenu->SetField(-2, "IsTyping");

			pLuaMenu->PushCFunction(UserCmd_SetTyping);
			pLuaMenu->SetField(-2, "SetTyping");

			pLuaMenu->PushCFunction(UserCmd_GetViewAngles);
			pLuaMenu->SetField(-2, "GetViewAngles");

			pLuaMenu->PushCFunction(UserCmd_SetViewAngles);
			pLuaMenu->SetField(-2, "SetViewAngles");

			pLuaMenu->PushCFunction(UserCmd_GetWorldClicking);
			pLuaMenu->SetField(-2, "GetWorldClicking");

			pLuaMenu->PushCFunction(UserCmd_SetWorldClicking);
			pLuaMenu->SetField(-2, "SetWorldClicking");

			pLuaMenu->PushCFunction(UserCmd_GetWorldClickDirection);
			pLuaMenu->SetField(-2, "GetWorldClickDirection");

			pLuaMenu->PushCFunction(UserCmd_SetWorldClickDirection);
			pLuaMenu->SetField(-2, "SetWorldClickDirection");
		}
		pLuaMenu->Pop();

		/* gui.EnableScreenClicker copy */
		pLuaMenu->PushSpecial(Lua::SPECIAL_GLOBAL);

		pLuaMenu->GetField(-1, "gui");

		pLuaMenu->PushCFunction(gui_EnableScreenClicker);
		pLuaMenu->SetField(-2, "EnableScreenClicker");

		pLuaMenu->Pop(2);
	}

	return 1;
}