#ifndef GLASS__INSTANCE_UTIL_H
#define GLASS__INSTANCE_UTIL_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "util/types.h"

typedef struct InstanceContext {
  VkInstance instance;
  bool validation_enabled;

  cstr const* layers;
  u32 layer_count;

  VkDebugUtilsMessengerEXT debug_messenger;
} InstanceContext;

bool instance_create(InstanceContext*);
void instance_destroy(InstanceContext*);

#endif
