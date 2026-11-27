#pragma once

#include "../interfaces.h"

namespace hooks {
	extern void Initialize();

	extern void Create(const char*, void*, void*, void**);

	extern int PushNetworkedVar(void*, CBaseEntity*, const char*);
}

