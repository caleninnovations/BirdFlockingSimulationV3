#pragma once
#include "Vec3.h"


struct Bird {

	Vec3 position;
	Vec3 velocity;
	Bird() : position(0, 0, 0), velocity(0, 0, 0) {}
	Bird(float x, float y, float z, float vx, float vy, float vz) : position(x, y, z), velocity(vx, vy, vz) {}
	void update(double deltaTime);
};