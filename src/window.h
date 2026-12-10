#ifndef GLASS__GLFW_H
#define GLASS__GLFW_H

#include <GLFW/glfw3.h>
#include <stdbool.h>

#include "util/types.h"

typedef struct window_create_info {
  const str title;
  const u32 width;
  const u32 height;
  const bool resizable;
} WindowCreateInfo;

typedef struct window_context {
  GLFWwindow* window;
  i32 framebuffer_width;
  i32 framebuffer_height;
  bool framebuffer_resized;
} WindowContext;

bool window_create(WindowContext*, const WindowCreateInfo*);
void window_destroy(WindowContext*);

#endif
