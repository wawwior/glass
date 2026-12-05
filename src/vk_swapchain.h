#ifndef GLASS__VK_SWAPCHAIN_H
#define GLASS__VK_SWAPCHAIN_H

#include "vk_device.h"
#include <stdbool.h>
#include <vulkan/vulkan_core.h>

typedef struct SwapchainContext {
  VkSwapchainKHR swapchain;

  VkSurfaceFormatKHR surface_format;
  VkExtent2D extent;

  u32 image_count;
  VkImage *images;
  VkImageView *image_views;
} SwapchainContext;

bool swapchain_create(SwapchainContext*, const DeviceContext*, const SurfaceContext*, const WindowContext*);
void swapchain_destroy(SwapchainContext*, const DeviceContext*);

#endif
