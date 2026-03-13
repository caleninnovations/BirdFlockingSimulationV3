#include "shader.h"

Shader::Shader(const char* vertexShaderPath, const char* fragmentShaderPath) {
    
    int success;
    char infoLog[512];

    //Vertex Shader To String and Whatevs
    std::ifstream vertexFile(vertexShaderPath);
    std::stringstream vertexBuffer;
    vertexBuffer << vertexFile.rdbuf();
    std::string vertexCodeString = vertexBuffer.str();
    const char* vertexCodeCharP = vertexCodeString.c_str();

    //Fragment Shader to String and Whatevs
    std::ifstream fragmentFile(fragmentShaderPath);
    std::stringstream fragmentBuffer;
    fragmentBuffer << fragmentFile.rdbuf();
    std::string fragmentCodeString = fragmentBuffer.str();
    const char* fragmentCodeCharP = fragmentCodeString.c_str();

    //File Reading Check
    if (!vertexFile.is_open() || !fragmentFile.is_open()) {
        std::cerr << "Failed to open shader file(s)" << std::endl;
    }

    //Create Vertex Shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexCodeCharP, NULL);//Attach the code vertex shader and attached it to the shader object
    glCompileShader(vertexShader); //Compiles the shader code
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);     //Error Checking for vertex shader
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cerr << "Vertex Shader compilation error:\n" << infoLog << std::endl;
    }

    //Create Fragment Shader
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentCodeCharP, NULL); //Attaches the code to the fragment shader
    glCompileShader(fragmentShader); //Compiles the fragment shader
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);     //Error Checking for vertex shader
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cerr << "Fragment Shader compilation error:\n" << infoLog << std::endl;
    }

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader); //Attaches our vertexShader to the shader program
    glAttachShader(shaderProgram, fragmentShader); //Attaches our fragmentShader to the shader program
    glLinkProgram(shaderProgram);// Combines the shaders into a single executable program lol
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cerr << "Shader Program linking error:\n" << infoLog << std::endl;
    }
    glDeleteShader(vertexShader);//Delete compiled shaders because they are in the program
    glDeleteShader(fragmentShader);//Delete compiled shaders because they are in the program

}

void Shader::use() { glUseProgram(shaderProgram);}

GLuint Shader::getUniformLocation(const std::string& uniform) {
    return glGetUniformLocation(shaderProgram, uniform.c_str());
}

void Shader::setUniform(const std::string& filename, const glm::vec3& vec) {
    glUniform3fv(glGetUniformLocation(shaderProgram, filename.c_str()), 1, glm::value_ptr(vec));
}

void Shader::setUniform(const std::string& filename, const glm::mat4& mat) {
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, filename.c_str()), 1, GL_FALSE, glm::value_ptr(mat));
}

Shader::~Shader() {
    glDeleteProgram(shaderProgram);
}