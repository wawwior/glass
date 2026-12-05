#ifndef GLASS__VK_SUPPORT_H
#define GLASS__VK_SUPPORT_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>
#include "util/types.h"

bool vk_has_instance_layers(cstr const *names, u32 count);
bool vk_has_instance_extensions(cstr const *names, u32 count);
bool vk_has_device_extensions(VkPhysicalDevice device, cstr const *names, u32 count);

#endif
