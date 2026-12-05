#include "vk_framebuffer.h"

#include <vulkan/vulkan_core.h>
#include "util/log.h"

bool framebuffer_create(FramebufferContext* framebuffer_context, const SwapchainContext* swapchain_context, const PipelineContext* pipeline_context, const DeviceContext* device_context) {

  MALLOC_CHECK(framebuffer_context->handles = calloc(swapchain_context->image_count, sizeof(VkFramebuffer)));

  for (u32 i = 0; i < swapchain_context->image_count; i++) {

    VkImageView attachments[] = {swapchain_context->image_views[i]};

    VkFramebufferCreateInfo framebuffer_create_info = {
      .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
      .renderPass = pipeline_context->render_pass,
      .attachmentCount = 1,
      .pAttachments = attachments,
      .width = swapchain_context->extent.width,
      .height = swapchain_context->extent.height,
      .layers = 1,
    };

    VK_CHECK(vkCreateFramebuffer(device_context->logical_device, &framebuffer_create_info, NULL, &framebuffer_context->handles[i]));
    
  }

  return true;
}

void framebuffer_destroy(FramebufferContext* framebuffer_context, const SwapchainContext* swapchain_context, const DeviceContext* device_context) {
  if (framebuffer_context->handles != NULL) {
    for (u32 i = 0; i < swapchain_context->image_count; i++) {
      if (framebuffer_context->handles[i] == VK_NULL_HANDLE) continue;
      vkDestroyFramebuffer(device_context->logical_device, framebuffer_context->handles[i], NULL);
    }
    free(framebuffer_context->handles);
    framebuffer_context->handles = NULL;
  }
}
