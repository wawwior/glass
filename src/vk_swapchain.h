#ifndef GLASS__VK_SWAPCHAIN_H
#define GLASS__VK_SWAPCHAIN_H

#include "vk_device.h"
#include <stdbool.h>
#include <vulkan/vulkan_core.h>

typedef struct SwapchainContext {
  VkSwapchainKHR swapchain;
  VkImage *images;
  VkSurfaceFormatKHR surface_format;
  VkExtent2D extent;
} SwapchainContext;

bool swapchain_create(SwapchainContext*, DeviceContext*, SurfaceContext*, WindowContext*);
void swapchain_destroy(SwapchainContext*, DeviceContext*);

#endif
