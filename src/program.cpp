#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "shader.hpp"
#include "program.hpp"
#include "shaders.h"

Program::Program() {
  ID = glCreateProgram();
  Shader vertexShader(&VERTEX_SHADER_SRC, GL_VERTEX_SHADER);
  Shader fragmentShader(&FRAGMENT_SHADER_SRC, GL_FRAGMENT_SHADER);

  glAttachShader(ID, vertexShader.ID);
  if (vertexShader.failed) {
    failed = true;
    return;
  }
  glAttachShader(ID, fragmentShader.ID);
  if (fragmentShader.failed) {
    failed = true;
    vertexShader.deleteShader();
    return;
  }
  glLinkProgram(ID);

  int success;
  glGetProgramiv(ID, GL_LINK_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetProgramInfoLog(ID, 512, NULL, infoLog);
    std::cerr << "Error linking shader program: " << std::endl << infoLog << std::endl;
    failed = true;
    return;
  }

  vertexShader.deleteShader();
  fragmentShader.deleteShader();
}

void Program::use() {
  glUseProgram(ID);
}
