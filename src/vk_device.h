#ifndef GLASS__VK_DEVICE_H
#define GLASS__VK_DEVICE_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "types.h"
#include "vk_instance.h"
#include "vk_surface.h"

typedef struct QueueFamilyIndices {
  u32 graphics_family;
  bool has_graphics_family;
  u32 present_family;
  bool has_present_family;
} QueueFamilyIndices;

typedef struct DeviceContext {
  VkPhysicalDevice physical_device;
  VkDevice logical_device;
  QueueFamilyIndices queue_family_indices;
  VkQueue graphics_queue;
  VkQueue present_queue;
} DeviceContext;

bool device_create(DeviceContext* device_context, InstanceContext* instance_context, SurfaceContext* surface_context);
void device_destroy(DeviceContext* device_context);

#endif
