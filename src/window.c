#include "window.h"

#include <GLFW/glfw3.h>

const char* WIN_TITLE = "Vulkan";
const u32 WIN_WIDTH = 800;
const u32 WIN_HEIGHT = 600;

static void framebuffer_resize_callback(GLFWwindow*, int width, int height);

bool window_create(WindowContext* context) {

  glfwInit();

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

  context->window = glfwCreateWindow(WIN_WIDTH, WIN_HEIGHT, WIN_TITLE, NULL, NULL);

  glfwSetWindowUserPointer(context->window, context);
  glfwGetFramebufferSize(context->window, &context->framebuffer_width, &context->framebuffer_height);
  glfwSetFramebufferSizeCallback(context->window, framebuffer_resize_callback);

  context->framebuffer_resized = false;

  return true;
}

void window_destroy(WindowContext* context) {
  glfwDestroyWindow(context->window);
  glfwTerminate();
}

static void framebuffer_resize_callback(GLFWwindow* window, int width, int height) {
  WindowContext* window_context = glfwGetWindowUserPointer(window);
  window_context->framebuffer_width = width;
  window_context->framebuffer_height = height;
  window_context->framebuffer_resized = true;
}
