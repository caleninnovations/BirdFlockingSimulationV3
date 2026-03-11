#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "shaderLoader.h"
#include "Flock.h"
#include "camera.h"
#include <chrono>
#include <thread>

//Globals
Flock* gFlock = nullptr;
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 800;
const double FPS = 60.0;
const double frameTime = 1.0 / FPS;
Camera camera;
bool keys[1024];

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
	static bool firstMouse = true;
	static float lastX = WINDOW_WIDTH / 2.0f;
	static float lastY = WINDOW_HEIGHT / 2.0f;

	if (firstMouse) {
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos;

	lastX = xpos;
	lastY = ypos;

	camera.ProcessMouseMovement(xoffset, yoffset);
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	if (key >= 0 && key < 1024) {
		if (action == GLFW_PRESS) {
			keys[key] = true;
		}

		if (action == GLFW_RELEASE) {
			keys[key] = false;
		}
	}
}

int main() {
	/*===Initialization of OpenGL===*/
	//Initialize glfw
	glfwInit(); 
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); 	//Basically tell opengl what version and profile of openGL we are using
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);//Basically tell opengl what version and profile of openGL we are using
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);//Basically tell opengl what version and profile of openGL we are using
	
	//Create Window
	GLFWwindow* window = glfwCreateWindow(800, 800, "Bird Simulation", NULL, NULL);
	if (window == NULL) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window); //Actually put the window in the context
	glfwSetCursorPosCallback(window, mouse_callback); //Sets mouse callback
	glfwSetKeyCallback(window, key_callback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); //Hides cursor so mouse can move infinetely

	//Load GLAD and figure out what functions we have a whatevs
	gladLoadGL();

	//Specify the viewport of OpenGL in the window
	glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);	//From bottom left (0,0) to top right (WINDOW_WIDTH, WINDOW_HEIGHT) NOTE: different than normal
	glEnable(GL_DEPTH_TEST);

	//Load shaders into program
	std::string vertexCode = LoadShaderSource("shader.vert");
	std::string fragmentCode = LoadShaderSource("shader.frag");
	const char* vShaderCode = vertexCode.c_str();
	const char* fShaderCode = fragmentCode.c_str();

	//Turn the vertex shader code and fragment shader code and compile it into an actual shader
	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER); //Create a object called vertex shader and says it is a vertext shader
	glShaderSource(vertexShader, 1, &vShaderCode, NULL);//Attach the code vertex shader and attached it to the shader object
	glCompileShader(vertexShader); //Compiles the shader code
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER); //Create an object called framgent shader that is a fragment shader
	glShaderSource(fragmentShader, 1, &fShaderCode, NULL); //Attaches the code to the fragment shader
	glCompileShader(fragmentShader); //Compiles the fragment shader
	
	//Make a shader program so that links all the shaders together in a pipeline
	GLuint shaderProgram = glCreateProgram(); //Creates a shader program
	glAttachShader(shaderProgram, vertexShader); //Attaches our vertexShader to the shader program
	glAttachShader(shaderProgram, fragmentShader); //Attaches our fragmentShader to the shader program
	glLinkProgram(shaderProgram);// Combines the shaders into a single executable program lol
	glDeleteShader(vertexShader);//Delete compiled shaders because they are in the program
	glDeleteShader(fragmentShader);//Delete compiled shaders because they are in the program
	
	//Initialize uniform location matrix
	glUseProgram(shaderProgram);
	GLuint modelLoc = glGetUniformLocation(shaderProgram, "uModel");
	GLuint viewLoc = glGetUniformLocation(shaderProgram, "uView");
	GLuint projectionLoc = glGetUniformLocation(shaderProgram, "uProjection");
	GLuint lightPosLoc = glGetUniformLocation(shaderProgram, "uLightPos");
	GLuint viewLocCam = glGetUniformLocation(shaderProgram, "uViewPos");

	//Vertex Array Object and Vertex Buffer Object Setup Madness
	GLuint VAO, VBO;
	glGenVertexArrays(1, &VAO);	//VAO is the vertex array object
	glGenBuffers(1, &VBO); //VBO is the vertex buffer object
	glBindVertexArray(VAO); //Tells OpenGL that all vertex configurations are stored on VAO
	glBindBuffer(GL_ARRAY_BUFFER, VBO); //VBO is a vertex buffer

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)0);	//Gives information about vertex's to OpenGL
	glEnableVertexAttribArray(0); //Enables the vertex attrib array at location 0
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	glBindVertexArray(0); 	//Unbinds VAO
	glBindBuffer(GL_ARRAY_BUFFER, 0); 	//Unbinds the VBO, not really sure why I want to do that


	/*===Actual Coding Portion===*/
	//Set the background to a sexy navy blue
	glClearColor(0.07f, 0.13f, 0.17f, 1.0f);//Set the background to navy blue
	glClear(GL_COLOR_BUFFER_BIT);//Clean the back buffer and assign it the new color
	glfwSwapBuffers(window);	//Swap the back buffer with the front buffer

	//Initzialize Variables
	Flock flock; //Create Flock Object
	gFlock = &flock; //gFlock is a pointer that points to flock object

	std::vector<float> vertices = {
		// front face
		-0.5f,-0.5f, 0.5f,  0.8, 0.3, 0.02,  0,0,1,
		 0.5f,-0.5f, 0.5f,  0.8, 0.3, 0.02,  0,0,1,
		 0.5f, 0.5f, 0.5f,  0.8, 0.3, 0.02,  0,0,1,

		 0.5f, 0.5f, 0.5f,  0.8, 0.3, 0.02,  0,0,1,
		-0.5f, 0.5f, 0.5f,  0.8, 0.3, 0.02,  0,0,1,
		-0.5f,-0.5f, 0.5f,  0.8, 0.3, 0.02,  0,0,1,

		// back face
		-0.5f,-0.5f,-0.5f,  0.8, 0.3, 0.02,  0,0,-1,
		-0.5f, 0.5f,-0.5f,  0.8, 0.3, 0.02,  0,0,-1,
		 0.5f, 0.5f,-0.5f,  0.8, 0.3, 0.02,  0,0,-1,

		 0.5f, 0.5f,-0.5f,  0.8, 0.3, 0.02,  0,0,-1,
		 0.5f,-0.5f,-0.5f,  0.8, 0.3, 0.02,  0,0,-1,
		-0.5f,-0.5f,-0.5f,  0.8, 0.3, 0.02,  0,0,-1,

		// left face
		-0.5f, 0.5f, 0.5f,  0.8, 0.3, 0.02,  -1,0,0,
		-0.5f, 0.5f,-0.5f,  0.8, 0.3, 0.02,  -1,0,0,
		-0.5f,-0.5f,-0.5f,  0.8, 0.3, 0.02,  -1,0,0,

		-0.5f,-0.5f,-0.5f,  0.8, 0.3, 0.02,  -1,0,0,
		-0.5f,-0.5f, 0.5f,  0.8, 0.3, 0.02,  -1,0,0,
		-0.5f, 0.5f, 0.5f,  0.8, 0.3, 0.02,  -1,0,0,

		// right face
		 0.5f, 0.5f, 0.5f,  0.8, 0.3, 0.02,  1,0,0,
		 0.5f,-0.5f,-0.5f,  0.8, 0.3, 0.02,  1,0,0,
		 0.5f, 0.5f,-0.5f,  0.8, 0.3, 0.02,  1,0,0,

		 0.5f,-0.5f,-0.5f,  0.8, 0.3, 0.02,  1,0,0,
		 0.5f, 0.5f, 0.5f,  0.8, 0.3, 0.02,  1,0,0,
		 0.5f,-0.5f, 0.5f,  0.8, 0.3, 0.02,  1,0,0,

		 // top face
		 -0.5f, 0.5f,-0.5f,  0.8, 0.3, 0.02,  0,1,0,
		 -0.5f, 0.5f, 0.5f,  0.8, 0.3, 0.02,  0,1,0,
		  0.5f, 0.5f, 0.5f,  0.8, 0.3, 0.02,  0,1,0,

		  0.5f, 0.5f, 0.5f,  0.8, 0.3, 0.02,  0,1,0,
		  0.5f, 0.5f,-0.5f,  0.8, 0.3, 0.02,  0,1,0,
		 -0.5f, 0.5f,-0.5f,  0.8, 0.3, 0.02,  0,1,0,

		 // bottom face
		 -0.5f,-0.5f,-0.5f,  0.8, 0.3, 0.02,  0,-1,0,
		  0.5f,-0.5f,-0.5f,  0.8, 0.3, 0.02,  0,-1,0,
		  0.5f,-0.5f, 0.5f,  0.8, 0.3, 0.02,  0,-1,0,

		  0.5f,-0.5f, 0.5f,  0.8, 0.3, 0.02,  0,-1,0,
		 -0.5f,-0.5f, 0.5f,  0.8, 0.3, 0.02,  0,-1,0,
		 -0.5f,-0.5f,-0.5f,  0.8, 0.3, 0.02,  0,-1,0
	};

	//Main loop
	auto lastTime = std::chrono::high_resolution_clock::now(); // Initialize lastTime
	while (!glfwWindowShouldClose(window)) {
		
		//Clock Management
		auto currentTime = std::chrono::high_resolution_clock::now(); //Track start time
		std::chrono::duration<double> elapsed = currentTime - lastTime; //Find elapsed time
		double deltaTime = elapsed.count(); //Convert elapsed in seconds || .count() converts from duration object to the raw number
		lastTime = currentTime; //Sets lastTime to currentTime after finding elapsed

		//Polls for events
		glfwPollEvents();//Take care of GLFW events
		camera.ProcessKeyboard(keys, deltaTime);

		//MATRIX HELL || Takes object coordinates and turns it into coordinates for the screen
		glm::mat4 model = glm::mat4(1.0f);
		float time = (float)glfwGetTime();
		model = glm::rotate(model,time, glm::vec3(0,1,0));// 1. Model matrix: object space -> world space
		glm::mat4 view = camera.GetViewMatrix(); 	//2. View Matrix: world space -> camera space
		glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)WINDOW_WIDTH / WINDOW_HEIGHT, 0.1f, 50.0f); 

		//Upload to GPU
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);//Clears current back buffer and sets to GL_COLOR_BUFFER_BIT which is whatever we set glClearColor to
		glBindBuffer(GL_ARRAY_BUFFER, VBO); //Tell openGL this is the buffer we are working with right now
		glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW); //Uploads data to GPU

		glUseProgram(shaderProgram); //Use this shader program when drawing
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
		glUniform3fv(lightPosLoc, 1, glm::value_ptr(glm::vec3(1.0f,1.0f,1.0f)));
		glm::vec3 camPos = (glm::vec3)camera.position;
		glUniform3fv(viewLocCam, 1, glm::value_ptr(camPos));
		glBindVertexArray(VAO); //Tells gpu which array object is used for drawing. VAO tells how to intepret the data in the buffer
		glDrawArrays(GL_TRIANGLES, 0, vertices.size()/9); //Draws the vector of points as GL_POINTS

		//Buffer Swap
		glfwSwapBuffers(window); //Actually Swaps the front and back buffer

		//Clock Management
		auto end = std::chrono::high_resolution_clock::now(); //Finds end of frame
		std::chrono::duration<double> frameDelta = end - currentTime; //Finds time between frames
		if (frameDelta.count() < frameTime) {
			std::this_thread::sleep_for(std::chrono::duration<double>(frameTime - frameDelta.count())); //Limits FPS to whatever FPS is
		}
	}

	//Cleanup
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteProgram(shaderProgram);
	glfwDestroyWindow(window); 	//Destroy Window
	glfwTerminate(); 	//Terminate GLFW

	return 0;
}