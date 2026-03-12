//Includes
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
#include "config.h"

//Globals
Flock* gFlock = nullptr;
Camera camera;
bool keys[1024];

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
	static bool firstMouse = true;
	static float lastX = _WINDOW_WIDTH / 2.0f;
	static float lastY = _WINDOW_HEIGHT / 2.0f;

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

void BirdMeshGenerator(std::vector<float>& vertices, int segments)
{
	float radius = 0.15f;
	float height = 0.3f;

	glm::vec3 tip(0.0f, 0.0f, height);
	glm::vec3 color(0.8f, 0.4f, 0.1f);

	for (int i = 0; i < segments; i++)
	{
		float theta1 = (float)i / segments * 2.0f * 3.1415926f;
		float theta2 = (float)(i + 1) / segments * 2.0f * 3.1415926f;

		glm::vec3 p1(radius * cos(theta1), radius * sin(theta1), 0.0f);
		glm::vec3 p2(radius * cos(theta2), radius * sin(theta2), 0.0f);

		// Compute smooth normals
		glm::vec3 n1 = glm::normalize(glm::vec3(p1.x, p1.y, radius / height));
		glm::vec3 n2 = glm::normalize(glm::vec3(p2.x, p2.y, radius / height));
		glm::vec3 tipNormal = glm::normalize(n1 + n2);

		auto pushVertex = [&](glm::vec3 p, glm::vec3 normal)
			{
				vertices.push_back(p.x);
				vertices.push_back(p.y);
				vertices.push_back(p.z);

				vertices.push_back(color.r);
				vertices.push_back(color.g);
				vertices.push_back(color.b);

				vertices.push_back(normal.x);
				vertices.push_back(normal.y);
				vertices.push_back(normal.z);
			};

		pushVertex(tip, tipNormal);
		pushVertex(p1, n1);
		pushVertex(p2, n2);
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

	//=== Callbacks ===
	glfwSetCursorPosCallback(window, mouse_callback); //Sets mouse callback
	glfwSetKeyCallback(window, key_callback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); //Hides cursor so mouse can move infinetely

	//Load GLAD and figure out what functions we have a whatevs
	gladLoadGL();

	//Specify the viewport of OpenGL in the window
	glViewport(0, 0, _WINDOW_WIDTH, _WINDOW_HEIGHT);	//From bottom left (0,0) to top right (WINDOW_WIDTH, WINDOW_HEIGHT) NOTE: different than normal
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
	GLuint lightDirLoc = glGetUniformLocation(shaderProgram, "uLightDir");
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
	glClearColor(0.068f, 0.85f, 0.90f, 1.0f);//Set the background to navy blue
	glClear(GL_COLOR_BUFFER_BIT);//Clean the back buffer and assign it the new color
	glfwSwapBuffers(window);	//Swap the back buffer with the front buffer

	//Initzialize Variables
	Flock flock; //Create Flock Object
	gFlock = &flock; //gFlock is a pointer that points to f jhe object

	for (int i = 0; i < 100; i++) {
		Bird b;

		b.position = Vec3(rand() % 10 - 5, rand() % 10 - 5, rand() % 10 - 5);

		b.velocity = Vec3(rand() % 10 - 5, rand() % 10 - 5, rand() % 10 - 5);
		b.velocity = b.velocity.normalized() * 3.0f;

		flock.birds.push_back(b);
	}

	std::vector<float> vertices;
	int segments = 8;
	BirdMeshGenerator(vertices, 8);

	// Upload mesh to GPU ONCE
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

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

		//Update Flock
		flock.update(deltaTime);

		//MATRIX HELL || Takes object coordinates and turns it into coordinates for the screen
		glm::mat4 model = glm::mat4(1.0f);
		glm::mat4 view = camera.GetViewMatrix(); 	//2. View Matrix: world space -> camera space
		glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)_WINDOW_WIDTH / _WINDOW_HEIGHT, 0.1f, 50.0f);


		//Upload to GPU

		glUseProgram(shaderProgram); //Use this shader program when drawing


		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
		glm::vec3 camPos = (glm::vec3)camera.position;
		glm::vec3 lightDir = glm::normalize(glm::vec3(1.0f, -1.0f, -1.0f));
		glUniform3fv(lightDirLoc, 1, glm::value_ptr(lightDir));
		glUniform3fv(viewLocCam, 1, glm::value_ptr(camPos));
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);//Clears current back buffer and sets to GL_COLOR_BUFFER_BIT which is whatever we set glClearColor to
		glBindVertexArray(VAO); //Tells gpu which array object is used for drawing. VAO tells how to intepret the data in the buffer

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

		for (int i = 0; i < flock.birds.size(); i++) {

			glm::vec3 castedPos = flock.birds[i].position.convertToGLM();
			glm::vec3 castedVelo = flock.birds[i].velocity.convertToGLM();

			glm::vec3 forward = glm::vec3(0, 0, 1);
			glm::vec3 dir = glm::normalize(castedVelo);

			float angle = acos(glm::dot(forward, dir));
			glm::vec3 axis = glm::normalize(glm::cross(forward, dir));

			if (glm::length(axis) < 0.0001f) {
				axis = glm::vec3(0, 1, 0);
			}
			axis = glm::normalize(axis);


			glm::mat4 rotation = glm::rotate(glm::mat4(1.0f), angle, axis);
			glm::mat4 translation = glm::translate(glm::mat4(1.0f), castedPos);

			glm::mat4 model = translation * rotation;
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glDrawArrays(GL_TRIANGLES, 0, vertices.size() / 9); //Draws the vector of points as GL_POINTS

		}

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