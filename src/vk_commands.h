#ifndef GLASS__VK_COMMANDS_H
#define GLASS__VK_COMMANDS_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "vk_device.h"

typedef struct commands_create_info {
  const DeviceContext* device_context;

  const usize max_frames_in_flight;
} CommandsCreateInfo;

typedef struct command_context {
  VkCommandPool command_pool;
  VkCommandBuffer* command_buffers;
  
  CommandsCreateInfo create_info;
} CommandsContext;

bool commands_create(CommandsContext*, const CommandsCreateInfo*);
void commands_destroy(CommandsContext*, const DeviceContext*, const usize max_frames_in_flight);

#endif
