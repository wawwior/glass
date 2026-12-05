
#include "vk_surface.h"
#include "util/log.h"
#include <GLFW/glfw3.h>
#include <vulkan/vulkan_core.h>

bool surface_create(SurfaceContext* surface_context, const WindowContext* window_context, const InstanceContext* instance_context) {
  VK_CHECK(glfwCreateWindowSurface(instance_context->instance, window_context->window, NULL, &surface_context->surface));
  return true;
}

void surface_destroy(SurfaceContext* surface_context, const InstanceContext* instance_context) {
  if (surface_context->surface == VK_NULL_HANDLE) return;
  vkDestroySurfaceKHR(instance_context->instance, surface_context->surface, NULL);
  surface_context->surface = VK_NULL_HANDLE;
}
