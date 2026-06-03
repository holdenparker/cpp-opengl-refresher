#include <iostream>
#include <vector>
#include <cmath>
#include "program.hpp"
#include "hpgl.hpp"

using std::vector;
using std::cos;
using std::sin;

/**
 * This is a utility library based on my
 * my old JavaScript Capstone project.
 */

/**
 * Calculates the determinant of a 1x1, 2x2, 3x3, or 4x4 matric
 */
float determinant(vector<float> mat) {
  switch(mat.size()) {
    case 1: return 1;
    case 4: return (mat[0] * mat[3]) - (mat[1] * mat[2]);
    case 9: return
      (mat[0] * determinant({mat[4], mat[5], mat[7], mat[8]})) -
      (mat[1] * determinant({mat[3], mat[5], mat[6], mat[8]})) +
      (mat[2] * determinant({mat[3], mat[4], mat[6], mat[7]}));
    case 16: return
      (mat[0] * determinant({mat[5], mat[6], mat[7], mat[9], mat[10], mat[11], mat[13], mat[14], mat[15]})) -
      (mat[1] * determinant({mat[4], mat[6], mat[7], mat[8], mat[10], mat[11], mat[12], mat[14], mat[15]})) +
      (mat[2] * determinant({mat[4], mat[5], mat[7], mat[8], mat[9], mat[11], mat[12], mat[13], mat[15]})) -
      (mat[3] * determinant({mat[4], mat[5], mat[6], mat[8], mat[9], mat[10], mat[12], mat[13], mat[14]}));
  }
  std::cerr << "Attempting to calculate determinant with vector of size: " << mat.size() << std::endl;
  return -1;
}

/**
 * Returns the inverse of a 1x1, 2x2, 3x3, or 4x4 matrix
 */
vector<float> inverseMatrix(vector<float> mat) {
  float det = determinant(mat);
  switch (mat.size()) {
    case 1: return {1/mat[0]};
    case 4: return {
      mat[3] / det, -mat[1] / det,
      -mat[2] / det, mat[0] / det
    };
    case 9: return {
      determinant({
        mat[4], mat[5],
        mat[7], mat[8]
      }) / det,
      -determinant({
        mat[1], mat[2],
        mat[7], mat[8]
      }) / det,
      determinant({
        mat[1], mat[2],
        mat[4], mat[5]
      }) / det,

      -determinant({
        mat[3], mat[5],
        mat[6], mat[8]
      }) / det,
      determinant({
        mat[0], mat[2],
        mat[6], mat[8]
      }) / det,
      -determinant({
        mat[0], mat[2],
        mat[3], mat[5]
      }) / det,

      determinant({
        mat[3], mat[4],
        mat[6], mat[7]
      }) / det,
      -determinant({
        mat[0], mat[1],
        mat[6], mat[7]
      }) / det,
      determinant({
        mat[0], mat[1],
        mat[3], mat[4]
      }) / det
    };
    case 16: return {
      determinant({
        mat[5] ,mat[6] ,mat[7],
        mat[9], mat[10], mat[11],
        mat[13],mat[14],mat[15]
      }) / det, 
      -determinant({
        mat[1], mat[2], mat[3],
        mat[9], mat[10], mat[11],
        mat[13],mat[14],mat[15]
      }) / det, 
      determinant({
        mat[1], mat[2], mat[3],
        mat[5], mat[6], mat[7],
        mat[13], mat[14], mat[15]
      }) / det, 
      -determinant({
        mat[1], mat[2], mat[3],
        mat[5], mat[6], mat[7],
        mat[9], mat[10], mat[11]
      }) / det, 

      -determinant({
        mat[4], mat[6], mat[7],
        mat[8], mat[10], mat[11],
        mat[12], mat[14], mat[15]
      }) / det,
      determinant({
        mat[0], mat[2], mat[3],
        mat[8], mat[10], mat[11],
        mat[12], mat[14], mat[15]
      }) / det,
      -determinant({
        mat[0], mat[2], mat[3],
        mat[4], mat[6], mat[7],
        mat[12], mat[14], mat[15]
      }) / det, 
      determinant({
        mat[0], mat[2], mat[3],
        mat[4], mat[6], mat[7],
        mat[8], mat[10], mat[11]
      }) / det,

      determinant({
        mat[4], mat[5], mat[7],
        mat[8], mat[9], mat[11],
        mat[12], mat[13], mat[15]
      }) / det, 
      -determinant({
        mat[0], mat[1], mat[3],
        mat[8], mat[9], mat[11],
        mat[12], mat[13], mat[15]
      }) / det, 
      determinant({
        mat[0], mat[1], mat[3],
        mat[4], mat[5], mat[7],
        mat[12], mat[13], mat[15]
      }) / det, 
      -determinant({
        mat[0], mat[1], mat[3],
        mat[4], mat[5], mat[7],
        mat[8], mat[9], mat[11]
      }) / det, 

      -determinant({
        mat[4], mat[5], mat[6],
        mat[8], mat[9], mat[10],
        mat[12], mat[13], mat[14]
      }) / det, 
      determinant({
        mat[0], mat[1], mat[2],
        mat[8], mat[9], mat[10],
        mat[12], mat[13], mat[14]
      }) / det, 
      -determinant({
        mat[0], mat[1], mat[2],
        mat[4], mat[5], mat[6],
        mat[12], mat[13], mat[14]
      }) / det,
      determinant({
        mat[0], mat[1], mat[2],
        mat[4], mat[5], mat[6],
        mat[8], mat[9], mat[10]
      }) / det
    };
  }
  std::cerr << "Attempting to calculate inverseMatrix with vector of size: " << mat.size() << std::endl;
  return {-1.0f};
}

/**
 * Returns the transpose of the given matrix
 */
vector<float> transpose(vector<float> mat) {
  switch (mat.size()) {
    case 1: return mat;
    case 4: return {
      mat[0], mat[2],
      mat[1], mat[3]
    };
    case 9: return {
      mat[0], mat[3], mat[6],
      mat[1], mat[4], mat[7],
      mat[2], mat[5], mat[8]
    };
    case 16: return {
      mat[0], mat[4], mat[8], mat[12],
      mat[1], mat[5], mat[9], mat[13],
      mat[2], mat[6], mat[10], mat[14],
      mat[3], mat[7], mat[11], mat[15]
    };
  }
  std::cerr << "Attempting to calculate transpose with vector of size: " << mat.size() << std::endl;
  return {-1.0f};
}

/**
 * Returns the matrix for rotation, scaling, and panning
 */
vector<float> translationMatrix(vector<float> rot, vector<float> pan, vector<float> sca) {
  int rs = rot.size();
  int ps = pan.size();
  int ss = sca.size();
  float cosx;
  float cosy;
  float cosz;
  float sinx;
  float siny;
  float sinz;
  if (rs > 0) {
    cosx = cos(rot[0]);
    sinx = sin(rot[0]);
  } else {
    cosx = 1;
    sinx = 0;
  }
  if (rs > 1) {
    cosy = cos(rot[1]);
    siny = sin(rot[1]);
  } else {
    cosy = 1;
    siny = 0;
  }
  if (rs > 2) {
    cosz = cos(rot[2]);
    sinz = sin(rot[2]);
  } else {
    cosz = 1;
    sinz = 0;
  }
  float sx = ss > 0 ? sca[0] : 0.0f;
  float sy = ss > 1 ? sca[1] : 0.0f;
  float sz = ss > 2 ? sca[2] : 0.0f;

  return {
    sx * cosz * cosy,
    sx * ((sinz * cosx) + (cosz * (-siny) * (-siny))),
    sx * ((sinz * cosx) + (cosz * (-siny) * cosx)),
    0.0f,

    sy * (-sinz) * cosy,
    sy * ((cosz * cosx) + ((-sinz) * (-siny) * (-sinx))),
    sy * ((cosz * sinx) + ((-sinz) * (-siny) * cosx)),
    0.0f,

    sz * siny,
    sz * cosy * (-sinx),
    sz * cosy * cosx,
    0.0f,

    ps > 0 ? pan[0] : 0.0f,
    ps > 1 ? pan[1] : 0.0f,
    ps > 2 ? pan[2] : 0.0f,
    1.0f
  };
}

/**
 * Returns the normal matrix for a given translation matrix
 */
vector<float> normalMatrix(vector<float> translMat) {
  if (translMat.size() != 16) {
    std::cerr << "Attempting to calculate normal matrix with translMat vector of size: " << translMat.size() << std::endl;
    return {-1.0f};
  }
  return transpose(inverseMatrix({
    translMat[0], translMat[1], translMat[2],
    translMat[4], translMat[5], translMat[6],
    translMat[8], translMat[9], translMat[10]
  }));
}

void View::setTransl() {
  vector<float> transl = translationMatrix({
    rx, ry, rz
  }, {
    px, py, pz
  }, {
    sx, sy, sz
  });
  program.tMat(transl);
  program.nMat(normalMatrix(transl));
}

View::View(Program prog) {
  program = prog;
  setTransl();
}

void View::rotateX(float theta) {
  rx += theta;
  setTransl();
}
void View::rotateY(float theta) {
  ry += theta;
  setTransl();
}
void View::rotateZ(float theta) {
  rz += theta;
  setTransl();
}
void View::panX(float delta) {
  px += delta;
  setTransl();
}
void View::panY(float delta) {
  py += delta;
  setTransl();
}
void View::panZ(float delta) {
  pz += delta;
  setTransl();
}
void View::scaleX(float delta) {
  sx += delta;
  setTransl();
}
void View::scaleY(float delta) {
  sy += delta;
  setTransl();
}
void View::scaleZ(float delta) {
  sz += delta;
  setTransl();
}
