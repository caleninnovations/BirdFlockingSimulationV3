#include "camera.h"
#include <GLFW/glfw3.h>

Camera::Camera(glm::vec3 startPos) 
	:position(startPos), front(glm::vec3(0,0,-1)), up(glm::vec3(0,1,0)), 
	 yaw(-90.0f), pitch(0.0f), speed(2.5f), sensitivity(0.1f)
		{}


glm::mat4 Camera::GetViewMatrix() {
	return glm::lookAt(position, position + front, up);
}


void Camera::ProcessKeyboard(bool* keys, float deltaTime) {
	float velocity = speed * deltaTime;
	glm::vec3 right = glm::normalize(glm::cross(front, up));
	if (keys[GLFW_KEY_W]) position += front * velocity;
	if (keys[GLFW_KEY_S]) position -= front * velocity;
	if (keys[GLFW_KEY_A]) position -= right * velocity;
	if (keys[GLFW_KEY_D]) position += right * velocity;
	if (keys[GLFW_KEY_SPACE]) position += up * velocity;
	if (keys[GLFW_KEY_LEFT_SHIFT]) position -= up * velocity;
}


void Camera::ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch) {
	xoffset *= sensitivity;
	yoffset *= sensitivity;

	yaw += xoffset;
	pitch += yoffset;

	if (constrainPitch) {
		if (pitch > 89.0f) pitch = 89.0f;
		if (pitch < -89.0f) pitch = -89.0f;
	}

	glm::vec3 newFront;
	newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	newFront.y = sin(glm::radians(pitch));
	newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	front = glm::normalize(newFront);
}