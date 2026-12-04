#ifndef GLASS__VK_SURFACE_H
#define GLASS__VK_SURFACE_H

#include "vk_instance.h"
#include "window.h"
#include <stdbool.h>
#include <vulkan/vulkan_core.h>

typedef struct SurfaceContext {
  VkSurfaceKHR surface;
} SurfaceContext;

bool surface_create(SurfaceContext*, WindowContext*, InstanceContext*);
void surface_destroy(SurfaceContext*, InstanceContext*);

#endif
