#ifndef GLASS__APP_H
#define GLASS__APP_H

#include "renderer.h"
#include "vk_buffer.h"
#include "window.h"
#include "vk_instance.h"
#include "vk_surface.h"
#include "vk_device.h"
#include "vk_swapchain.h"
#include "vk_pipeline.h"
#include "vk_commands.h"
#include <vulkan/vulkan_core.h>

typedef struct app_config {
  const str window_title;
  const u32 window_width;
  const u32 window_height;
  const bool window_resizable;

  const str app_name;
  const u32 app_version;

  const usize max_frames_in_flight;

  const VkPresentModeKHR preferred_present_mode;
} AppConfig;

typedef struct app {
  AppConfig* config;
  
  WindowContext window_context;
  InstanceContext instance_context;
  SurfaceContext surface_context;
  DeviceContext device_context;
  SwapchainContext swapchain_context;
  PipelineContext pipeline_context;
  CommandsContext commands_context;
  BufferContext buffer_context;
  RendererContext renderer_context;
} App;

App app_create(AppConfig*);

bool app_run(App*);
bool app_init(App*);
void app_loop(App*);
void app_cleanup(App*);

#endif
