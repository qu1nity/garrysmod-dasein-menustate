#pragma once

class Vector 
{
public:
	float x, y, z;

	inline Vector(void)
	{
		x = y = z = 0;
	}

	inline Vector(float XYZ)
	{
		x = y = z = XYZ;
	}

	inline Vector(float X, float Y, float Z)
	{
		x = X;
		y = Y;
		z = Z;
	}

	inline Vector(const Vector& other)
	{
		x = other.x;
		y = other.y;
		z = other.z;
	}

	inline void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f)
	{
		x = ix;
		y = iy;
		z = iz;
	}

	inline Vector& operator=(const Vector& other)
	{
		x = other.x; 
		y = other.y; 
		z = other.z;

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

	inline bool operator==(const Vector& src) const
	{
		return (src.x == x) && (src.y == y) && (src.z == z);
	}

	inline bool operator!=(const Vector& src) const
	{
		return (src.x != x) || (src.y != y) || (src.z != z);
	}

	__forceinline Vector& operator+=(const Vector& v)
	{
		x += v.x; y += v.y; z += v.z;

		return *this;
	}

	__forceinline Vector& operator-=(const Vector& v)
	{
		x -= v.x; y -= v.y; z -= v.z;

		return *this;
	}

	__forceinline Vector& operator*=(float fl)
	{
		x *= fl;
		y *= fl;
		z *= fl;

		return *this;
	}

	__forceinline Vector& operator*=(const Vector& v)
	{
		x *= v.x;
		y *= v.y;
		z *= v.z;

		return *this;
	}

	__forceinline Vector& operator+=(float fl)
	{
		x += fl;
		y += fl;
		z += fl;

		return *this;
	}

	__forceinline Vector& operator-=(float fl)
	{
		x -= fl;
		y -= fl;
		z -= fl;
	
		return *this;
	}

	__forceinline Vector& operator/=(float fl)
	{
		float oofl = 1.0f / fl;

		x *= oofl;
		y *= oofl;
		z *= oofl;

		return *this;
	}

	__forceinline Vector& operator/=(const Vector& v)
	{
		x /= v.x;
		y /= v.y;
		z /= v.z;

		return *this;
	}
};