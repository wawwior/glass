#ifndef GLASS__GLFW_H
#define GLASS__GLFW_H

#include <GLFW/glfw3.h>
#include <stdbool.h>

typedef struct WindowContext {
  GLFWwindow* window;
} WindowContext;

bool window_create(WindowContext*);
void window_destroy(WindowContext*);

#endif
