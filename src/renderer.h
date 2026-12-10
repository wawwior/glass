#ifndef GLASS__RENDERER_H
#define GLASS__RENDERER_H

#include "vk_buffer.h"
#include "vk_commands.h"
#include "vk_device.h"
#include "vk_pipeline.h"
#include "vk_swapchain.h"
#include "window.h"

typedef enum draw_result {
  SUCCESS,
  OUTDATED,
} DrawResult;

typedef struct renderer_create_info {
  const DeviceContext* device_context;

  const usize max_frames_in_flight;
} RendererCreateInfo;

typedef struct renderer_context {
  u32 current_frame;

  VkSemaphore* image_available_semaphores;
  VkFence* in_flight_fences;
} RendererContext;

typedef struct renderer_draw_info {
  const CommandsContext* command_context;
  const DeviceContext* device_context;
  const PipelineContext* pipeline_context;
  const SwapchainContext* swapchain_context;
  const WindowContext* window_context;
  const BufferContext* buffer_context;

  const usize max_frames_in_flight;
  const usize vertices_count;
} RendererDrawInfo;

bool renderer_create(RendererContext*, const RendererCreateInfo*);
void renderer_destroy(RendererContext*, const DeviceContext*, const usize max_frames_in_flight);
DrawResult renderer_draw_frame(RendererContext*, const RendererDrawInfo*);

#endif
