#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "shader.hpp"
#include "shaders.h"

class Program {
public:
  uint ID;
  bool failed = false;

  Program();

  void use();
};
