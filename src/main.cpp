#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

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

int renderLoop(GLFWwindow* window) {
  while (!glfwWindowShouldClose(window)) {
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
    result = renderLoop(window);
    if (result != 0) {
      return result;
    }
    glfwTerminate();
    return result;
}
