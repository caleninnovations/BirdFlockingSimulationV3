#include "Bird.h"

void Bird::update(double deltaTime) {
	//Updates position
	position = position + velocity * deltaTime;

	//Screen Wrapping
	if (position.x < -1.05f) {
		position.x = 1.05f;
	}
	if (position.y < -1.05f) {
		position.y = 1.05f;
	}
	if (position.x > 1.05f) {
		position.x = -1.05f;
	}
	if (position.y > 1.05f) {
		position.y = -1.05;
	}
}

