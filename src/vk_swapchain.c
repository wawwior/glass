#include <stdint.h>
#include <stdlib.h>
#include <vulkan/vulkan_core.h>

#include "vk_swapchain.h"
#include "util/math.h"
#include "util/log.h"

static VkSurfaceFormatKHR choose_surface_format(const VkSurfaceFormatKHR* surface_formats, u32 surface_format_count);
static VkPresentModeKHR choose_present_mode(const VkPresentModeKHR* present_modes, const VkPresentModeKHR prefered, u32 present_mode_count);
static VkExtent2D choose_extent(VkSurfaceCapabilitiesKHR surface_capabilities, const WindowContext* window_context);

bool swapchain_create(SwapchainContext* swapchain_context, const SwapchainCreateInfo* create_info)  {

  VkSurfaceCapabilitiesKHR surface_capabilities;
  vkGetPhysicalDeviceSurfaceCapabilitiesKHR(create_info->device_context->physical_device, create_info->surface_context->surface, &surface_capabilities);

  u32 surface_format_count;
  vkGetPhysicalDeviceSurfaceFormatsKHR(create_info->device_context->physical_device, create_info->surface_context->surface, &surface_format_count, NULL);
  VkSurfaceFormatKHR surface_formats[surface_format_count];
  vkGetPhysicalDeviceSurfaceFormatsKHR(create_info->device_context->physical_device, create_info->surface_context->surface, &surface_format_count, surface_formats);
  swapchain_context->surface_format = choose_surface_format(surface_formats, surface_format_count);

  u32 present_mode_count;
  vkGetPhysicalDeviceSurfacePresentModesKHR(create_info->device_context->physical_device, create_info->surface_context->surface, &present_mode_count, NULL);
  VkPresentModeKHR present_modes[present_mode_count];
  vkGetPhysicalDeviceSurfacePresentModesKHR(create_info->device_context->physical_device, create_info->surface_context->surface, &present_mode_count, present_modes);
  VkPresentModeKHR present_mode = choose_present_mode(present_modes, create_info->prefered_present_mode, present_mode_count);

  swapchain_context->extent = choose_extent(surface_capabilities, create_info->window_context);

  swapchain_context->image_count = surface_capabilities.minImageCount + 1;

  if (surface_capabilities.maxImageCount > 0 && swapchain_context->image_count > surface_capabilities.maxImageCount) swapchain_context->image_count = surface_capabilities.maxImageCount;

  VkSwapchainCreateInfoKHR swapchain_create_info = {
    .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
    .surface = create_info->surface_context->surface,
    .minImageCount = swapchain_context->image_count,
    .imageFormat = swapchain_context->surface_format.format,
    .imageColorSpace = swapchain_context->surface_format.colorSpace,
    .imageExtent = swapchain_context->extent,
    .imageArrayLayers = 1,
    .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
    .preTransform = surface_capabilities.currentTransform,
    .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
    .presentMode = present_mode,
    .clipped = VK_TRUE,
    .oldSwapchain = VK_NULL_HANDLE,
  };

  if (create_info->device_context->queue_family_indices.graphics_family != create_info->device_context->queue_family_indices.present_family) {
    swapchain_create_info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
    swapchain_create_info.queueFamilyIndexCount = 2;
    swapchain_create_info.pQueueFamilyIndices = (u32[]) { create_info->device_context->queue_family_indices.graphics_family, create_info->device_context->queue_family_indices.present_family };
  } else {
    swapchain_create_info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
  }

  VK_CHECK(vkCreateSwapchainKHR(create_info->device_context->logical_device, &swapchain_create_info, NULL, &swapchain_context->swapchain));

  vkGetSwapchainImagesKHR(create_info->device_context->logical_device, swapchain_context->swapchain, &swapchain_context->image_count, NULL);
  MALLOC_CHECK(swapchain_context->images = calloc(swapchain_context->image_count, sizeof(VkImage)));
  vkGetSwapchainImagesKHR(create_info->device_context->logical_device, swapchain_context->swapchain, &swapchain_context->image_count, swapchain_context->images);

  MALLOC_CHECK(swapchain_context->image_views = calloc(swapchain_context->image_count, sizeof(VkImageView)));

  for (u32 i = 0; i < swapchain_context->image_count; i++) {

    VkImageViewCreateInfo image_view_create_info = {
      .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
      .image = swapchain_context->images[i],
      .viewType = VK_IMAGE_VIEW_TYPE_2D,
      .format = swapchain_context->surface_format.format,
      .components = {
        .r = VK_COMPONENT_SWIZZLE_IDENTITY,
        .g = VK_COMPONENT_SWIZZLE_IDENTITY,
        .b = VK_COMPONENT_SWIZZLE_IDENTITY,
        .a = VK_COMPONENT_SWIZZLE_IDENTITY,
      },
      .subresourceRange = {
        .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
        .baseMipLevel = 0,
        .levelCount = 1,
        .baseArrayLayer = 0,
        .layerCount = 1,
      },
    };

    VK_CHECK(vkCreateImageView(create_info->device_context->logical_device, &image_view_create_info, NULL, &swapchain_context->image_views[i]));
    
  }

  VkSemaphoreCreateInfo semaphore_create_info = {
    .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
  };

  MALLOC_CHECK(swapchain_context->render_finished_semaphores = calloc(swapchain_context->image_count, sizeof(VkSemaphore)));
  for (u32 i = 0; i < swapchain_context->image_count; i++) VK_CHECK(vkCreateSemaphore(create_info->device_context->logical_device, &semaphore_create_info, NULL, &swapchain_context->render_finished_semaphores[i]));

  debugmsg("vk_swapchain: created swapchain, prefered_present_mode: %d, present_mode: %d, image_count: %d", create_info->prefered_present_mode, present_mode, swapchain_context->image_count);

  return true;
}

void swapchain_destroy(SwapchainContext* swapchain_context, const DeviceContext* device_context) {

  if (swapchain_context->render_finished_semaphores != NULL) {
    for (u32 i = 0; i < swapchain_context->image_count; i++) {
      if (swapchain_context->render_finished_semaphores[i] == VK_NULL_HANDLE) continue;
      vkDestroySemaphore(device_context->logical_device, swapchain_context->render_finished_semaphores[i], NULL);
    }
    free(swapchain_context->render_finished_semaphores);
    swapchain_context->render_finished_semaphores = NULL;
  }

  if (swapchain_context->image_views != NULL) {
    for (u32 i = 0; i < swapchain_context->image_count; i++) vkDestroyImageView(device_context->logical_device, swapchain_context->image_views[i], NULL);
    free(swapchain_context->image_views);
    swapchain_context->image_views = NULL;
  }

  if (swapchain_context->images != NULL) {
    free(swapchain_context->images);
    swapchain_context->images = NULL;
  }

  if (swapchain_context->swapchain != VK_NULL_HANDLE) {
    vkDestroySwapchainKHR(device_context->logical_device, swapchain_context->swapchain, NULL);
    swapchain_context->swapchain = VK_NULL_HANDLE;
  }

  swapchain_context->image_count = 0;

}

static VkSurfaceFormatKHR choose_surface_format(const VkSurfaceFormatKHR* surface_formats, u32 surface_format_count) {
  for (u32 i = 0; i < surface_format_count; i++) {
    if (surface_formats[i].format == VK_FORMAT_B8G8R8A8_SRGB && surface_formats[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) return surface_formats[i];
  }
  return surface_formats[0];
}

static VkPresentModeKHR choose_present_mode(const VkPresentModeKHR* present_modes, const VkPresentModeKHR preferred, u32 present_mode_count) {
  for (u32 i = 0; i < present_mode_count; i++) {
    if (present_modes[i] == preferred) return present_modes[i];
  }
  return VK_PRESENT_MODE_FIFO_KHR;
}

static VkExtent2D choose_extent(VkSurfaceCapabilitiesKHR surface_capabilities, const WindowContext* window_context) {

  if (surface_capabilities.currentExtent.width != UINT32_MAX) return surface_capabilities.currentExtent;

  return (VkExtent2D) {
    .width = clamp_u32(window_context->framebuffer_width, surface_capabilities.minImageExtent.width, surface_capabilities.maxImageExtent.width),
    .height = clamp_u32(window_context->framebuffer_height, surface_capabilities.minImageExtent.height, surface_capabilities.maxImageExtent.height),
  };
}
