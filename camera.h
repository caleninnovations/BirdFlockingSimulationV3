#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
	glm::vec3 position;
	glm::vec3 front;
	glm::vec3 up;

	float yaw;
	float pitch;
	float speed;
	float sensitivity;

	Camera(glm::vec3 startPos = glm::vec3(0, 0, 3));

	glm::mat4 GetViewMatrix();
	void ProcessKeyboard(bool* keys, float deltaTime);
	void ProcessMouseMovement(float xoffset, float yoffset, bool contrainPitch = true);
private:

	
};