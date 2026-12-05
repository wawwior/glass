#include <stdint.h>
#include <vulkan/vulkan_core.h>

#include "vk_swapchain.h"
#include "math.h"
#include "util/log.h"

static VkSurfaceFormatKHR choose_surface_format(const VkSurfaceFormatKHR* surface_formats, u32 surface_format_count);
static VkPresentModeKHR choose_present_mode(const VkPresentModeKHR* present_modes, u32 present_mode_count);
static VkExtent2D choose_extent(VkSurfaceCapabilitiesKHR surface_capabilities, const WindowContext* window_context);

bool swapchain_create(SwapchainContext* swapchain_context, const DeviceContext* device_context, const SurfaceContext* surface_context, const WindowContext* window_context)  {

  VkSurfaceCapabilitiesKHR surface_capabilities;
  vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device_context->physical_device, surface_context->surface, &surface_capabilities);

  u32 surface_format_count;
  vkGetPhysicalDeviceSurfaceFormatsKHR(device_context->physical_device, surface_context->surface, &surface_format_count, NULL);
  VkSurfaceFormatKHR surface_formats[surface_format_count];
  vkGetPhysicalDeviceSurfaceFormatsKHR(device_context->physical_device, surface_context->surface, &surface_format_count, surface_formats);
  swapchain_context->surface_format = choose_surface_format(surface_formats, surface_format_count);

  u32 present_mode_count;
  vkGetPhysicalDeviceSurfacePresentModesKHR(device_context->physical_device, surface_context->surface, &present_mode_count, NULL);
  VkPresentModeKHR present_modes[present_mode_count];
  vkGetPhysicalDeviceSurfacePresentModesKHR(device_context->physical_device, surface_context->surface, &present_mode_count, present_modes);
  VkPresentModeKHR present_mode = choose_present_mode(present_modes, present_mode_count);

  swapchain_context->extent = choose_extent(surface_capabilities, window_context);

  u32 image_count = surface_capabilities.minImageCount + 1;

  if (surface_capabilities.maxImageCount > 0 && image_count > surface_capabilities.maxImageCount) image_count = surface_capabilities.maxImageCount;

  VkSwapchainCreateInfoKHR swapchain_create_info = {
    .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
    .surface = surface_context->surface,
    .minImageCount = image_count,
    .imageFormat = swapchain_context->surface_format.format,
    .imageColorSpace = swapchain_context->surface_format.colorSpace,
    .imageExtent = swapchain_context->extent,
    .imageArrayLayers = 1,
    .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
    .preTransform = surface_capabilities.currentTransform,
    .compositeAlpha = VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR,
    .presentMode = present_mode,
    .clipped = VK_TRUE,
    .oldSwapchain = VK_NULL_HANDLE,
  };

  if (device_context->queue_family_indices.graphics_family != device_context->queue_family_indices.present_family) {
    swapchain_create_info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
    swapchain_create_info.queueFamilyIndexCount = 2;
    swapchain_create_info.pQueueFamilyIndices = (u32[]) { device_context->queue_family_indices.graphics_family, device_context->queue_family_indices.present_family };
  } else {
    swapchain_create_info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
  }

  VK_CHECK(vkCreateSwapchainKHR(device_context->logical_device, &swapchain_create_info, NULL, &swapchain_context->swapchain));

  vkGetSwapchainImagesKHR(device_context->logical_device, swapchain_context->swapchain, &image_count, NULL);
  swapchain_context->images = malloc(image_count * sizeof(VkImage));
  vkGetSwapchainImagesKHR(device_context->logical_device, swapchain_context->swapchain, &image_count, swapchain_context->images);

  return true;
}

void swapchain_destroy(SwapchainContext* swapchain_context, const DeviceContext* device_context) {
  if (swapchain_context->swapchain == VK_NULL_HANDLE) return;
  vkDestroySwapchainKHR(device_context->logical_device, swapchain_context->swapchain, NULL);
  swapchain_context->swapchain = VK_NULL_HANDLE;
}

static VkSurfaceFormatKHR choose_surface_format(const VkSurfaceFormatKHR* surface_formats, u32 surface_format_count) {
  for (u32 i = 0; i < surface_format_count; i++) {
    if (surface_formats[i].format == VK_FORMAT_B8G8R8A8_SRGB && surface_formats[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) return surface_formats[i];
  }
  return surface_formats[0];
}

static VkPresentModeKHR choose_present_mode(const VkPresentModeKHR* present_modes, u32 present_mode_count) {
  for (u32 i = 0; i < present_mode_count; i++) {
    if (present_modes[i] == VK_PRESENT_MODE_MAILBOX_KHR) return present_modes[i];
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
