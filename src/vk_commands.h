#ifndef GLASS__VK_COMMANDS_H
#define GLASS__VK_COMMANDS_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "vk_device.h"
#include "vk_swapchain.h"

typedef struct CommandContext {
  VkCommandPool command_pool;
  VkCommandBuffer command_buffer;

  VkSemaphore image_available_semaphore;
  VkSemaphore* render_finished_semaphores;
  VkFence in_flight_fence;
} CommandContext;

bool commands_create(CommandContext*, const DeviceContext*, const SwapchainContext*);
void commands_destroy(CommandContext*, const DeviceContext*, const SwapchainContext*);

#endif
