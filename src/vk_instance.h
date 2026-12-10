#ifndef GLASS__INSTANCE_UTIL_H
#define GLASS__INSTANCE_UTIL_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "util/types.h"

typedef struct instance_create_info {
  const usize max_extensions;
  const usize validation_layer_count;
  const cstr* validation_layers;
  const cstr application_name;
  const u32 application_version;
  const cstr engine_name;
  const u32 engine_version;
} InstanceCreateInfo;

typedef struct instance_context {
  VkInstance instance;
  bool validation_enabled;

  cstr const* layers;
  u32 layer_count;

  VkDebugUtilsMessengerEXT debug_messenger;
} InstanceContext;

bool instance_create(InstanceContext*, const InstanceCreateInfo*);
void instance_destroy(InstanceContext*);

#endif
