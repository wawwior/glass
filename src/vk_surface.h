#ifndef GLASS__VK_SURFACE_H
#define GLASS__VK_SURFACE_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "window.h"
#include "vk_instance.h"

typedef struct surface_create_info {
  const WindowContext* window_context;
  const InstanceContext* instance_context; 
} SurfaceCreateInfo;

typedef struct SurfaceContext {
  VkSurfaceKHR surface;
} SurfaceContext;

bool surface_create(SurfaceContext*, const SurfaceCreateInfo*);
void surface_destroy(SurfaceContext*, const InstanceContext*);

#endif
