#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "shader.hpp"
#include "shaders.h"
#include <vector>

class Program {
public:
  uint ID;
  bool failed = false;

  Program();

  void use();

  void nMat(std::vector<float> nMat);

  void tMat(std::vector<float> tMat);

private:
  GLint nLoc;
  GLint tLoc;
};
