#pragma once
#include <vector>
#include "Bird.h"
#include "Grid.h"
#include "Vec2.h"
#include "Vec3.h"
class Flock {

public:
	std::vector<Bird> birds;

	void update(double deltaTime);
	void addBird(Vec2 position);
private:


};