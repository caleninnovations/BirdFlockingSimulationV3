#include "Bird.h"

void Bird::update(double deltaTime) {
	//Updates position
	position = position + velocity * deltaTime;

}


