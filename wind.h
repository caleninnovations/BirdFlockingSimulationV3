#pragma once
#include "Vec3.h"
class Wind {

public:
	Wind();
	void update(float deltaTime);
	Vec3 getWindEffect();

private:
	Vec3 windDirection;
	Vec3 wind;
	float windStrength;
	float windTimer;
	float windDuration;
	
};
