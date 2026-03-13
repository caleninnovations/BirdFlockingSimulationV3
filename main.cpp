//Includes
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "shader.h"
#include "Flock.h"
#include "camera.h"
#include <chrono>
#include <thread>
#include "config.h"
#include "window.h"
#include "wind.h"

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
	float height = 0.6f;

	const float PI = 3.1415926535f;

	// Center the cone so rotation looks correct
	glm::vec3 tip(0.0f, 0.0f, height * 0.5f);
	glm::vec3 baseCenter(0.0f, 0.0f, -height * 0.5f);

	glm::vec3 color(0.8f, 0.4f, 0.1f);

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

	for (int i = 0; i < segments; i++)
	{
		float theta1 = (float)i / segments * 2.0f * PI;
		float theta2 = (float)(i + 1) / segments * 2.0f * PI;

		glm::vec3 p1(radius * cos(theta1), radius * sin(theta1), baseCenter.z);
		glm::vec3 p2(radius * cos(theta2), radius * sin(theta2), baseCenter.z);

		// Smooth normals for the cone sides
		glm::vec3 n1 = glm::normalize(glm::vec3(p1.x, p1.y, radius / height));
		glm::vec3 n2 = glm::normalize(glm::vec3(p2.x, p2.y, radius / height));
		glm::vec3 tipNormal = glm::normalize(n1 + n2);

		// ----- Cone side -----
		pushVertex(tip, tipNormal);
		pushVertex(p1, n1);
		pushVertex(p2, n2);

		// ----- Bottom cap -----
		glm::vec3 baseNormal(0.0f, 0.0f, -1.0f);

		pushVertex(baseCenter, baseNormal);
		pushVertex(p2, baseNormal);
		pushVertex(p1, baseNormal);
	}
}

int main() {
	/*===Initialization of OpenGL===*/

	//=== Create Window ===
	GLFWwindow* window = InitWindow();

	//=== Callbacks ===
	glfwSetCursorPosCallback(window, mouse_callback); //Sets mouse callback
	glfwSetKeyCallback(window, key_callback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); //Hides cursor so mouse can move infinetely

	//=== Initialize Shader ===
	Shader shader("shader.vert", "shader.frag");
	shader.use();

	//Vertex Array Object and Vertex Buffer Object Setup Madness
	GLuint VAO, VBO, instanceVBO;
	glGenVertexArrays(1, &VAO);	//VAO is the vertex array object
	glGenBuffers(1, &VBO); //VBO is the vertex buffer object
	glGenBuffers(1, &instanceVBO);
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
	glClearColor(0.068f, 0.5f, 0.5f, 1.0f);//Set the background to navy blue
	glClear(GL_COLOR_BUFFER_BIT);//Clean the back buffer and assign it the new color
	glfwSwapBuffers(window);	//Swap the back buffer with the front buffer


	
	//Initzialize Variables
	Flock flock; //Create Flock Object
	Wind wind;

	int numPacks = 15;
	int birdsPerPack = 75;

	for (int i = 0; i < numPacks; i++) {
		
		Vec3 packCenter(rand() % 50 - 25, rand() % 50 - 25, rand() % 30 - 15);

		for (int j = 0; j < birdsPerPack; j++) {
			Bird b;
			// Random position around pack center
			b.position = packCenter + Vec3(
				((rand() % 100) / 100.0f - 0.5f) * 2.0f,  // x offset [-1,1]
				((rand() % 100) / 100.0f - 0.5f) * 2.0f,  // y offset [-1,1]
				((rand() % 100) / 100.0f - 0.5f) * 2.0f   // z offset [-1,1]
			);

			// Random velocity
			b.velocity = Vec3(rand() % 10 - 5, rand() % 10 - 5, rand() % 10 - 5).normalized() * 3.0f;

			flock.birds.push_back(b);
		}
	}


	std::vector<float> vertices;
	int segments = 8;
	BirdMeshGenerator(vertices, 8);

	// Upload mesh to GPU ONCE
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
	glBufferData(GL_ARRAY_BUFFER, flock.birds.size() * sizeof(glm::mat4), nullptr, GL_DYNAMIC_DRAW);

	for (int i = 0; i < 4; i++) {
		glEnableVertexAttribArray(3 + i);
		glVertexAttribPointer(3 + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(sizeof(glm::vec4) * i));
		glVertexAttribDivisor(3 + i, 1);
	}
	glBindVertexArray(0);

	std::vector<glm::mat4> modelMatricies;
	modelMatricies.reserve(2000);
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

		//Update Wind
		wind.update(deltaTime);
		
		//Update Flock
		flock.update(deltaTime, wind.getWindEffect());

		//MATRIX HELL || Takes object coordinates and turns it into coordinates for the screen
		glm::mat4 model = glm::mat4(1.0f);
		model = glm::scale(model, glm::vec3(0.5f));
		glm::mat4 view = camera.GetViewMatrix(); 	//2. View Matrix: world space -> camera space
		glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)_WINDOW_WIDTH / _WINDOW_HEIGHT, 0.1f, 50.0f);

		//VECTOR HEAVEN
		glm::vec3 camPos = (glm::vec3)camera.position;
		glm::vec3 lightDir = glm::normalize(glm::vec3(1.0f, -1.0f, -1.0f));

		//Upload to GPU
		shader.use(); //Make sure we are using the shader
		shader.setUniform("uView", view);
		shader.setUniform("uProjection", projection);
		shader.setUniform("uLightDir", lightDir);
		shader.setUniform("uViewPos", camPos);
		shader.setUniform("uFogColor", glm::vec3(0.6f, 0.75f, 0.9f));
		shader.setUniform("uFogStart", 10.0f);
		shader.setUniform("uFogEnd", 40.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);//Clears current back buffer and sets to GL_COLOR_BUFFER_BIT which is whatever we set glClearColor to
		glBindVertexArray(VAO); //Tells gpu which array object is used for drawing. VAO tells how to intepret the data in the buffer


		modelMatricies.clear();


		for (auto& bird : flock.birds) {
			glm::vec3 pos = bird.position.convertToGLM();
			glm::vec3 vel = bird.velocity.convertToGLM();

			glm::vec3 forward = glm::vec3(0, 0, 1);
			glm::vec3 dir = glm::normalize(vel);

			float angle = acos(glm::dot(forward, dir));
			glm::vec3 axis = glm::normalize(glm::cross(forward, dir));

			if (glm::length(axis) < 0.0001f) {
				axis = glm::vec3(0, 1, 0);
			}

			glm::mat4 rotation = glm::rotate(glm::mat4(1.0f), angle, axis);
			glm::mat4 translation = glm::translate(glm::mat4(1.0f), pos);

			glm::mat4 model = translation * rotation;

			modelMatricies.push_back(model);
		}

		glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
		glBufferData(GL_ARRAY_BUFFER, modelMatricies.size() * sizeof(glm::mat4), modelMatricies.data(), GL_DYNAMIC_DRAW);

		glDrawArraysInstanced(GL_TRIANGLES, 0, vertices.size() / 9, flock.birds.size());

		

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
	glfwDestroyWindow(window); 	//Destroy Window
	glfwTerminate(); 	//Terminate GLFW

	return 0;
}