#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


char color = 'r'; // 'r' or 'g' or 'b';

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
  if(key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
    switch(color) {
      case 'r': color = 'g'; break;
      case 'g': color = 'b'; break;
      case 'b': color = 'r'; break;
    }
  }
}

int main() {
  if(!glfwInit()) {
    fprintf(stderr, "failed to initialize GLFW\n");
    glfwTerminate();
    return EXIT_FAILURE;
  }
  
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);
  GLFWwindow* window = glfwCreateWindow(1280, 720, "blinking screen", NULL, NULL);

  if(!window) {
    fprintf(stderr, "failed to create window\n");
    glfwTerminate();
    return EXIT_FAILURE;
  }

  glfwMakeContextCurrent(window);
  gladLoadGLLoader((GLADloadproc) glfwGetProcAddress);

  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

  double currentFrameTime = glfwGetTime();
  double lastFrameTime = currentFrameTime;
  double deltaTime;

  float angle = 0;
  float speedConst = 100;

  glfwSetKeyCallback(window, key_callback);

  while(!glfwWindowShouldClose(window)) {
    glfwPollEvents();

    glClear(GL_COLOR_BUFFER_BIT);
    
    currentFrameTime = glfwGetTime();
    deltaTime = currentFrameTime - lastFrameTime;

    angle = (angle + (1 * deltaTime * speedConst));
    if(angle > 360) angle = 0;

    float intensity = (1 + sin(angle * M_PI / 180)) / 2;

    switch(color) {
      case 'r':
        glClearColor(intensity, 0.0f, 0.0f, 0.0f);
        break;
      case 'g':
        glClearColor(0.0f, intensity, 0.0f, 0.0f);
        break;
      case 'b':
        glClearColor(0.0f, 0.0f, intensity, 0.0f);
        break;
    }

    lastFrameTime = currentFrameTime;

    glfwSwapBuffers(window);
  }

  return 0;
}
