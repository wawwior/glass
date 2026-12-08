#include "renderer.h"

#include <stdint.h>
#include <stdio.h>
#include <threads.h>
#include <vulkan/vulkan_core.h>

#include "util/log.h"
#include "vk_buffer.h"
#include "vk_device.h"
#include "vk_pipeline.h"
#include "vk_swapchain.h"
#include "window.h"

extern const usize VERTICES_COUNT;

static void transistion_image_layout(VkPipelineStageFlagBits2 src_stage, VkAccessFlagBits2 src_access_mask, VkPipelineStageFlagBits2 dst_stage, VkAccessFlagBits2 dst_access_mask, VkImageLayout old_layout, VkImageLayout new_layout, VkImage image, VkCommandBuffer command_buffer);

bool renderer_create(RendererContext* renderer_context, const DeviceContext* device_context) {

  renderer_context->current_frame = 0;

  VkSemaphoreCreateInfo semaphore_create_info = {
    .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
  };

  VkFenceCreateInfo fence_create_info = {
    .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
    .flags = VK_FENCE_CREATE_SIGNALED_BIT,
  };
  
  for (u32 i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) VK_CHECK(vkCreateSemaphore(device_context->logical_device, &semaphore_create_info, NULL, &renderer_context->image_available_semaphores[i]));

  for (u32 i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) VK_CHECK(vkCreateFence(device_context->logical_device, &fence_create_info, NULL, &renderer_context->in_flight_fences[i]));

  return true;
}

void renderer_destroy(RendererContext* renderer_context, const DeviceContext* device_context) {
  for (u32 i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    if (renderer_context->image_available_semaphores[i] == VK_NULL_HANDLE) continue;
    vkDestroySemaphore(device_context->logical_device, renderer_context->image_available_semaphores[i], NULL);
  }
  for (u32 i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    if (renderer_context->in_flight_fences[i] == VK_NULL_HANDLE) continue;
    vkDestroyFence(device_context->logical_device, renderer_context->in_flight_fences[i], NULL);
  }
}

DrawResult renderer_draw_frame(RendererContext* renderer_context, const CommandsContext* command_context, const DeviceContext* device_context, const PipelineContext* pipeline_context, const SwapchainContext* swapchain_context, const WindowContext* window_context, const BufferContext* buffer_context) {

  vkWaitForFences(device_context->logical_device, 1, &renderer_context->in_flight_fences[renderer_context->current_frame], VK_TRUE, UINT64_MAX);

  VkResult result;
  u32 image_index;

  result = vkAcquireNextImageKHR(device_context->logical_device, swapchain_context->swapchain, UINT64_MAX, renderer_context->image_available_semaphores[renderer_context->current_frame], VK_NULL_HANDLE, &image_index);
  
  if (result == VK_ERROR_OUT_OF_DATE_KHR) return OUTDATED;
  if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
    fprintf(stderr, "Failed to acquire swapchain image!\n");
    abort();
  }

  vkResetFences(device_context->logical_device, 1, &renderer_context->in_flight_fences[renderer_context->current_frame]);

  vkResetCommandBuffer(command_context->command_buffers[renderer_context->current_frame], 0);

  VkCommandBufferBeginInfo command_buffer_begin_info = {
    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
  };

  VK_CHECK(vkBeginCommandBuffer(command_context->command_buffers[renderer_context->current_frame], &command_buffer_begin_info));

  transistion_image_layout(
    VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
    0,
    VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
    VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
    VK_IMAGE_LAYOUT_UNDEFINED,
    VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
    swapchain_context->images[image_index],
    command_context->command_buffers[renderer_context->current_frame] 
  );

  VkClearValue clear_color = {{{ 0.0f, 0.0f, 0.0f, 1.0f }}};

  VkRenderingAttachmentInfo rendering_attachment_info = {
    .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
    .imageView = swapchain_context->image_views[image_index],
    .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
    .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
    .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
    .clearValue = clear_color,
  };

  VkRenderingInfo rendering_info = {
    .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
    .renderArea = {
      .offset = { 0, 0 },
      .extent = swapchain_context->extent,
    },
    .layerCount = 1,
    .colorAttachmentCount = 1,
    .pColorAttachments = &rendering_attachment_info,
  };

  vkCmdBeginRendering(command_context->command_buffers[renderer_context->current_frame], &rendering_info);

  vkCmdBindPipeline(command_context->command_buffers[renderer_context->current_frame], VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_context->graphics_pipeline);

  vkCmdBindVertexBuffers(command_context->command_buffers[renderer_context->current_frame], 0, 1, &buffer_context->vertex_buffer, (VkDeviceSize[]) {0});

  VkViewport viewport = {
    .x = 0.0f,
    .y = 0.0f,
    .width = swapchain_context->extent.width,
    .height = swapchain_context->extent.height,
    .minDepth = 0.0f,
    .maxDepth = 1.0f,
  };

  vkCmdSetViewport(command_context->command_buffers[renderer_context->current_frame], 0, 1, &viewport);

  VkRect2D scissor = {
    .offset = { 0, 0 },
    .extent = swapchain_context->extent,
  };

  vkCmdSetScissor(command_context->command_buffers[renderer_context->current_frame], 0, 1, &scissor);

  vkCmdDraw(command_context->command_buffers[renderer_context->current_frame], VERTICES_COUNT, 1, 0, 0);

  vkCmdEndRendering(command_context->command_buffers[renderer_context->current_frame]);

  transistion_image_layout(
    VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
    VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
    VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT,
    0,
    VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
    VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
    swapchain_context->images[image_index],
    command_context->command_buffers[renderer_context->current_frame] 
  );

  VK_CHECK(vkEndCommandBuffer(command_context->command_buffers[renderer_context->current_frame]));

  VkSemaphore wait_semaphore = renderer_context->image_available_semaphores[renderer_context->current_frame];
  VkPipelineStageFlags wait_stage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
  VkSemaphore signal_semaphore = swapchain_context->render_finished_semaphores[image_index];
  VkSwapchainKHR swapchain = swapchain_context->swapchain;

  VkSubmitInfo submit_info = {
    .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
    .waitSemaphoreCount = 1,
    .pWaitSemaphores = &wait_semaphore,
    .pWaitDstStageMask = &wait_stage,
    .commandBufferCount = 1,
    .pCommandBuffers = &command_context->command_buffers[renderer_context->current_frame],
    .signalSemaphoreCount = 1,
    .pSignalSemaphores = &signal_semaphore,
  };

  VK_CHECK(vkQueueSubmit(device_context->graphics_queue, 1, &submit_info, renderer_context->in_flight_fences[renderer_context->current_frame]));

  VkPresentInfoKHR present_info = {
    .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
    .waitSemaphoreCount = 1,
    .pWaitSemaphores = &signal_semaphore,
    .swapchainCount = 1,
    .pSwapchains = &swapchain,
    .pImageIndices = &image_index,
  };

  result = vkQueuePresentKHR(device_context->present_queue, &present_info);

  if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR || window_context->framebuffer_resized) return OUTDATED;
  if (result != VK_SUCCESS) {
    fprintf(stderr, "Failed to acquire swapchain image!\n");
    abort();
  }

  renderer_context->current_frame = (renderer_context->current_frame + 1) % MAX_FRAMES_IN_FLIGHT;

  return SUCCESS;

}

static void transistion_image_layout(VkPipelineStageFlagBits2 src_stage, VkAccessFlagBits2 src_access_mask, VkPipelineStageFlagBits2 dst_stage, VkAccessFlagBits2 dst_access_mask, VkImageLayout old_layout, VkImageLayout new_layout, VkImage image, VkCommandBuffer command_buffer) {
 
  VkImageMemoryBarrier2 image_memory_barrier = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
    .srcStageMask = src_stage,
    .srcAccessMask = src_access_mask,
    .dstStageMask = dst_stage,
    .dstAccessMask = dst_access_mask,
    .oldLayout = old_layout,
    .newLayout = new_layout,
    .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
    .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
    .image = image,
    .subresourceRange = {
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .baseMipLevel = 0,
      .levelCount = 1,
      .baseArrayLayer = 0,
      .layerCount = 1,
    },
  };

  VkDependencyInfo dependency_info = {
    .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
    .dependencyFlags = 0,
    .imageMemoryBarrierCount = 1,
    .pImageMemoryBarriers = &image_memory_barrier,
  };

  vkCmdPipelineBarrier2(command_buffer, &dependency_info);

}
