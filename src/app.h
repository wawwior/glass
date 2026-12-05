#ifndef GLASS__APP_H
#define GLASS__APP_H

#include "renderer.h"
#include "window.h"
#include "vk_instance.h"
#include "vk_surface.h"
#include "vk_device.h"
#include "vk_swapchain.h"
#include "vk_pipeline.h"
#include "vk_framebuffer.h"
#include "vk_commands.h"

typedef struct App {
  WindowContext window_context;
  InstanceContext instance_context;
  SurfaceContext surface_context;
  DeviceContext device_context;
  SwapchainContext swapchain_context;
  PipelineContext pipeline_context;
  FramebufferContext framebuffer_context;
  CommandsContext commands_context;
  RendererContext renderer_context;
} App;

bool app_run(App*);
bool app_init(App*);
void app_loop(App*);
void app_cleanup(App*);

#endif
