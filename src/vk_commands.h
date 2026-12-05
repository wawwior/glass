#ifndef GLASS__VK_COMMANDS_H
#define GLASS__VK_COMMANDS_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "vk_device.h"

typedef struct CommandsContext {
  VkCommandPool command_pool;
  VkCommandBuffer* command_buffers;
} CommandsContext;

bool commands_create(CommandsContext*, const DeviceContext*);
void commands_destroy(CommandsContext*, const DeviceContext*);

#endif
