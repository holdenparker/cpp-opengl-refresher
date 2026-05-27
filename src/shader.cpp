#include <iostream>
#include "shader.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>

Shader::Shader(const char** shaderSource, GLenum shaderType) {
  ID = glCreateShader(shaderType);
  glShaderSource(ID, 1, shaderSource, NULL);
  glCompileShader(ID);
  int success;
  glGetShaderiv(ID, GL_COMPILE_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetShaderInfoLog(ID, 512, NULL, infoLog);
    std::cerr << "Error compiling vertex shader: " << std::endl << infoLog << std::endl;
    failed = true;
  }
}

void Shader::deleteShader() {
  glDeleteShader(ID);
}