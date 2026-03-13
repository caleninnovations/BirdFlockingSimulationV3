#pragma once
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
class Shader {
public:
	


	Shader(const char* vertexShaderPath, const char* fragmentShaderPath);
	~Shader();
	void use();


	void setUniform(const std::string& filename, const glm::vec3& vec);
	void setUniform(const std::string& filename, const glm::mat4& mat);

private:

	GLuint shaderProgram;
	GLuint getUniformLocation(const std::string& uniform);

};