#pragma once
#include <iostream>
#include <vector>
#include <cmath>
#include "program.hpp"

using std::vector;

/**
 * This is a utility library based on my
 * my old JavaScript Capstone project.
 */

namespace HPGL_CONSTS {
  constexpr int CUBE_INDICES[] = {
    1, 0, 3, 1, 3, 2,
    2, 3, 7, 2, 7, 6,
    3, 0, 4, 3, 4, 7,
    6, 5, 1, 6, 1, 2,
    4, 5, 6, 4, 6, 7,
    5, 4, 0, 5, 0, 1
  };

  constexpr float COLORED_CUBE_VERTICES[] = {
    // vertices                 // colors
    -0.5f, -0.5f,  0.5f, 1.0f, 0.0f, 0.0f, 0.0f, // black
    -0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 0.0f, 0.0f, // red
     0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 1.0f, 0.0f, // yellow
     0.5f, -0.5f,  0.5f, 1.0f, 0.0f, 1.0f, 0.0f, // green
    -0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, // blue
    -0.5f,  0.5f, -0.5f, 1.0f, 1.0f, 0.0f, 1.0f, // magenta
     0.5f,  0.5f, -0.5f, 1.0f, 0.0f, 1.0f, 1.0f, // cyan
     0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 1.0f  // white
  };
}

class View {
public:
  View(Program program);
  void rotateX(float theta);
  void rotateY(float theta);
  void rotateZ(float theta);
  void panX(float delta);
  void panY(float delta);
  void panZ(float delta);
  void scaleX(float delta);
  void scaleY(float delta);
  void scaleZ(float delta);
private:
  void setTransl();
  Program program;
  float rx = 0;
  float ry = 0;
  float rz = 0;
  float px = 0;
  float py = 0;
  float pz = 0;
  float sx = 1;
  float sy = 1;
  float sz = 1;
};

/**
 * Calculates the determinant of a 1x1, 2x2, 3x3, or 4x4 matric
 */
float determinant(vector<float> mat);

/**
 * Returns the inverse of a 1x1, 2x2, 3x3, or 4x4 matrix
 */
vector<float> inverseMatrix(vector<float> mat);

/**
 * Returns the transpose of the given matrix
 */
vector<float> transpose(vector<float> mat);

/**
 * Returns the matrix for rotation, scaling, and panning
 */
vector<float> translationMatrix(vector<float> rot, vector<float> pan, vector<float> sca);

/**
 * Returns the normal matrix for a given translation matrix
 */
vector<float> normalMatrix(vector<float> translMat);
