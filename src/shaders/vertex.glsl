#version 330 core
layout (location = 0) in vec4 aPos;
layout (location = 1) in vec3 aColor;

in vec4 aNor;

uniform mat3 nMat;
uniform mat4 tMat;

out vec3 ourColor;

void main() {
  vec3 liPos = vec3(1.0, 1.0, 1.0);
  vec3 liDir = vec3(-0.25, -0.25, -0.25);
  vec3 poiLiDir = normalize(liPos - (tMat * aPos).xyz);
  vec3 dirCol = vec3(0.39, 0.0, 0.0);
  vec3 poiCol = vec3(0.0, 0.208, 0.0);
  vec3 transNorms = normalize(nMat * aNor.xyz);
  float dirLiWe = max(dot(transNorms, liDir), 0.0);
  float poiLiWe = max(dot(transNorms, poiLiDir), 0.0);
  ourColor = aColor + (dirCol * dirLiWe) + (poiCol * poiLiWe);
  gl_Position = tMat * aPos;
}
