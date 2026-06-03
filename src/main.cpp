#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <sstream>
#include <string>
#include "program.hpp"
#include "hpgl.hpp"

void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
  std::cout << "frameBufferSizeCallback " << width << " " << height << std::endl;
  glViewport(0, 0, width, height);
}

int initGl(GLFWwindow*& window) {
  if (!glfwInit()) {
    std::cout << "Failed to initialize GLFW" << std::endl;
    return -1;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

  window = glfwCreateWindow(800, 600, "CPP and OpenGL Refresher", NULL, NULL);

  if (window == NULL) {
    std::cout << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }

  return 0;
}

void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
  }
}

int renderLoop(GLFWwindow* window, View& view) {
  uint VBO;
  uint VAO;
  uint EBO;
  glGenBuffers(1, &VBO);
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &EBO);
  glBindVertexArray(VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(HPGL_CONSTS::COLORED_CUBE_VERTICES), HPGL_CONSTS::COLORED_CUBE_VERTICES, GL_STATIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(HPGL_CONSTS::CUBE_INDICES), HPGL_CONSTS::CUBE_INDICES, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(4 * sizeof(float)));
  glEnableVertexAttribArray(1);
  
  glEnable(GL_CULL_FACE);

  while (!glfwWindowShouldClose(window)) {
    processInput(window);

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    view.rotateX(0.01f);
    view.rotateY(0.01f);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, sizeof(HPGL_CONSTS::CUBE_INDICES), GL_UNSIGNED_INT, 0);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }
  return 0;
}

int main() {
    std::cout << "Hello, world!" << std::endl;
    GLFWwindow* window = nullptr;
    int result = initGl(window);
    if (result != 0) {
      std::cout << "initGl result: " << result << std::endl;
      return result;
    }
    Program program;
    if (program.failed) {
      return -1;
    }
    program.use();
    View view(program);
    result = renderLoop(window, view);
    if (result != 0) {
      return result;
    }
    glfwTerminate();
    return result;
}
