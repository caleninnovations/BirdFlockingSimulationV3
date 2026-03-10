#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Flock.h"
#include <chrono>
#include <thread>

//Globals
Flock* gFlock = nullptr;
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 800;
const double FPS = 60.0;
const double frameTime = 1.0 / FPS;
//Hello
//Vertex Shader Code
//Translates the position data given and actually fills in those pixels
const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";

//Fragment Shader Code
//Takes the position and color data given and shades in those points with specific colors and what not
const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(0.8f, 0.3f, 0.02f, 1.0f);\n"
"}\n\0";

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
		double xpos, ypos;
		glfwGetCursorPos(window, &xpos, &ypos);

		for (int i = 0; i < 20; i++) {
			//Flip y to match simulation coordinates (0,0 at bottom left)
			ypos = WINDOW_HEIGHT - ypos;

			xpos = (xpos / WINDOW_WIDTH) * 2.0f - 1.0f;
			ypos = (ypos / WINDOW_HEIGHT) * 2.0f - 1.0f;
			std::cout << " Position: " << xpos << " , " << ypos;

			float vx = (rand() % 100 - 50) / 100.0f;
			float vy = (rand() % 100 - 50) / 100.0f;
			std::cout << "   Velocity: " << vx << " , " << vy;
			gFlock->birds.push_back(Bird(xpos, ypos, vx, vy));
		}


	}
}

int main() {

	//Initialize glfw
	glfwInit();

	//Basically tell opengl what version and profile of openGL we are using
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	

	//Create Window
	GLFWwindow* window = glfwCreateWindow(800, 800, "Bird Simulation", NULL, NULL);
	if (window == NULL) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window); //Actually put the window in the context

	//Load GLAD and figure out what functions we have a whatevs
	gladLoadGL();

	//Specify the viewport of OpenGL in the window
	//From bottom left (0,0) to top right (800,800) NOTE: different than normal
	glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

	//Turn the vertex shader code and compile it into an actual shader
	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertexShader);

	//Turn the fragment shader code and compile it into an actual shader
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);
	
	//Make a shader program so the shaders can be executed
	GLuint shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	//Delete shaders because they are in the program
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
	
	//Handles AKA ID's for the objects stored on the GPU
	//VAO is the vertex array object
	//VBO is the vertex buffer object

	GLuint VAO, VBO;
	glGenVertexArrays(1, &VAO);		//Generates the VAO and VBO
	glGenBuffers(1, &VBO);		//Generates the VAO and VBO


	glBindVertexArray(VAO); 	//Tells OpenGL that all vertex configurations are stored on VAO
	glBindBuffer(GL_ARRAY_BUFFER, VBO); 	//VBO is a vertex buffer
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);	//Gives information about vertex's to OpenGL
	glEnableVertexAttribArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0); 	//Honestly IDK
	glBindVertexArray(0); 	//Honestly IDK

	//Set the background to navy blue
	glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
	//Clean the back buffer and assign it the new color
	glClear(GL_COLOR_BUFFER_BIT);
	//Swap the back buffer with the front buffer
	glfwSwapBuffers(window);

	//Initzialize Flock
	Flock flock;
	gFlock = &flock;

	//Register Mouse Button Callback
	glfwSetMouseButtonCallback(window, mouse_button_callback);

	auto lastTime = std::chrono::high_resolution_clock::now();
	//Main loop
	while (!glfwWindowShouldClose(window)) {
		auto currentTime = std::chrono::high_resolution_clock::now(); //Track start time
		std::chrono::duration<double> elapsed = currentTime - lastTime;
		double deltaTime = elapsed.count();
		lastTime = currentTime;
		glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		//Update flock positions
		flock.update(deltaTime);

		//Add bird positions to verticies vector
		std::vector<float> birdVertices;
		for (const Bird& b : flock.birds) {
			birdVertices.push_back(b.position.x);
			birdVertices.push_back(b.position.y);
			birdVertices.push_back(0.0f);
		}

		//Upload to GPU
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, birdVertices.size() * sizeof(float), birdVertices.data(), GL_DYNAMIC_DRAW);

		glUseProgram(shaderProgram);
		glPointSize(2.0f);
		glBindVertexArray(VAO);
		glDrawArrays(GL_POINTS, 0, flock.birds.size());

		glfwSwapBuffers(window);
		glfwPollEvents(); 		//Tkae care of GLFW events

		auto end = std::chrono::high_resolution_clock::now();
		std::chrono::duration<double> frameDelta = end - currentTime;
		if (frameDelta.count() < frameTime) {
			std::this_thread::sleep_for(std::chrono::duration<double>(frameTime - frameDelta.count()));
		}
	}

	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteProgram(shaderProgram);
	glfwDestroyWindow(window); 	//Destroy Window
	glfwTerminate(); 	//Terminate GLFW

	return 0;
}