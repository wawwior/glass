#include <stdio.h>
#include <stdlib.h>
#include <vulkan/vulkan_core.h>

#include "vk_device.h"
#include "vk_instance.h"
#include "vk_support.h"
#include "vk_surface.h"
#include "util/types.h"
#include "util/log.h"

const usize DEVICE_EXTENSION_COUNT = 1;
cstr DEVICE_EXTENSIONS[] = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };

static bool is_device_suitable(DeviceContext*, const SurfaceContext*);
static void find_queue_families(DeviceContext*, const SurfaceContext*);
static VkDeviceQueueCreateInfo build_device_queue_create_info(u32 family_index, const f32* priority);

bool device_create(DeviceContext* device_context, const DeviceCreateInfo* create_info) {

  debugmsg("vk_device: initializing device");
  
  device_context->physical_device = VK_NULL_HANDLE;
  device_context->logical_device = VK_NULL_HANDLE;

  u32 device_count = 0;
  vkEnumeratePhysicalDevices(create_info->instance_context->instance, &device_count, NULL);

  if (device_count == 0) {
    errormsg("vk_device: failed to find gpu with vulkan support!");
    abort();
  }

  VkPhysicalDevice devices[device_count];
  vkEnumeratePhysicalDevices(create_info->instance_context->instance, &device_count, devices);

  tracemsg("vk_device: scanning for suitable device:");
  for (u32 i = 0; i < device_count; i++) {
    device_context->physical_device = devices[i];
    find_queue_families(device_context, create_info->surface_context);
    if (!is_device_suitable(device_context, create_info->surface_context)) {
      device_context->physical_device = VK_NULL_HANDLE;
      continue;
    } 
    VkPhysicalDeviceProperties properties;
    vkGetPhysicalDeviceProperties(devices[i], &properties);
    logmsg("vk_device: found suitable device: %s, driver: %d", properties.deviceName, VK_VERSION_MAJOR(properties.driverVersion));
    break;
  }

  if (device_context->physical_device == VK_NULL_HANDLE) {
    errormsg("vk_device: failed to find a suitable gpu");
    abort();
  }

  f32 queue_priority = 1.0;

  u32 family_count = device_context->queue_family_indices.graphics_family == device_context->queue_family_indices.present_family ? 1 : 2;

  VkDeviceQueueCreateInfo device_queue_create_infos[family_count];

  device_queue_create_infos[0] = build_device_queue_create_info(device_context->queue_family_indices.graphics_family, &queue_priority);

  if (family_count == 2) {
    device_queue_create_infos[1] = build_device_queue_create_info(device_context->queue_family_indices.present_family, &queue_priority);
  };

  VkPhysicalDeviceExtendedDynamicStateFeaturesEXT features_dynamic_state = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_FEATURES_EXT,
    .extendedDynamicState = VK_TRUE,
  };
  VkPhysicalDeviceVulkan13Features features_vulkan_1_3 = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
    .pNext = &features_dynamic_state,
    .synchronization2 = VK_TRUE,
    .dynamicRendering = VK_TRUE,
  };
  VkPhysicalDeviceVulkan11Features features_vulkan_1_1 = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES,
    .pNext = &features_vulkan_1_3,
    .shaderDrawParameters = VK_TRUE,
  };
  VkPhysicalDeviceFeatures2 feature_chain = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
    .pNext = &features_vulkan_1_1,
  };

  VkDeviceCreateInfo device_create_info = {
    .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
    .pQueueCreateInfos = device_queue_create_infos,
    .queueCreateInfoCount = family_count,
    .pEnabledFeatures = NULL,
    .enabledExtensionCount = DEVICE_EXTENSION_COUNT,
    .ppEnabledExtensionNames = DEVICE_EXTENSIONS,
    .pNext = &feature_chain
  };

  VK_CHECK(vkCreateDevice(device_context->physical_device, &device_create_info, NULL, &device_context->logical_device));

  vkGetDeviceQueue(device_context->logical_device, device_context->queue_family_indices.graphics_family, 0, &device_context->graphics_queue);
  vkGetDeviceQueue(device_context->logical_device, device_context->queue_family_indices.present_family, 0, &device_context->present_queue);

  return true;
}

void device_destroy(DeviceContext *context) {
  if (context->logical_device == VK_NULL_HANDLE) return;
  vkDestroyDevice(context->logical_device, NULL);
  context->logical_device = VK_NULL_HANDLE;
}

static VkDeviceQueueCreateInfo build_device_queue_create_info(u32 family_index, const f32* priority) {
  return (VkDeviceQueueCreateInfo) {
    .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
    .queueFamilyIndex = family_index,
    .queueCount = 1,
    .pQueuePriorities = priority,
  };
}

static bool is_device_suitable(DeviceContext* device_context, const SurfaceContext* surface_context) {

  VkPhysicalDeviceProperties device_properties;
  vkGetPhysicalDeviceProperties(device_context->physical_device, &device_properties);

  tracemsg("\t%s", device_properties.deviceName);

  u32 surface_format_count;
  vkGetPhysicalDeviceSurfaceFormatsKHR(device_context->physical_device, surface_context->surface, &surface_format_count, NULL);

  u32 present_mode_count;
  vkGetPhysicalDeviceSurfacePresentModesKHR(device_context->physical_device, surface_context->surface, &present_mode_count, NULL);

  VkPhysicalDeviceExtendedDynamicStateFeaturesEXT features_dynamic_state = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_FEATURES_EXT,
  };
  VkPhysicalDeviceVulkan13Features features_vulkan_1_3 = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
    .pNext = &features_dynamic_state,
  };
  VkPhysicalDeviceVulkan11Features features_vulkan_1_1 = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES,
    .pNext = &features_vulkan_1_3,
  };
  VkPhysicalDeviceFeatures2 feature_chain = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
    .pNext = &features_vulkan_1_1,
  };
  vkGetPhysicalDeviceFeatures2(device_context->physical_device, &feature_chain);

  return device_properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU
         && device_context->queue_family_indices.has_graphics_family
         && device_context->queue_family_indices.has_present_family
         && vk_has_device_extensions(device_context->physical_device, DEVICE_EXTENSIONS, DEVICE_EXTENSION_COUNT)
         && surface_format_count != 0
         && present_mode_count != 0
         && features_vulkan_1_1.shaderDrawParameters
         && features_vulkan_1_3.synchronization2
         && features_vulkan_1_3.dynamicRendering
         && features_dynamic_state.extendedDynamicState;
}

static void find_queue_families(DeviceContext* device_context, const SurfaceContext* surface_context) {
  u32 queue_family_count = 0;
  vkGetPhysicalDeviceQueueFamilyProperties(device_context->physical_device, &queue_family_count, NULL);
  VkQueueFamilyProperties queue_family_properties[queue_family_count];
  vkGetPhysicalDeviceQueueFamilyProperties(device_context->physical_device, &queue_family_count, queue_family_properties);

  for (u32 i = 0; i < queue_family_count; i++) {
    VkBool32 present_support = false;
    if (queue_family_properties[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
      device_context->queue_family_indices.graphics_family = i;
      device_context->queue_family_indices.has_graphics_family = true;
    }
    vkGetPhysicalDeviceSurfaceSupportKHR(device_context->physical_device, i, surface_context->surface, &present_support);
    if (present_support) {
      device_context->queue_family_indices.present_family = i;
      device_context->queue_family_indices.has_present_family = true;
    }
  }

}
