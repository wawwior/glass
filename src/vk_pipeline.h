#ifndef GLASS__VK_PIPELINE_H
#define GLASS__VK_PIPELINE_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "vk_device.h"
#include "vk_swapchain.h"

typedef struct PipelineContext {
  VkPipeline graphics_pipeline;

  VkRenderPass render_pass;
  VkPipelineLayout layout;
} PipelineContext;

bool pipeline_create(PipelineContext*, const DeviceContext*, const SwapchainContext*);
void pipeline_destroy(PipelineContext*, const DeviceContext*);

#endif
