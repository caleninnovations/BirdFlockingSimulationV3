#pragma once
#include <vector>
#include "Bird.h"
#include "Grid.h"
#include "Vec2.h"
#include "Vec3.h"
#include "wind.h"

class Flock {

public:
	std::vector<Bird> birds;
	void update(double deltaTime, Vec3 wind);
private:


};