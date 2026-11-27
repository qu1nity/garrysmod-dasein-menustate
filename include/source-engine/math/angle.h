#pragma once

class Angle 
{
public:
	float p, y, r;

	inline Angle(void)
	{
		p = y = r = 0;
	}

	inline Angle(float XYZ)
	{
		p = y = r = XYZ;
	}

	inline Angle(float X, float Y, float Z)
	{
		p = X;
		y = Y;
		r = Z;
	}

	inline Angle(const Angle& other)
	{
		p = other.p;
		y = other.y;
		r = other.r;
	}

	inline void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f)
	{
		p = ix;
		y = iy;
		r = iz;
	}

	inline Angle& operator=(const Angle& other)
	{
		p = other.p;
		y = other.y;
		r = other.r;

		return *this;
	}

	inline float& operator[](int i)
	{
		return ((float*)this)[i];
	}

	inline float operator[](int i) const
	{
		return ((float*)this)[i];
	}

	inline bool operator==(const Angle& src) const
	{
		return (src.p == p) && (src.y == y) && (src.r == r);
	}

	inline bool operator!=(const Angle& src) const
	{
		return (src.p != p) || (src.y != y) || (src.r != r);
	}

	__forceinline Angle& operator+=(const Angle& v)
	{
		p += v.p; y += v.y; r += v.r;

		return *this;
	}

	__forceinline Angle& operator-=(const Angle& v)
	{
		p -= v.p; y -= v.y; r -= v.r;

		return *this;
	}

	__forceinline Angle& operator*=(float fl)
	{
		p *= fl;
		y *= fl;
		r *= fl;

		return *this;
	}

	__forceinline Angle& operator*=(const Angle& v)
	{
		p *= v.p;
		y *= v.y;
		r *= v.r;

		return *this;
	}

	__forceinline Angle& operator+=(float fl)
	{
		p += fl;
		y += fl;
		r += fl;

		return *this;
	}

	__forceinline Angle& operator-=(float fl)
	{
		p -= fl;
		y -= fl;
		r -= fl;

		return *this;
	}

	__forceinline Angle& operator/=(float fl)
	{
		float oofl = 1.0f / fl;

		p *= oofl;
		y *= oofl;
		r *= oofl;

		return *this;
	}

	__forceinline Angle& operator/=(const Angle& v)
	{
		p /= v.p;
		y /= v.y;
		r /= v.r;

		return *this;
	}
};