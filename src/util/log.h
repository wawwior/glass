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

#define MALLOC_CHECK(call) do { \
  void* p_ = (call); \
  if (p_ == NULL) { \
    fprintf(stderr, "Malloc error at %s:%d\n  in: %s\n", __FILE__, __LINE__, #call); \
    abort(); \
  } \
} while (0)

void tracemsg(char* format, ...);
void debugmsg(char* format, ...);
void logmsg(char* format, ...);
void warnmsg(char* format, ...);
void errormsg(char* format, ...);

#endif
