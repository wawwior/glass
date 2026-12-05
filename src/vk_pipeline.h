#ifndef GLASS__VK_PIPELINE_H
#define GLASS__VK_PIPELINE_H

#include "vk_device.h"
#include <stdbool.h>

typedef struct PipelineContext {
  
} PipelineContext;

bool pipeline_create(PipelineContext*, const DeviceContext*);
void pipeline_destroy(PipelineContext*);

#endif
