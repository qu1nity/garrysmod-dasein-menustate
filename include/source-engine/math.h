#pragma once

#define M_PI 3.14159265358979323846
#define M_PI_F ((float)(M_PI))

#define RAD2DEG(x) ((float)(x) * (float)(180.f / M_PI_F))
#define DEG2RAD(x) ((float)(x) * (float)(M_PI_F / 180.f))

struct matrix3x4_t
{
	float m[3][4];
};