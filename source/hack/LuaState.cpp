#include "../../Include/Include.h"

namespace Hack
{
	namespace LuaState
	{
		int SetupHook(ILuaInterface* pLuaInterface, const char* eventName)
		{
			int iStackSize = pLuaInterface->Top();

			pLuaInterface->PushSpecial(Lua::SPECIAL_GLOBAL);

			pLuaInterface->PushString("hook");
			pLuaInterface->RawGet(-2);

			if (pLuaInterface->IsType(-1, Lua::Table)) {
				pLuaInterface->PushString("Call");
				pLuaInterface->RawGet(-2);

				if (pLuaInterface->IsType(-1, Lua::Function)) {
					pLuaInterface->PushString(eventName);
					pLuaInterface->PushNil();

					return iStackSize;
				}

				pLuaInterface->Pop(pLuaInterface->Top() - iStackSize);

				return -1;
			}

			pLuaInterface->Pop(pLuaInterface->Top() - iStackSize);

			return -1;
		}

		bool CallHook(ILuaInterface* pLuaInterface, int iArgs, int iResults, int iStackSize)
		{
			bool bRet = true;

			pLuaInterface->PCall(2 + iArgs, iResults, 0);

			if (pLuaInterface->IsType(-1, Lua::String))
			{
				pLuaInterface->ErrorNoHalt(pLuaInterface->GetString(-1));

				bRet = false;
			}

			if (iResults < 1)
				pLuaInterface->Pop(pLuaInterface->Top() - iStackSize);

			return bRet;
		}

		void PushCFunction(ILuaInterface* pLuaInterface, const char* functionName, CFunction functionCallback, int iStackPos)
		{
			pLuaInterface->PushString(functionName);
			pLuaInterface->PushCFunction(functionCallback);
			pLuaInterface->RawSet(iStackPos);
		}

		void Startup(ILuaInterface* pLuaInterface)
		{
			pLuaInterface->PushString("luaState");
			pLuaInterface->CreateTable();
			{
				PushCFunction(pLuaInterface, "PushSpecial", LuaAPI::PushSpecial);
				PushCFunction(pLuaInterface, "LoadString", LuaAPI::LoadString);
				PushCFunction(pLuaInterface, "RunStringEx", LuaAPI::RunStringEx);
				PushCFunction(pLuaInterface, "SupressVMEvents", LuaAPI::SupressVMEvents);
			}
			pLuaInterface->RawSet(-3);

			pLuaInterface->PushString("conVar");
			pLuaInterface->CreateTable();
			{
				PushCFunction(pLuaInterface, "GetFlags", LuaAPI::ConVarGetFlags);
				PushCFunction(pLuaInterface, "SetFlags", LuaAPI::ConVarSetFlags);
			}
			pLuaInterface->RawSet(-3);

			pLuaInterface->PushString("entitylist");
			pLuaInterface->CreateTable();
			{
				PushCFunction(pLuaInterface, "GetEntity", LuaLib::EntityList::GetEntity);
				PushCFunction(pLuaInterface, "GetCount", LuaLib::EntityList::GetCount);
			}
			pLuaInterface->RawSet(-3);
		}

		void CreateClasses(ILuaInterface* pLuaInterface)
		{
			pLuaInterface->CreateMetaTableType("CUserCmd", Lua::UserCmd);
			{
				PushCFunction(pLuaInterface, "__index", LuaClass::MetaIndex);
				PushCFunction(pLuaInterface, "__tostring", LuaClass::UserCmd::MetaToString);
			}
			pLuaInterface->Pop(1);

			pLuaInterface->CreateMetaTableType("Entity", Lua::Entity);
			{
				PushCFunction(pLuaInterface, "__index", LuaClass::MetaIndex);
				PushCFunction(pLuaInterface, "__tostring", LuaClass::Entity::MetaToString);
			}
			pLuaInterface->Pop(1);
		}
	}

	namespace LuaAPI
	{
		int LoadString(luaState* pLuaState)
		{
			ILuaInterface* pLuaInterface = (ILuaInterface*)pLuaState->luaBase;

			int iLuaInterface = static_cast<int>(pLuaInterface->CheckNumber(1));
			const char* str = pLuaInterface->CheckString(2);

			pLuaInterface = Hack::Interfaces::LuaShared->GetLuaInterface(iLuaInterface);

			if (pLuaInterface)
			{
				pLuaState = pLuaInterface->GetLuaState();

				LuaLoadString(pLuaState, str);

				if (pLuaInterface->IsType(-1, Lua::Function))
				{
					pLuaInterface->CreateTable();

					pLuaInterface->CreateTable();
					{
						pLuaInterface->PushString("__index");
						pLuaInterface->PushSpecial(0);
						pLuaInterface->RawSet(-3);
					}

					pLuaInterface->SetMetaTable(-2);

					pLuaInterface->PushString("dasein");

					pLuaInterface->CreateTable();
					{
						LuaState::Startup(pLuaInterface);
					}

					pLuaInterface->RawSet(-3);

					LuaSetFEnv(pLuaState, -2);

					if (pLuaInterface->PCall(0, 0, 0))
					{
						std::cout << "[Lua] ERROR! LoadString pcall: " << pLuaInterface->GetString(-1) << std::endl;

						pLuaInterface->Pop();
					}
				}
				else
				{
					std::cout << "[Lua] ERROR! LoadString: " << pLuaInterface->GetString(-1) << std::endl;

					pLuaInterface->Pop();
				}
			}

			return 0;
		}

		int PushSpecial(luaState* pLuaState)
		{
			ILuaInterface* pLuaInterface = (ILuaInterface*)pLuaState->luaBase;

			int iSpecial = static_cast<int>(pLuaInterface->CheckNumber(1));

			pLuaInterface->PushSpecial(iSpecial);

			return 1;
		}

		int RunStringEx(luaState* pLuaState)
		{
			ILuaInterface* pLuaInterface = (ILuaInterface*)pLuaState->luaBase;

			int iLuaInterface = static_cast<int>(pLuaInterface->CheckNumber(1));

			ILuaInterface* pTargetInterface = Hack::Interfaces::LuaShared->GetLuaInterface(iLuaInterface);

			if (!pTargetInterface)
				return 0;

			const char* stringToRun = pLuaInterface->CheckString(2);

			const char* fileName = "[C]";

			if (pLuaInterface->IsType(3, Lua::String))
				fileName = pLuaInterface->GetString(3);

			bool bPrintErrors = false;

			if (pLuaInterface->IsType(4, Lua::Bool))
				bPrintErrors = pLuaInterface->GetBool(4);

			bool bSucc = pTargetInterface->RunStringEx(fileName, "", stringToRun, true, bPrintErrors, true, true);

			pLuaInterface->PushBool(bSucc);

			return 1;
		}

		int SupressVMEvents(luaState* pLuaState)
		{
			ILuaInterface* pLuaInterface = (ILuaInterface*)pLuaState->luaBase;

			bool bSupress = pLuaInterface->CheckBool(1);

			LuaState::bSupressVMEvents = bSupress;

			return 0;
		}

		int ConVarGetFlags(luaState* pLuaState)
		{
			ILuaInterface* pLuaInterface = (ILuaInterface*)pLuaState->luaBase;

			const char* conVarName = pLuaInterface->CheckString(1);

			ConVar* conVar = Hack::Interfaces::ConVar->FindVar(conVarName);

			if (conVar)
			{
				pLuaInterface->PushNumber(conVar->nflags);

				return 1;
			}

			pLuaInterface->PushNumber(0);

			return 1;
		}

		int ConVarSetFlags(luaState* pLuaState)
		{
			ILuaInterface* pLuaInterface = (ILuaInterface*)pLuaState->luaBase;

			const char* conVarName = pLuaInterface->CheckString(1);
			uint32_t flags = static_cast<uint32_t>(pLuaInterface->CheckNumber(2));

			ConVar* conVar = Hack::Interfaces::ConVar->FindVar(conVarName);

			if (conVar)
			{
				uint32_t prevFlags = conVar->nflags;

				conVar->nflags = flags;

				pLuaInterface->PushNumber(prevFlags);

				return 1;
			}

			pLuaInterface->PushBool(false);

			return 1;
		}
	}

	namespace LuaLib {
		namespace EntityList {
			int GetEntity(luaState* pLuaState)
			{
				ILuaInterface* pLuaInterface = (ILuaInterface*)pLuaState->luaBase;

				int index = static_cast<int>(pLuaInterface->CheckNumber(1));

				CClientEntityList* clientEntityList = Hack::Interfaces::ClientEntityList;

				if (clientEntityList)
				{
					IClientEntity* entity = clientEntityList->GetClientEntity(index);

					if (entity)
					{
						pLuaInterface->PushUserType(entity, Lua::Entity);

						return 1;
					}
				}

				pLuaInterface->PushNil();

				return 1;
			}

			int GetCount(luaState* pLuaState)
			{
				ILuaInterface* pLuaInterface = (ILuaInterface*)pLuaState->luaBase;

				bool bIncludeNonNetworkable = false;

				if (pLuaInterface->IsType(1, Lua::Bool))
					bIncludeNonNetworkable = pLuaInterface->GetBool(1);

				CClientEntityList* clientEntityList = Hack::Interfaces::ClientEntityList;

				if (clientEntityList) 
				{
					int numberOfEntities = clientEntityList->NumberOfEntities(bIncludeNonNetworkable);

					pLuaInterface->PushNumber(numberOfEntities);

					return 1;
				}

				pLuaInterface->PushNumber(0);

				return 1;
			}

			int GetHighestEntityIndex(luaState* pLuaState)
			{
				ILuaInterface* pLuaInterface = (ILuaInterface*)pLuaState->luaBase;

				CClientEntityList* clientEntityList = Hack::Interfaces::ClientEntityList;

				if (clientEntityList)
				{
					int highestEntityIndex = clientEntityList->GetHighestEntityIndex();

					pLuaInterface->PushNumber(highestEntityIndex);

					return 1;
				}

				pLuaInterface->PushNumber(0);

				return 1;
			}
		}
	}

	namespace LuaClass {
		int MetaIndex(luaState* pLuaState)
		{
			ILuaInterface* pLuaInterface = (ILuaInterface*)pLuaState->luaBase;

			pLuaInterface->GetMetaTable(1);
			pLuaInterface->Push(2);

			pLuaInterface->RawGet(-2);

			if (!pLuaInterface->IsType(-1, Lua::Nil))
				return 1;

			LuaGetFEnv(pLuaState, 1);

			pLuaInterface->Push(2);

			pLuaInterface->RawGet(-2);

			return 1;
		}

		int MetaNewIndex(luaState* pLuaState)
		{
			ILuaInterface* pLuaInterface = (ILuaInterface*)pLuaState->luaBase;

			LuaGetFEnv(pLuaState, 1);

			pLuaInterface->Push(2);
			pLuaInterface->Push(3);

			pLuaInterface->RawSet(-3);

			return 0;
		}

		namespace UserCmd {
			int MetaToString(luaState* pLuaState)
			{
				ILuaInterface* pLuaInterface = (ILuaInterface*)pLuaState->luaBase;

				pLuaInterface->CheckType(1, Lua::UserCmd);

				CUserCmd* userCmd = pLuaInterface->GetUserType<CUserCmd>(1, Lua::UserCmd);

				if (userCmd) {
					char buff[32];

					sprintf_s(buff, "CUserCmd [%i]", userCmd->command_number);

					pLuaInterface->PushString(buff);

					return 1;
				}

				return 0;
			}
		}

		namespace Entity {
			int MetaToString(luaState* pLuaState)
			{
				ILuaInterface* pLuaInterface = (ILuaInterface*)pLuaState->luaBase;

				pLuaInterface->CheckType(1, Lua::Entity);

				IClientEntity* entity = pLuaInterface->GetUserType<IClientEntity>(1, Lua::Entity);

				if (entity) {
					char buff[16];

					sprintf_s(buff, "Entity [%i]", entity->EntityIndex());

					pLuaInterface->PushString(buff);

					return 1;
				}

				return 0;
			}
		}
	}
}