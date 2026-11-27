#include "../include/sdk.h"

static void PopulateDataTable(RecvTable* recvTable, char* tableName, int offset = 0) {
	for (int i = 0; i < recvTable->m_nProps; i++) {
		RecvProp& recvProp = recvTable->m_pProps[i];

		RecvTable* childRecvTable = recvProp.m_pDataTable;

		if (childRecvTable && childRecvTable->m_nProps > 0) {
			PopulateDataTable(childRecvTable, tableName, recvProp.m_Offset + offset);
		}

		std::string key(tableName + std::string("->") + recvProp.m_pVarName);

		std::cout << "[NetVars] Offset for " << key << ": " << recvProp.m_Offset + offset << std::endl;

		NetVars::VarMap[key] = recvProp.m_Offset + offset;
	}
}

namespace NetVars {
	void Initialize() {
		ClientClass* pClientClass = interfaces::Client->GetAllClasses();
		
		VarMap.clear();

		while (pClientClass) {
			RecvTable* recvTable = pClientClass->m_pRecvTable;

			PopulateDataTable(recvTable, (char*)recvTable->m_pNetTableName);

			pClientClass = pClientClass->m_pNext;
		}

		std::cout << "[NetVars] Dump complete: " << VarMap.size() << " vars stored" << std::endl;
	}
}