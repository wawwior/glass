#ifndef GLASS__VK_SURFACE_H
#define GLASS__VK_SURFACE_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "window.h"
#include "vk_instance.h"

typedef struct SurfaceContext {
  VkSurfaceKHR surface;
} SurfaceContext;

bool surface_create(SurfaceContext*, const WindowContext*, const InstanceContext*);
void surface_destroy(SurfaceContext*, const InstanceContext*);

#endif
