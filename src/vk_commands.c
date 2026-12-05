#include "vk_commands.h"

#include <vulkan/vulkan_core.h>

#include "vk_device.h"
#include "util/log.h"

bool commands_create(CommandContext* command_context, const DeviceContext* device_context) {

  VkCommandPoolCreateInfo command_pool_create_info = {
    .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
    .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
    .queueFamilyIndex = device_context->queue_family_indices.graphics_family,
  };

  VK_CHECK(vkCreateCommandPool(device_context->logical_device, &command_pool_create_info, NULL, &command_context->command_pool));

  VkCommandBufferAllocateInfo command_buffer_allocate_info = {
    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
    .commandPool = command_context->command_pool,
    .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
    .commandBufferCount = 1,
  };

  VK_CHECK(vkAllocateCommandBuffers(device_context->logical_device, &command_buffer_allocate_info, &command_context->command_buffer));
  
  return true;
}

void commands_destroy(CommandContext* command_context, const DeviceContext* device_context) {
  if (command_context->command_pool != VK_NULL_HANDLE) {
    vkDestroyCommandPool(device_context->logical_device, command_context->command_pool, NULL);
    command_context->command_pool = VK_NULL_HANDLE;
  }
}
