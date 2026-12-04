#ifndef GLASS__APP_H
#define GLASS__APP_H

#include "vk_swapchain.h"
#include "window.h"
#include "vk_instance.h"
#include "vk_surface.h"
#include "vk_device.h"

typedef struct App {
  WindowContext window_context;
  InstanceContext instance_context;
  SurfaceContext surface_context;
  DeviceContext device_context;
  SwapchainContext swapchain_context;
} App;

bool app_run(App*);
bool app_init(App*);
void app_loop(App*);
void app_cleanup(App*);

#endif
