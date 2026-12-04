#include <stdio.h>
#include <stdlib.h>
#include <vulkan/vulkan_core.h>

#include "vk_device.h"
#include "util/log.h"
#include "vk_instance.h"

static bool is_device_suitable(DeviceContext*);
static void find_queue_families(DeviceContext*);

bool device_create(DeviceContext* device_context, InstanceContext* instance_context) {
  device_context->physical_device = VK_NULL_HANDLE;
  device_context->logical_device = VK_NULL_HANDLE;

  u32 device_count = 0;
  vkEnumeratePhysicalDevices(instance_context->instance, &device_count, NULL);

  if (device_count == 0) {
    fprintf(stderr, "Failed to find GPUs with Vulkan support!");
    abort();
  }

  VkPhysicalDevice devices[device_count];
  vkEnumeratePhysicalDevices(instance_context->instance, &device_count, devices);

  for (u32 i = 0; i < device_count; i++) {
    device_context->physical_device = devices[i];
    find_queue_families(device_context);
    if (!is_device_suitable(device_context)) {
      device_context->physical_device = VK_NULL_HANDLE;
      continue;
    } 
    break;
  }

  if (device_context->physical_device == VK_NULL_HANDLE) {
    fprintf(stderr, "Failed to find a suitable GPU!");
    abort();
  }

  f32 queue_priority = 1.0;

  VkDeviceQueueCreateInfo device_queue_create_info = {
    .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
    .queueFamilyIndex = device_context->queue_family_indices.graphics_family,
    .queueCount = 1,
    .pQueuePriorities = &queue_priority,
  };

  VkPhysicalDeviceFeatures physical_device_features = {};

  VkDeviceCreateInfo device_create_info = {
    .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
    .pQueueCreateInfos = &device_queue_create_info,
    .queueCreateInfoCount = 1,
    .pEnabledFeatures = &physical_device_features,
    .enabledExtensionCount = 0,
    .enabledLayerCount = instance_context->layer_count,
    .ppEnabledLayerNames = instance_context->layers,
  };

  VK_CHECK(vkCreateDevice(device_context->physical_device, &device_create_info, NULL, &device_context->logical_device));

  vkGetDeviceQueue(device_context->logical_device, device_context->queue_family_indices.graphics_family, 0, &device_context->graphics_queue);

  return true;
}

void device_destroy(DeviceContext *context) {
  if (context->logical_device == VK_NULL_HANDLE) return;
  vkDestroyDevice(context->logical_device, NULL);
  context->logical_device = VK_NULL_HANDLE;
}

static bool is_device_suitable(DeviceContext* context) {

  VkPhysicalDeviceProperties device_properties;
  vkGetPhysicalDeviceProperties(context->physical_device, &device_properties);

  return device_properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU &&
          context->queue_family_indices.has_graphics_family;
}

static void find_queue_families(DeviceContext* context) {
  u32 queue_family_count = 0;
  vkGetPhysicalDeviceQueueFamilyProperties(context->physical_device, &queue_family_count, NULL);
  VkQueueFamilyProperties queue_family_properties[queue_family_count];
  vkGetPhysicalDeviceQueueFamilyProperties(context->physical_device, &queue_family_count, queue_family_properties);

  for (u32 i = 0; i < queue_family_count; i++) {
    if (queue_family_properties[i].queueFlags | VK_QUEUE_GRAPHICS_BIT) {
      context->queue_family_indices.graphics_family = i;
      context->queue_family_indices.has_graphics_family = true;
    }
  }

}
