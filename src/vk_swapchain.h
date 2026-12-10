#ifndef GLASS__VK_SWAPCHAIN_H
#define GLASS__VK_SWAPCHAIN_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>
#include "vk_device.h"
#include "vk_surface.h"
#include "window.h"

typedef struct swapchain_create_info {
  const DeviceContext* device_context;
  const SurfaceContext* surface_context;
  const WindowContext* window_context;

  const VkPresentModeKHR preferred_present_mode;
} SwapchainCreateInfo;

typedef struct SwapchainContext {
  VkSwapchainKHR swapchain;

  VkSurfaceFormatKHR surface_format;
  VkExtent2D extent;

  u32 image_count;
  VkImage *images;
  VkImageView *image_views;

  VkSemaphore* render_finished_semaphores;
} SwapchainContext;

bool swapchain_create(SwapchainContext*, const SwapchainCreateInfo*);
void swapchain_destroy(SwapchainContext*, const DeviceContext*);

#endif
