#include "app.h"
#include "renderer.h"
#include "vk_commands.h"
#include "vk_framebuffer.h"
#include "vk_pipeline.h"
#include "vk_swapchain.h"
#include <stdio.h>

bool app_run(App* app) {
  puts("#app_init()");
  if (!app_init(app)) {
    app_cleanup(app);
    return false;
  };
  puts("#app_loop()");
  app_loop(app);
  puts("#app_cleanup()");
  app_cleanup(app);
  return true;
}

bool app_init(App* app) {

  puts("#window_create()");
  if (!window_create(&app->window_context)) return false;
  puts("#instance_create()");
  if (!instance_create(&app->instance_context)) return false;
  puts("#surface_create()");
  if (!surface_create(&app->surface_context, &app->window_context, &app->instance_context)) return false;
  puts("#device_create()");
  if (!device_create(&app->device_context, &app->instance_context, &app->surface_context)) return false;
  puts("#swapchain_create()");
  if (!swapchain_create(&app->swapchain_context, &app->device_context, &app->surface_context, &app->window_context)) return false;
  puts("#pipeline_create()");
  if (!pipeline_create(&app->pipeline_context, &app->device_context, &app->swapchain_context)) return false;
  puts("#framebuffer_create()");
  if (!framebuffer_create(&app->framebuffer_context, &app->swapchain_context, &app->pipeline_context, &app->device_context)) return false;
  puts("#commands_create()");
  if (!commands_create(&app->commands_context, &app->device_context, &app->swapchain_context)) return false;

  return true;
}

void app_loop(App* app) {
  while (!glfwWindowShouldClose(app->window_context.window)) {
    glfwPollEvents();
    draw_frame(&app->commands_context, &app->device_context, &app->pipeline_context, &app->framebuffer_context, &app->swapchain_context);
  }
  vkDeviceWaitIdle(app->device_context.logical_device);
}

void app_cleanup(App* app) {
  puts("#commands_destroy()");
  commands_destroy(&app->commands_context, &app->device_context, &app->swapchain_context);
  puts("#framebuffer_destroy()");
  framebuffer_destroy(&app->framebuffer_context, &app->swapchain_context, &app->device_context);
  puts("#pipeline_destroy()");
  pipeline_destroy(&app->pipeline_context, &app->device_context);
  puts("#swapchain_destroy()");
  swapchain_destroy(&app->swapchain_context, &app->device_context);
  puts("#device_destroy()");
  device_destroy(&app->device_context);
  puts("#surface_destroy()");
  surface_destroy(&app->surface_context, &app->instance_context);
  puts("#instance_destroy()");
  instance_destroy(&app->instance_context);
  puts("#window_destroy()");
  window_destroy(&app->window_context);
}
