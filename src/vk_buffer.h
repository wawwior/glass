#ifndef GLASS__VK_BUFFER_H
#define GLASS__VK_BUFFER_H

#include "vk_device.h"
#include <stdbool.h>
#include <vulkan/vulkan_core.h>

typedef struct buffer_context_t {
  VkBuffer vertex_buffer;
  VkDeviceMemory vertex_buffer_memory;
} BufferContext;

bool buffer_create(BufferContext*, const DeviceContext*);
void buffer_destroy(BufferContext*, const DeviceContext*);

#endif
