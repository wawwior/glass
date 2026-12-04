
#include "window.h"

#include "types.h"
#include <GLFW/glfw3.h>

const char* WIN_TITLE = "Vulkan";
const u32 WIN_WIDTH = 800;
const u32 WIN_HEIGHT = 600;

bool window_create(WindowContext* context) {

  glfwInit();

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

  context->window = glfwCreateWindow(WIN_WIDTH, WIN_HEIGHT, WIN_TITLE, NULL, NULL);

  glfwGetFramebufferSize(context->window, &context->framebuffer_width, &context->framebuffer_height);

  return true;
}

void window_destroy(WindowContext* context) {
  glfwDestroyWindow(context->window);
  glfwTerminate();
}
