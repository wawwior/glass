#include "app.h"
#include <stdio.h>

int main(void) {
  App app = {0};
  puts("#app_run()");
  if (!app_run(&app)) {
    return 1;
  }
}
