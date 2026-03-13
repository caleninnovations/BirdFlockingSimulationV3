#include "window.h"

GLFWwindow* InitWindow() {
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); 	//Basically tell opengl what version and profile of openGL we are using
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);//Basically tell opengl what version and profile of openGL we are using
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);//Basically tell opengl what version and profile of openGL we are using

	GLFWwindow* window = glfwCreateWindow(800, 800, "Bird Simulation", NULL, NULL);
	if (window == NULL) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
	}
	glfwMakeContextCurrent(window); //Actually put the window in the context

	gladLoadGL();

	glViewport(0, 0, _WINDOW_WIDTH, _WINDOW_HEIGHT);	//From bottom left (0,0) to top right (WINDOW_WIDTH, WINDOW_HEIGHT) NOTE: different than normal
	glEnable(GL_DEPTH_TEST);

	return window;

}