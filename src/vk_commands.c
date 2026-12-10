#include "vk_commands.h"

#include <vulkan/vulkan_core.h>

#include "vk_device.h"
#include "util/log.h"

bool commands_create(CommandsContext* commands_context, const CommandsCreateInfo* create_info) {

  debugmsg("vk_commands: setting up commands, max_frames_in_flight: %d", create_info->max_frames_in_flight);

  VkCommandPoolCreateInfo command_pool_create_info = {
    .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
    .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
    .queueFamilyIndex = create_info->device_context->queue_family_indices.graphics_family,
  };

  VK_CHECK(vkCreateCommandPool(create_info->device_context->logical_device, &command_pool_create_info, NULL, &commands_context->command_pool));

  VkCommandBufferAllocateInfo command_buffer_allocate_info = {
    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
    .commandPool = commands_context->command_pool,
    .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
    .commandBufferCount = create_info->max_frames_in_flight,
  };

  MALLOC_CHECK(commands_context->command_buffers = calloc(create_info->max_frames_in_flight, sizeof(VkCommandBuffer)));
  VK_CHECK(vkAllocateCommandBuffers(create_info->device_context->logical_device, &command_buffer_allocate_info, commands_context->command_buffers));

  return true;
}

void commands_destroy(CommandsContext* command_context, const DeviceContext* device_context, const usize max_frames_in_flight) {
  if (command_context->command_buffers != NULL) {
    vkFreeCommandBuffers(device_context->logical_device, command_context->command_pool, max_frames_in_flight, command_context->command_buffers);
    free(command_context->command_buffers);
    command_context->command_buffers = NULL;
  }
  if (command_context->command_pool != VK_NULL_HANDLE) {
    vkDestroyCommandPool(device_context->logical_device, command_context->command_pool, NULL);
    command_context->command_pool = VK_NULL_HANDLE;
  }
}
