#pragma once
//#ifndef Vec3H
//#define Vec3H

#include <math.h>
#include "../CuvaWorks/cuvaworks.h"



// near clip is effectively 0, but cant actually be for /0 reasons

// 3D Vector class 
class Vec3 {
public:
	float xyz[3];

	_hosdev  Vec3(float x, float y, float z) { xyz[0] = x; xyz[1] = y; xyz[2] = z; }
	_hosdev  Vec3(float x, float y) { xyz[0] = x; xyz[1] = y; xyz[2] = 0; }
	_hosdev  Vec3() : Vec3(0, 0, 0) {}
	_hosdev  Vec3(Vec3& v) : Vec3(v.xyz[0], v.xyz[1], v.xyz[2]) {}//{ xyz[0] = v.xyz[0]; xyz[1] = v.xyz[1]; xyz[2] = v.xyz[2]; }
	_hosdev Vec3(float a) : Vec3(a, a, a) {}
	_hosdev Vec3(const Vec3& a) : Vec3(a.xyz[0], a.xyz[1], a.xyz[2]) {};

	_hosdev  inline float x() { return xyz[0]; }
	_hosdev  inline float y() { return xyz[1]; }
	_hosdev  inline float z() { return xyz[2]; }

	_hosdev  inline float norm() { return sqrtf(xyz[0] * xyz[0] + xyz[1] * xyz[1] + xyz[2] * xyz[2]); }
	_hosdev  inline float norm2() { return xyz[0] * xyz[0] + xyz[1] * xyz[1] + xyz[2] * xyz[2]; }
	_hosdev  inline Vec3 normalize() {
		float mag = norm();
		return Vec3(xyz[0] / mag, xyz[1] / mag, xyz[2] / mag);
	}

	_hosdev  inline float sum() { return xyz[0] + xyz[1] + xyz[2]; }

	_hosdev  inline Vec3& makeUnit() {
		Vec3 unit = normalize();
		xyz[0] = unit.xyz[0];
		xyz[1] = unit.xyz[1];
		xyz[2] = unit.xyz[2];
		return *this;
	}




	//vector multiplication (not elementwise)
	_hosdev  inline static float dot(Vec3& a, Vec3& b) {
		return a.xyz[0] * b.xyz[0] + a.xyz[1] * b.xyz[1] + a.xyz[2] * b.xyz[2];
	}

	_hosdev  inline static Vec3 cross(const Vec3& a, const Vec3& b) {
		return Vec3(a.xyz[1] * b.xyz[2] - a.xyz[2] * b.xyz[1], a.xyz[2] * b.xyz[0] - a.xyz[0] * b.xyz[2], a.xyz[0] * b.xyz[1] - a.xyz[1] * b.xyz[0]);
	}

	_hosdev  inline static Vec3 Vectorize(float theta, float phi) {
		float cosp = cos(phi);
		return Vec3(cos(theta) * cosp, sin(theta) * cosp, sin(phi));
	}

	//elementwise operators with other vectors
	_hosdev  inline Vec3 operator+(const Vec3& v) {
		return Vec3(xyz[0] + v.xyz[0], xyz[1] + v.xyz[1], xyz[2] + v.xyz[2]);
	}
	_hosdev  inline Vec3 operator-(const Vec3& v) {
		return Vec3(xyz[0] - v.xyz[0], xyz[1] - v.xyz[1], xyz[2] - v.xyz[2]);
	}

	_hosdev  inline Vec3 operator*(const Vec3& v) {
		return Vec3(xyz[0] * v.xyz[0], xyz[1] * v.xyz[1], xyz[2] * v.xyz[2]);
	}
	_hosdev  inline Vec3 operator/(const Vec3& v) {
		return Vec3(xyz[0] / v.xyz[0], xyz[1] / v.xyz[1], xyz[2] / v.xyz[2]);
	}

	//elementwise operators with other vectors that change the original vector
	_hosdev  inline Vec3& operator+=(const Vec3& v) {
		xyz[0] += v.xyz[0];
		xyz[1] += v.xyz[1];
		xyz[2] += v.xyz[2];
		return *this;
	}
	_hosdev  inline Vec3& operator-=(const Vec3& v) {
		xyz[0] -= v.xyz[0];
		xyz[1] -= v.xyz[1];
		xyz[2] -= v.xyz[2];
		return *this;
	}

	_hosdev  inline Vec3& operator*=(const Vec3& v) {
		xyz[0] *= v.xyz[0];
		xyz[1] *= v.xyz[1];
		xyz[2] *= v.xyz[2];
		return *this;
	}
	_hosdev  inline Vec3& operator/=(const Vec3& v) {
		xyz[0] /= v.xyz[0];
		xyz[1] /= v.xyz[1];
		xyz[2] /= v.xyz[2];
		return *this;
	}



	//elementwise operators with scalars
	_hosdev  inline Vec3 operator+(const float c) {
		return Vec3(xyz[0] + c, xyz[1] + c, xyz[2] + c);
	}
	_hosdev  inline Vec3 operator-(const float c) {
		return Vec3(xyz[0] - c, xyz[1] - c, xyz[2] - c);
	}

	_hosdev  inline Vec3 operator*(const float c) {
		return Vec3(xyz[0] * c, xyz[1] * c, xyz[2] * c);
	}
	_hosdev  inline Vec3 operator/(const float c) {
		return Vec3(xyz[0] / c, xyz[1] / c, xyz[2] / c);
	}


	//elementwise operators that change the original vector
	_hosdev  inline Vec3& operator+=(const float  c) {
		xyz[0] += c;
		xyz[1] += c;
		xyz[2] += c;
		return *this;
	}
	_hosdev  inline Vec3& operator-=(const float  c) {
		xyz[0] -= c;
		xyz[1] -= c;
		xyz[2] -= c;
		return *this;
	}

	_hosdev  inline Vec3& operator*=(const float  c) {
		xyz[0] *= c;
		xyz[1] *= c;
		xyz[2] *= c;
		return *this;
	}
	_hosdev  inline Vec3& operator/=(const float  c) {
		xyz[0] /= c;
		xyz[1] /= c;
		xyz[2] /= c;
		return *this;
	}

	_hosdev inline bool operator==(Vec3 a) {
		return (x() == a.x()) && (y() == a.y()) && (z() == a.z());
	}

	_hosdev inline float& operator[](int i) { return xyz[i]; }
};

//#endif