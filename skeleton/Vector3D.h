#pragma once

#include <PxPhysicsAPI.h>
#include <cmath>

template<typename T = float>
class Vector3D {
protected:
	T x, y, z;

public:
	inline Vector3D() : x(0), y(0), z(0) {};
	inline Vector3D(T x, T y, T z) : x(x), y(y), z(z) {};
	inline Vector3D(const physx::PxVec3& v) : x(v.x), y(v.y), z(v.z) {};

	inline const T& getX() const { return x; }
	inline const T& getY() const { return y; }
	inline const T& getZ() const { return z; }

	inline void setX(float v) { x = v; }
	inline void setY(float v) { y = v; }
	inline void setZ(float v) { z = v; }

	float magnitude() const { return std::sqrt((x * x) + (y * y) + (z * z)); }
	Vector3D normalize() const { return x == 0 && y == 0 && z == 0 ? Vector3D(0, 0, 0) : *this / std::sqrt((x * x) + (y * y) + (z * z)); }

	float dot(const Vector3D& v) const {return x * v.x + y * v.y + z * v.z;}
	Vector3D cross(const Vector3D& v) const {return { y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x };}

	Vector3D operator+(const Vector3D& otro) const {
		return { x + otro.x, y + otro.y, z + otro.z };
	}
	Vector3D operator-(const Vector3D& otro) const {
		return { x - otro.x, y - otro.y, z - otro.z };
	}
	Vector3D operator-() const {
		return { -x, -y, -z};
	}
	Vector3D operator*(const Vector3D& otro) const {
		return { x * otro.x, y * otro.y,  z * otro.z};
	}
	Vector3D operator*(T otro) const {
		return { x * otro, y * otro, z * otro };
	}
	Vector3D operator/(const Vector3D& otro) const {
		return { otro.x != 0 ? x / otro.x : 0, otro.y != 0 ? y / otro.y : 0, otro.z != 0 ? z / otro.z : 0 };
	}
	Vector3D operator/(T otro) const {
		return { otro != 0 ? x / otro : 0, otro != 0 ? y / otro : 0, otro != 0 ? z / otro : 0 };
	}

	Vector3D& operator+=(const Vector3D& otro) {
		x += otro.x;
		y += otro.y;
		z += otro.z;
		return *this;
	}
	Vector3D& operator-=(const Vector3D& otro) {
		x -= otro.x;
		y -= otro.y;
		z -= otro.z;
		return *this;
	}

	Vector3D& operator*=(const Vector3D& otro) {
		x *= otro.x;
		y *= otro.y;
		z *= otro.z;
		return *this;
	}
	Vector3D& operator*=(T otro) {
		x *= otro;
		y *= otro;
		z *= otro;
		return *this;
	}

	bool operator == (const Vector3D& v2) {
		return this->x == v2.x && this->y == v2.y && this->z == v2.z;
	}

	bool operator != (const Vector3D& v2) {
		return this->x != v2.x || this->y != v2.y || this->z != v2.z;
	}

	template<typename U>
	operator Vector3D<U>() const {
		return { U(x), U(y), U(z) };
	}

	operator physx::PxVec3() const {
		return { x, y, z };
	}
};