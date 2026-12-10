#include <stdio.h>
#include <string.h>
#include <vulkan/vulkan_core.h>

#include "vk_support.h"
#include "util/log.h"

typedef struct { char name[VK_MAX_EXTENSION_NAME_SIZE]; } VkName;

static bool all_present(cstr kind, cstr const *required, u32 required_count, const VkName *available, u32 available_count) {

  if (required_count > available_count) {
    return false;
  }
  
  bool ok = true;

  for (u32 i = 0; i < required_count; i++) {
    bool found = false;
    for (u32 j = 0; j < available_count; j++) {
      if (strcmp(required[i], (cstr) &available[j])) continue;
      tracemsg("\t%s (found)", required[i]);
      found = true;
      break;
    }
    if (!found) {
      tracemsg("\t%s (missing)", required[i]);
      errormsg("missing %s: %s\n", kind, required[i]);
      ok = false;
    }
  }

  return ok;
}

bool vk_has_instance_layers(cstr const *names, u32 count) {

  u32 layer_count = 0;
  vkEnumerateInstanceLayerProperties(&layer_count, NULL);
  VkLayerProperties layer_properties[layer_count];
  vkEnumerateInstanceLayerProperties(&layer_count, layer_properties);

  VkName available[layer_count];
  for (u32 i = 0; i < layer_count; i++) memcpy(&available[i], layer_properties[i].layerName, sizeof(VkName));

  tracemsg("vk_support: checking instance layers:");
  return all_present("instance layer", names, count, available, layer_count);

}

bool vk_has_instance_extensions(cstr const *names, u32 count) {

  u32 extension_count = 0;
  vkEnumerateInstanceExtensionProperties(NULL, &extension_count, NULL);
  VkExtensionProperties extension_properties[extension_count];
  vkEnumerateInstanceExtensionProperties(NULL, &extension_count, extension_properties);

  VkName available[extension_count];
  for (u32 i = 0; i < extension_count; i++) memcpy(&available[i], extension_properties[i].extensionName, sizeof(VkName));

  tracemsg("vk_support: checking instance extensions:");
  return all_present("instance extension", names, count, available, extension_count);

}

bool vk_has_device_extensions(VkPhysicalDevice device, cstr const *names, u32 count) {

  u32 extension_count = 0;
  vkEnumerateDeviceExtensionProperties(device, NULL, &extension_count, NULL);
  VkExtensionProperties extension_properties[extension_count];
  vkEnumerateDeviceExtensionProperties(device, NULL, &extension_count, extension_properties);

  VkName available[extension_count];
  for (u32 i = 0; i < extension_count; i++) memcpy(&available[i], extension_properties[i].extensionName, sizeof(VkName));

  tracemsg("vk_support: checking device extensions:");
  return all_present("device extension", names, count, available, extension_count);

}
