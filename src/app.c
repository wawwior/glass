#include "app.h"
#include "vk_commands.h"
#include "vk_framebuffer.h"
#include "vk_pipeline.h"
#include "vk_swapchain.h"

bool app_run(App* app) {
  if (!app_init(app)) {
    app_cleanup(app);
    return false;
  };
  app_loop(app);
  app_cleanup(app);
  return true;
}

bool app_init(App* app) {

  if (!window_create(&app->window_context)) return false;
  if (!instance_create(&app->instance_context)) return false;
  if (!surface_create(&app->surface_context, &app->window_context, &app->instance_context)) return false;
  if (!device_create(&app->device_context, &app->instance_context, &app->surface_context)) return false;
  if (!swapchain_create(&app->swapchain_context, &app->device_context, &app->surface_context, &app->window_context)) return false;
  if (!pipeline_create(&app->pipeline_context, &app->device_context, &app->swapchain_context)) return false;
  if (!framebuffer_create(&app->framebuffer_context, &app->swapchain_context, &app->pipeline_context, &app->device_context)) return false;
  if (!commands_create(&app->commands_context, &app->device_context)) return false;

  return true;
}

void app_loop(App* app) {
  while (!glfwWindowShouldClose(app->window_context.window)) {
    glfwPollEvents();
  }
}

void app_cleanup(App* app) {
  commands_destroy(&app->commands_context, &app->device_context);
  framebuffer_destroy(&app->framebuffer_context, &app->swapchain_context, &app->device_context);
  pipeline_destroy(&app->pipeline_context, &app->device_context);
  swapchain_destroy(&app->swapchain_context, &app->device_context);
  device_destroy(&app->device_context);
  surface_destroy(&app->surface_context, &app->instance_context);
  instance_destroy(&app->instance_context);
  window_destroy(&app->window_context);
}
