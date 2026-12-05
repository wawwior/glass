#ifndef GLASS__VK_FRAMEBUFFER_H
#define GLASS__VK_FRAMEBUFFER_H

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "vk_pipeline.h"
#include "vk_swapchain.h"

typedef struct FramebufferContext {
  VkFramebuffer *handles;
} FramebufferContext;

bool framebuffer_create(FramebufferContext*, const SwapchainContext*, const PipelineContext*, const DeviceContext*);
void framebuffer_destroy(FramebufferContext*, const SwapchainContext*, const DeviceContext*);

#endif
