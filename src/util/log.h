#ifndef GLASS__LOG_H
#define GLASS__LOG_H

#include <stdio.h>
#include <stdlib.h>
#include <vulkan/vulkan.h>

#define VK_CHECK(call) do { \
  VkResult r_ = (call); \
  if (r_ != VK_SUCCESS) { \
    fprintf(stderr, "Vulkan error %d at %s:%d\n  in: %s\n", r_, __FILE__, __LINE__, #call); \
    abort(); \
  } \
} while (0)

#endif
