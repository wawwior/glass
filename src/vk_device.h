#ifndef GLASS__VK_DEVICE_H
#define GLASS__VK_DEVICE_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "vk_instance.h"
#include "vk_surface.h"
#include "util/types.h"

typedef struct queue_family_indices {
  u32 graphics_family;
  bool has_graphics_family;
  u32 present_family;
  bool has_present_family;
} QueueFamilyIndices;

typedef struct device_create_info {
  const InstanceContext* instance_context;
  const SurfaceContext* surface_context;
} DeviceCreateInfo;

typedef struct device_context {
  VkPhysicalDevice physical_device;
  VkDevice logical_device;
  QueueFamilyIndices queue_family_indices;
  VkQueue graphics_queue;
  VkQueue present_queue;
} DeviceContext;

bool device_create(DeviceContext*, const DeviceCreateInfo*);
void device_destroy(DeviceContext*);

#endif
