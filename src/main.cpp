#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "shaders.h"

void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
  std::cout << "frameBufferSizeCallback " << width << " " << height << std::endl;
  glViewport(0, 0, width, height);
}

std::string loadShader(std::string& shaderName) {
  std::string result;
  std::ifstream fileStream("shaders/" + shaderName + ".glsl", std::ios::in);

  if (!fileStream.is_open()) {
    std::cerr << "Could not read shaders/" << shaderName << ".glsl." << std::endl;
    return "";
  }

  std::stringstream sstr;
  sstr << fileStream.rdbuf();
  result = sstr.str();
  fileStream.close();
  return result;
}

uint createShader(const char** shaderSource, GLenum shaderType) {
  uint shader = glCreateShader(shaderType);
  glShaderSource(shader, 1, shaderSource, NULL);
  glCompileShader(shader);
  int success;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetShaderInfoLog(shader, 512, NULL, infoLog);
    std::cout << "Error compiling vertex shader: " << std::endl << infoLog << std::endl;
    return -1;
  }
  return shader;
}

int createProgram() {
  uint vertexShader = createShader(&VERTEX_SHADER_SRC, GL_VERTEX_SHADER);
  if (vertexShader == -1) {
    return -1;
  }
  uint fragmentShader = createShader(&FRAGMENT_SHADER_SRC, GL_FRAGMENT_SHADER);
  if (fragmentShader == -1) {
    return -1;
  }
  uint shaderProgram = glCreateProgram();
  glAttachShader(shaderProgram, vertexShader);
  glAttachShader(shaderProgram, fragmentShader);
  glLinkProgram(shaderProgram);
  int success;
  glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
    std::cout << "Error linking shader program: " << infoLog << std::endl;
    return -1;
  }

  glUseProgram(shaderProgram);
  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);
  return 0;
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

int renderLoop(GLFWwindow* window) {
  float rectangle[] = {
     0.5f,  0.5f, 0.0f,
     0.5f, -0.5f, 0.0f,
    -0.5f, -0.5f, 0.0f,
    -0.5f,  0.5f, 0.0f
  };

  uint indices[] = {
    0, 1, 3,
    1, 2, 3
  };

  uint VBO;
  uint VAO;
  uint EBO;
  glGenBuffers(1, &VBO);
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &EBO);
  glBindVertexArray(VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(rectangle), rectangle, GL_STATIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);
  
  while (!glfwWindowShouldClose(window)) {
    processInput(window);

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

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
    result = createProgram();
    if (result != 0) {
      std::cout << "createProgram result: " << result << std::endl;
      return result;
    }
    result = renderLoop(window);
    if (result != 0) {
      return result;
    }
    glfwTerminate();
    return result;
}
