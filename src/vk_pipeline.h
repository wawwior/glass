#ifndef GLASS__VK_PIPELINE_H
#define GLASS__VK_PIPELINE_H

#include "vk_device.h"
#include <stdbool.h>
#include <vulkan/vulkan_core.h>

typedef struct PipelineContext {
  VkPipelineLayout layout;
} PipelineContext;

bool pipeline_create(PipelineContext*, const DeviceContext*);
void pipeline_destroy(PipelineContext*, const DeviceContext*);

#endif
