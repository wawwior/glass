#include "renderer.h"

#include <vulkan/vulkan_core.h>

#include "util/log.h"
#include "vk_framebuffer.h"
#include "vk_pipeline.h"
#include "vk_swapchain.h"

void record_command_buffer(const CommandContext* command_context, const PipelineContext* pipeline_context, const FramebufferContext* framebuffer_context, const SwapchainContext* swapchain_context, u32 image_index) {

  VkCommandBufferBeginInfo command_buffer_begin_info = {
    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
  };

  VK_CHECK(vkBeginCommandBuffer(command_context->command_buffer, &command_buffer_begin_info));

  VkClearValue clear_color = {{{ 0.0f, 0.0f, 0.0f, 1.0f }}};

  VkRenderPassBeginInfo render_pass_begin_info = {
    .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
    .renderPass = pipeline_context->render_pass,
    .framebuffer = framebuffer_context->handles[image_index],
    .renderArea = {
      .offset = { 0, 0 },
      .extent = swapchain_context->extent,
    },
    .clearValueCount = 1,
    .pClearValues = &clear_color,
  };

  vkCmdBeginRenderPass(command_context->command_buffer, &render_pass_begin_info, VK_SUBPASS_CONTENTS_INLINE);

  vkCmdBindPipeline(command_context->command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_context->graphics_pipeline);

  VkViewport viewport = {
    .x = 0.0f,
    .y = 0.0f,
    .width = swapchain_context->extent.width,
    .height = swapchain_context->extent.height,
    .minDepth = 0.0f,
    .maxDepth = 1.0f,
  };

  vkCmdSetViewport(command_context->command_buffer, 0, 1, &viewport);

  VkRect2D scissor = {
    .offset = { 0, 0 },
    .extent = swapchain_context->extent,
  };

  vkCmdSetScissor(command_context->command_buffer, 0, 1, &scissor);

  vkCmdDraw(command_context->command_buffer, 3, 1, 0, 0);

  vkCmdEndRenderPass(command_context->command_buffer);

  VK_CHECK(vkEndCommandBuffer(command_context->command_buffer));
    
}
