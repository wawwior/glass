#include "app.h"

int main(void) {
  App app = {0};
  if (!app_run(&app)) {
    return 1;
  }
}
