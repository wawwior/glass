#include "renderer.h"

#include <stdint.h>
#include <vulkan/vulkan_core.h>

#include "util/log.h"
#include "vk_device.h"
#include "vk_framebuffer.h"
#include "vk_pipeline.h"
#include "vk_swapchain.h"

void draw_frame(const CommandContext* command_context, const DeviceContext* device_context, const PipelineContext* pipeline_context, const FramebufferContext* framebuffer_context, const SwapchainContext* swapchain_context) {

  vkWaitForFences(device_context->logical_device, 1, &command_context->in_flight_fence, VK_TRUE, UINT64_MAX);

  VkResult result;
  u32 image_index;

  result = vkAcquireNextImageKHR(device_context->logical_device, swapchain_context->swapchain, UINT64_MAX, command_context->image_available_semaphore, VK_NULL_HANDLE, &image_index);

  if (result == VK_ERROR_OUT_OF_DATE_KHR) { return; }
  if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) { return; }

  vkResetFences(device_context->logical_device, 1, &command_context->in_flight_fence);

  vkResetCommandBuffer(command_context->command_buffer, 0);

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

  VkSemaphore wait_semaphore = command_context->image_available_semaphore;
  VkPipelineStageFlags wait_stage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
  VkSemaphore signal_semaphore = command_context->render_finished_semaphores[image_index];
  VkSwapchainKHR swapchain = swapchain_context->swapchain;

  VkSubmitInfo submit_info = {
    .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
    .waitSemaphoreCount = 1,
    .pWaitSemaphores = &wait_semaphore,
    .pWaitDstStageMask = &wait_stage,
    .commandBufferCount = 1,
    .pCommandBuffers = &command_context->command_buffer,
    .signalSemaphoreCount = 1,
    .pSignalSemaphores = &signal_semaphore,
  };

  VK_CHECK(vkQueueSubmit(device_context->graphics_queue, 1, &submit_info, command_context->in_flight_fence));

  VkPresentInfoKHR present_info = {
    .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
    .waitSemaphoreCount = 1,
    .pWaitSemaphores = &signal_semaphore,
    .swapchainCount = 1,
    .pSwapchains = &swapchain,
    .pImageIndices = &image_index,
  };

  result = vkQueuePresentKHR(device_context->present_queue, &present_info);

}
