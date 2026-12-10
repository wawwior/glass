#include "app.h"

int main(void) {
  AppConfig config = {
    .app_name = "Vulkan App",
    .app_version = VK_MAKE_VERSION(1, 0, 0),

    .window_title = "Vulkan Window",
    .window_width = 800,
    .window_height = 600,
    .window_resizable = false,

    .max_frames_in_flight = 2,
    .preferred_present_mode = VK_PRESENT_MODE_MAILBOX_KHR,
  };

  App app = app_create(&config);

  if (!app_run(&app)) {
    return 1;
  }
}
