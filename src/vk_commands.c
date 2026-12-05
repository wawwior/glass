#include "vk_commands.h"

#include <vulkan/vulkan_core.h>

#include "vk_device.h"
#include "util/log.h"
#include "vk_swapchain.h"

bool commands_create(CommandContext* command_context, const DeviceContext* device_context, const SwapchainContext* swapchain_context) {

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

  VkSemaphoreCreateInfo semaphore_create_info = {
    .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
  };

  VkFenceCreateInfo fence_create_info = {
    .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
    .flags = VK_FENCE_CREATE_SIGNALED_BIT,
  };

  VK_CHECK(vkCreateSemaphore(device_context->logical_device, &semaphore_create_info, NULL, &command_context->image_available_semaphore));
  VK_CHECK(vkCreateFence(device_context->logical_device, &fence_create_info, NULL, &command_context->in_flight_fence));

  MALLOC_CHECK(command_context->render_finished_semaphores = calloc(swapchain_context->image_count, sizeof(VkSemaphore)));
  for (u32 i = 0; i < swapchain_context->image_count; i++) VK_CHECK(vkCreateSemaphore(device_context->logical_device, &semaphore_create_info, NULL, &command_context->render_finished_semaphores[i]));
  
  return true;
}

void commands_destroy(CommandContext* command_context, const DeviceContext* device_context, const SwapchainContext* swapchain_context) {
  if (command_context->render_finished_semaphores != NULL) {
    for (u32 i = 0; i < swapchain_context->image_count; i++) {
      if (command_context->render_finished_semaphores[i] == VK_NULL_HANDLE) continue;
      vkDestroySemaphore(device_context->logical_device, command_context->render_finished_semaphores[i], NULL);
    }
    free(command_context->render_finished_semaphores);
    command_context->render_finished_semaphores = NULL;
  }
  if (command_context->in_flight_fence != VK_NULL_HANDLE) {
    vkDestroyFence(device_context->logical_device, command_context->in_flight_fence, NULL);
    command_context->in_flight_fence = VK_NULL_HANDLE;
  }
  if (command_context->image_available_semaphore != VK_NULL_HANDLE) {
    vkDestroySemaphore(device_context->logical_device, command_context->image_available_semaphore, NULL);
    command_context->image_available_semaphore = VK_NULL_HANDLE;
  }
  if (command_context->command_pool != VK_NULL_HANDLE) {
    vkDestroyCommandPool(device_context->logical_device, command_context->command_pool, NULL);
    command_context->command_pool = VK_NULL_HANDLE;
  }
}
