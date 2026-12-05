#ifndef GLASS__RENDERER_H
#define GLASS__RENDERER_H

#include "vk_commands.h"
#include "vk_device.h"
#include "vk_framebuffer.h"
#include "vk_pipeline.h"

void draw_frame(const CommandContext*, const DeviceContext*, const PipelineContext*, const FramebufferContext*, const SwapchainContext*);

#endif
