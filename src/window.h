#ifndef GLASS__GLFW_H
#define GLASS__GLFW_H

#include <GLFW/glfw3.h>
#include <stdbool.h>

#include "util/types.h"

typedef struct WindowContext {
  GLFWwindow* window;
  i32 framebuffer_width;
  i32 framebuffer_height;
} WindowContext;

bool window_create(WindowContext*);
void window_destroy(WindowContext*);

#endif
