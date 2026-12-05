#ifndef GLASS__RENDERER_H
#define GLASS__RENDERER_H

#include "vk_commands.h"
#include "vk_framebuffer.h"
#include "vk_pipeline.h"

void record_command_buffer(const CommandContext*, const PipelineContext*, const FramebufferContext*, const SwapchainContext*, u32 image_index);

#endif
