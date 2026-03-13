#include "wind.h"


Wind::Wind() {
	windDirection = Vec3(1.0f, 0.2f, 0.0f).normalized();
	windStrength = 0.0f;
	windTimer = 0.0f;
	windDuration = 3.0f;
}

void Wind::update(float deltaTime) {
	windTimer += deltaTime;
	windDirection = Vec3(sin(windTimer * 0.2f * windDuration), sin(windTimer * 0.13f * windDuration) * 0.3f, cos(windTimer * 0.17f * windDuration));

	windStrength = (0.5f + sin(windTimer * 0.5f) * 0.5f) * 0.5f;
	wind = windDirection * windStrength;
}

Vec3 Wind::getWindEffect() {
	return wind;
}