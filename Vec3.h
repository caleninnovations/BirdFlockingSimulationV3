#pragma once
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
struct Vec3 {
	float x;
	float y;
	float z;
	Vec3() : x(0), y(0), z(0) {}
	Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

	Vec3 operator-(const Vec3& other) const {
		return Vec3(x - other.x, y - other.y, z - other.z);
	}
	Vec3 operator+(const Vec3& other) const {
		return Vec3(x + other.x, y + other.y, z + other.z);
	}
	Vec3 operator*(float scalar) const {
		return Vec3(x * scalar, y * scalar, z * scalar);
	}
	Vec3& operator+=(const Vec3& other) {
		x += other.x;
		y += other.y;
		z += other.z;
		return *this;
	}
	float length() const {
		return sqrt(x * x + y * y + z * z);
	}
	Vec3 normalized() const {
		float len = length();
		return len > 0 ? Vec3(x / len, y / len, z / len) : Vec3(0, 0, 0);
	}
	glm::vec3 convertToGLM() {
		return glm::vec3(x, y, z);
	}
};
