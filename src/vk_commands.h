#ifndef GLASS__VK_COMMANDS_H
#define GLASS__VK_COMMANDS_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "vk_device.h"

typedef struct CommandContext {
  VkCommandPool command_pool;
  VkCommandBuffer command_buffer;
} CommandContext;

bool commands_create(CommandContext*, const DeviceContext*);
void commands_destroy(CommandContext*, const DeviceContext*);

#endif
