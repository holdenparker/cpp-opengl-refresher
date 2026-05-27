#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

class Shader {
public:
  uint ID;
  bool failed = false;

  Shader(const char** shaderSource, GLenum shaderType);

  void deleteShader();
};
