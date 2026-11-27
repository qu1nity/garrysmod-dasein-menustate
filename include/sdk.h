#pragma once

#include <windows.h>
#include <psapi.h>

#include <algorithm>
#include <cmath>
#include <type_traits>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <winnt.h>

#include "../thirdparty/minhook.h"

#include "memory.h"

#include "sdk/math.h"

#include "sdk/math/vector.h"
#include "sdk/math/angle.h"
#include "sdk/math/vmatrix.h"

#include "sdk/crc32.h"

#include "sdk/dt_common.h"
#include "sdk/dt_recv.h"
#include "sdk/clientclass.h"

#include "sdk/soundinfo.h"
#include "sdk/viewsetup.h"

#include "netvars.h"

#include "sdk/usercmd.h"
#include "sdk/entity.h"

#include "sdk/netchannelinfo.h"
#include "sdk/netchannel.h"
 
#include "interfaces.h"

#include "interfaces/luashared.h"
#include "interfaces/luabase.h"
#include "interfaces/luainterface.h"
#include "interfaces/cliententitylist.h"
#include "interfaces/hlclient.h"
#include "interfaces/engineclient.h"
#include "interfaces/clientmodeshared.h"
#include "interfaces/input.h"
#include "interfaces/materialsystem.h"
#include "interfaces/renderview.h"
#include "interfaces/viewrender.h"
#include "interfaces/surface.h"
#include "interfaces/vgui.h"
#include "interfaces/modelinfo.h"
#include "interfaces/convar.h"
#include "interfaces/enginetrace.h"

inline CUserCmd* pLastUserCmd;

inline VMatrix g_vmWorlToScreen;

inline VPanel* g_pOverlayPopupPanel;

inline int iLuaStateType = 0;
inline int iNetMessage = 0;
inline int iNetChannelType = 0;

#include "hooks.h"

#include "framework.h"


