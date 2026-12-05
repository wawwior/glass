#ifndef GLASS__RENDERER_H
#define GLASS__RENDERER_H

#include "vk_commands.h"
#include "vk_device.h"
#include "vk_framebuffer.h"
#include "vk_pipeline.h"
#include "vk_swapchain.h"
#include "window.h"

enum {
  MAX_FRAMES_IN_FLIGHT = 2,
};

typedef enum DrawResult {
  SUCCESS,
  OUTDATED,
} DrawResult;

typedef struct RendererContext {
  u32 current_frame;

  VkSemaphore image_available_semaphores[MAX_FRAMES_IN_FLIGHT];
  VkFence in_flight_fences[MAX_FRAMES_IN_FLIGHT];
} RendererContext;

bool renderer_create(RendererContext*, const DeviceContext*);
void renderer_destroy(RendererContext*, const DeviceContext*);
DrawResult renderer_draw_frame(RendererContext*, const CommandsContext*, const DeviceContext*, const PipelineContext*, const FramebufferContext*, const SwapchainContext*, const WindowContext*);

#endif
