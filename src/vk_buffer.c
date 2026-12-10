#include "vk_buffer.h"

#include <stdio.h>
#include <string.h>
#include <vulkan/vulkan_core.h>

#include "util/types.h"
#include "vertex.h"
#include "util/log.h"

const usize VERTICE_COUNT = 3;
const Vertex VERTICS[] = {
  {
    .pos = {0.0f, -0.5f},
    .color = {1.0f, 0.0f, 0.0f}
  },
  {
    .pos = {0.5f, 0.5f},
    .color = {0.0f, 1.0f, 0.0f}
  },
  {
    .pos = {-0.5f, 0.5f},
    .color = {0.0f, 0.0f, 1.0f}
  },
};

static u32 find_memory_type(VkPhysicalDevice device, u32 type_mask, VkMemoryPropertyFlags property_flags);

bool buffer_create(BufferContext* context, const BufferCreateInfo* create_info) {

  VkBufferCreateInfo buffer_create_info = {
    .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
    .size = create_info->vertices_count * sizeof(Vertex),
    .usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
    .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
  };

  VK_CHECK(vkCreateBuffer(create_info->device_context->logical_device, &buffer_create_info, NULL, &context->vertex_buffer));

  VkMemoryRequirements memory_requirements;

  vkGetBufferMemoryRequirements(create_info->device_context->logical_device, context->vertex_buffer, &memory_requirements);

  VkMemoryAllocateInfo memory_allocate_info = {
    .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
    .allocationSize = memory_requirements.size,
    .memoryTypeIndex = find_memory_type(create_info->device_context->physical_device, memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT),
  };

  VK_CHECK(vkAllocateMemory(create_info->device_context->logical_device, &memory_allocate_info, NULL, &context->vertex_buffer_memory));
  VK_CHECK(vkBindBufferMemory(create_info->device_context->logical_device, context->vertex_buffer, context->vertex_buffer_memory, 0));

  void* data;

  VK_CHECK(vkMapMemory(create_info->device_context->logical_device, context->vertex_buffer_memory, 0, buffer_create_info.size, 0, &data));

  memcpy(data, create_info->vertices, create_info->vertices_count * sizeof(Vertex));

  vkUnmapMemory(create_info->device_context->logical_device, context->vertex_buffer_memory);

  debugmsg("vk_buffer: created buffer, vertices_count: %d", create_info->vertices_count);
  
  return true;
}

void buffer_destroy(BufferContext* buffer_context, const DeviceContext* device_context) {
  if (buffer_context->vertex_buffer_memory != VK_NULL_HANDLE) {
    vkFreeMemory(device_context->logical_device, buffer_context->vertex_buffer_memory, NULL);
    buffer_context->vertex_buffer_memory = VK_NULL_HANDLE;
  }
  if (buffer_context->vertex_buffer != VK_NULL_HANDLE) {
    vkDestroyBuffer(device_context->logical_device, buffer_context->vertex_buffer, NULL);
    buffer_context->vertex_buffer = VK_NULL_HANDLE;
  }
}

static u32 find_memory_type(VkPhysicalDevice device, u32 type_mask, VkMemoryPropertyFlags property_flags) {

  VkPhysicalDeviceMemoryProperties memory_properties;

  vkGetPhysicalDeviceMemoryProperties(device, &memory_properties);

  for (u32 i = 0; i < memory_properties.memoryTypeCount; i++) {
    if (!(type_mask & (1 << i))) continue;
    if ((memory_properties.memoryTypes[i].propertyFlags & property_flags) != property_flags) continue;
    return i;
  }

  fprintf(stderr, "Failed to find suitable memory type!");
  abort();
}
