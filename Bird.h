#pragma once
#include "Vec2.h"
struct Bird {

	Vec2 position;
	Vec2 velocity;
	Bird() : position(0, 0), velocity(0, 0) {}
	Bird(float x, float y, float vx, float vy) : position(x, y), velocity(vx, vy) {}
	void update(double deltaTime);
};