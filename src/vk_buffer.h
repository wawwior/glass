#ifndef GLASS__VK_BUFFER_H
#define GLASS__VK_BUFFER_H

#include "vertex.h"
#include "vk_device.h"
#include <stdbool.h>
#include <vulkan/vulkan_core.h>

typedef struct buffer_create_info {
  const DeviceContext* device_context;

  const usize vertices_count;
  const Vertex* vertices;
} BufferCreateInfo;

typedef struct buffer_context {
  VkBuffer vertex_buffer;
  VkDeviceMemory vertex_buffer_memory;
} BufferContext;

bool buffer_create(BufferContext*, const BufferCreateInfo*);
void buffer_destroy(BufferContext*, const DeviceContext*);

#endif
