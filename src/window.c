#include "window.h"
#include "util/log.h"

#include <GLFW/glfw3.h>

static void framebuffer_resize_callback(GLFWwindow*, int width, int height);

bool window_create(WindowContext* context, const WindowCreateInfo* create_info) {

  logmsg("window: creating window \"%s\", width: %d, height: %d, resizable: %s", create_info->title, create_info->width, create_info->height, create_info->resizable ? "true" : "false");

  glfwInit();

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, create_info->resizable);

  context->window = glfwCreateWindow(create_info->width, create_info->height, create_info->title, NULL, NULL);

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
