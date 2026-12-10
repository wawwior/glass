#include "app.h"
#include "renderer.h"
#include "util/log.h"
#include "vk_buffer.h"
#include "vk_commands.h"
#include "vk_device.h"
#include "vk_instance.h"
#include "vk_pipeline.h"
#include "vk_surface.h"
#include "vk_swapchain.h"
#include "window.h"
#include <GLFW/glfw3.h>
#include <vulkan/vulkan_core.h>

const usize MAX_FRAMES_IN_FLIGHT = 2;

const usize VERTICES_COUNT = 3;
const Vertex VERTICES[] = {
  {
    .pos = {0.0f, -0.5f},
    .color = {1.0f, 0.0f, 0.0f}
  },
  {
    .pos = {0.5f, 0.5f},
    .color = {0.0f, 1.0f, 0.0f}
  },
  {
    .pos = {-0.5f, 0.5f},
    .color = {0.0f, 0.0f, 1.0f}
  },
};

App app_create(AppConfig* config) {
  App app = {
    .config = config
  };
  return app;
}

bool app_run(App* app) {
  logmsg("app: starting app \"%s\"", app->config->app_name);
  if (!app_init(app)) {
    errormsg("app: #app_init() failed, exiting...");
    app_cleanup(app);
    return false;
  };
  app_loop(app);
  app_cleanup(app);
  return true;
}

bool app_init(App* app) {

  WindowCreateInfo window_create_info = {
    .title = app->config->window_title,
    .width = app->config->window_width,
    .height = app->config->window_height,
    .resizable = app->config->window_resizable,
  };
  
  if (!window_create(&app->window_context, &window_create_info)) return false;

  InstanceCreateInfo instance_create_info = {
    .max_extensions = 16,
    .validation_layer_count = 1,
    .validation_layers = (cstr[]) { "VK_LAYER_KHRONOS_validation" },
    .application_name = app->config->app_name,
    .application_version = app->config->app_version,
    .engine_name = "Glass",
    .engine_version = VK_MAKE_VERSION(1, 0, 0),
  };
  
  if (!instance_create(&app->instance_context, &instance_create_info)) return false;

  SurfaceCreateInfo surface_create_info = {
    .window_context = &app->window_context,
    .instance_context = &app->instance_context,
  };
 
  if (!surface_create(&app->surface_context, &surface_create_info)) return false;

  DeviceCreateInfo device_create_info = {
    .instance_context = &app->instance_context,
    .surface_context = &app->surface_context,
  };
  
  if (!device_create(&app->device_context, &device_create_info)) return false;

  SwapchainCreateInfo swapchain_create_info = {
    .device_context = &app->device_context,
    .surface_context = &app->surface_context,
    .window_context = &app->window_context,
    .prefered_present_mode = app->config->prefered_present_mode,
  };
  
  if (!swapchain_create(&app->swapchain_context, &swapchain_create_info)) return false;

  PipelineCreateInfo pipeline_create_info = {
    .device_context = &app->device_context,
    .swapchain_context = &app->swapchain_context,
  };

  if (!pipeline_create(&app->pipeline_context, &pipeline_create_info)) return false;

  CommandsCreateInfo commands_create_info = {
    .device_context = &app->device_context,
    .max_frames_in_flight = app->config->max_frames_in_flight,
  };

  if (!commands_create(&app->commands_context, &commands_create_info)) return false;

  BufferCreateInfo buffer_create_info = {
    .device_context = &app->device_context,
    .vertices_count = VERTICES_COUNT,
    .vertices = VERTICES,
  };
  
  if (!buffer_create(&app->buffer_context, &buffer_create_info)) return false;

  RendererCreateInfo renderer_create_info = {
    .device_context = &app->device_context,
    .max_frames_in_flight = app->config->max_frames_in_flight,
  };

  if (!renderer_create(&app->renderer_context, &renderer_create_info)) return false;

  return true;
}

void app_loop(App* app) {

  while (!glfwWindowShouldClose(app->window_context.window)) {

    glfwPollEvents();

    RendererDrawInfo draw_info = {
      .buffer_context = &app->buffer_context,
      .command_context = &app->commands_context,
      .device_context = &app->device_context,
      .pipeline_context = &app->pipeline_context,
      .swapchain_context = &app->swapchain_context,
      .window_context = &app->window_context,
      .max_frames_in_flight = app->config->max_frames_in_flight,
      .vertices_count = VERTICES_COUNT,
    };

    DrawResult result = renderer_draw_frame(&app->renderer_context, &draw_info);

    if (result == OUTDATED) {

      debugmsg("app: swapchain outdated, recreating");

      glfwGetFramebufferSize(app->window_context.window, &app->window_context.framebuffer_width, &app->window_context.framebuffer_height);

      while (!glfwWindowShouldClose(app->window_context.window) && (app->window_context.framebuffer_width == 0 || app->window_context.framebuffer_height == 0)) glfwWaitEvents();

      app->window_context.framebuffer_resized = false;
      
      vkDeviceWaitIdle(app->device_context.logical_device);

      swapchain_destroy(&app->swapchain_context, &app->device_context);

      SwapchainCreateInfo swapchain_create_info = {
        .device_context = &app->device_context,
        .surface_context = &app->surface_context,
        .window_context = &app->window_context,
        .prefered_present_mode = app->config->prefered_present_mode,
      };

      swapchain_create(&app->swapchain_context, &swapchain_create_info);
    }
  }
  vkDeviceWaitIdle(app->device_context.logical_device);
}

void app_cleanup(App* app) {
  renderer_destroy(&app->renderer_context, &app->device_context, app->config->max_frames_in_flight);
  buffer_destroy(&app->buffer_context, &app->device_context);
  commands_destroy(&app->commands_context, &app->device_context, app->config->max_frames_in_flight);
  pipeline_destroy(&app->pipeline_context, &app->device_context);
  swapchain_destroy(&app->swapchain_context, &app->device_context);
  device_destroy(&app->device_context);
  surface_destroy(&app->surface_context, &app->instance_context);
  instance_destroy(&app->instance_context);
  window_destroy(&app->window_context);
}
