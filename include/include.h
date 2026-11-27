#pragma once

#include <windows.h>

#include <psapi.h>

#include <cstdint>
#include <cstdio>

#include <iostream>

#include <mutex>

#include <intrin.h>
#pragma intrinsic(_ReturnAddress)

#include <assert.h>

#include <d3d9.h>
#pragma comment(lib,"d3d9.lib")

struct color_t
{
	D3DCOLOR color;

	inline uint8_t* a() { return reinterpret_cast<uint8_t*>(&color + 3); }
	inline uint8_t* r() { return reinterpret_cast<uint8_t*>(&color + 2); }
	inline uint8_t* g() { return reinterpret_cast<uint8_t*>(&color + 1); }
	inline uint8_t* b() { return reinterpret_cast<uint8_t*>(&color + 0); }

	inline const float get_a() { return *a() / 255.f; }
	inline const float get_r() { return *r() / 255.f; }
	inline const float get_g() { return *g() / 255.f; }
	inline const float get_b() { return *b() / 255.f; }

	inline void set_a(const float a) { reinterpret_cast<uint8_t*>(&color)[3] = static_cast<uint8_t>(a * 255.f); }
	inline void set_r(const float r) { reinterpret_cast<uint8_t*>(&color)[2] = static_cast<uint8_t>(r * 255.f); }
	inline void set_g(const float g) { reinterpret_cast<uint8_t*>(&color)[1] = static_cast<uint8_t>(g * 255.f); }
	inline void set_b(const float b) { reinterpret_cast<uint8_t*>(&color)[0] = static_cast<uint8_t>(b * 255.f); }

	color_t() : color(0) {}
	color_t(int value) : color(value) {}
	color_t(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 0xFF) : color(D3DCOLOR_RGBA(r, g, b, a)) {}
	color_t(float* value) : color(D3DCOLOR_COLORVALUE(value[0], value[1], value[2], value[3])) {}

	inline color_t& operator=(const int& rhs)
	{
		color = rhs;
		return *this;
	}
	inline color_t& operator=(const D3DCOLOR& rhs)
	{
		color = rhs;
		return *this;
	}
	inline color_t& operator=(const float* rhs)
	{
		color = D3DCOLOR_COLORVALUE(rhs[0], rhs[1], rhs[2], rhs[3]);
		return *this;
	}
	inline operator const D3DCOLOR() const { return color; }
	inline operator const uint8_t* () const { return (uint8_t*)this; }
};

struct Vertex_t
{
	float x, y, z, rhw;
	color_t color;

	Vertex_t() { }

	Vertex_t(float _x, float _y, color_t _color)
	{
		x = _x;
		y = _y;
		z = 0;
		rhw = 1;
		color = _color.color;
	}

	Vertex_t(int _x, int _y, color_t _color)
	{
		x = static_cast<float>(_x);
		y = static_cast<float>(_y);
		z = 0;
		rhw = 1;
		color = _color.color;
	}
};

#include "../third-party/minhook.h"

#include "Hack.h"

#include "Utility.h"

#include "source-engine/const.h"
#include "source-engine/platform.h"

#include "source-engine/world-coord-size.h"

#include "source-engine/bit-vec.h"
//#include "source-engine/bit-buf.h"

#include "source-engine/math.h"

#include "source-engine/math/vector.h"
#include "source-engine/math/angle.h"
#include "source-engine/math/vmatrix.h"

#include "source-engine/crc32.h"

#include "source-engine/mouth-info.h"
#include "source-engine/sound-info.h"

#include "source-engine/handle-entity.h"

#include "source-engine/client-unknown.h"

#include "source-engine/client-thinkable.h"
#include "source-engine/client-networkable.h"
#include "source-engine/client-renderable.h"
#include "source-engine/collideable.h"

#include "source-engine/client-entity.h"
#include "source-engine/client-entity-list.h"

#include "source-engine/base-entity.h"

#include "source-engine/usercmd.h"
#include "source-engine/view-shared.h"

#include "source-engine/con-var.h"
#include "source-engine/hl-client.h"
#include "source-engine/input-system.h"
#include "source-engine/input.h"
#include "source-engine/clientmode-shared.h"

#include "source-engine/vgui-panel.h"
#include "source-engine/vgui-panel-wrapper.h"

#include "garrys-mod/lua/lua-base.h"
#include "garrys-mod/lua/lua-interface.h"
#include "garrys-mod/lua/lua-shared.h"



#include "Hack/Interfaces.h"

#include "Hack/LuaState.h"

#include "Hack/Hooks.h"