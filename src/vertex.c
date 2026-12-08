
#include "vertex.h"

#include <stddef.h>
#include <vulkan/vulkan_core.h>

#include "util/types.h"

const VkVertexInputBindingDescription VERTEX_BINDING_DESCRIPTION = {
  .binding = 0,
  .stride = sizeof(Vertex),
  .inputRate = VK_VERTEX_INPUT_RATE_VERTEX,
};

const usize VERTEX_ATTRIBUTE_DESCRIPTION_COUNT = 2;
const VkVertexInputAttributeDescription VERTEX_ATTRIBUTE_DESCRIPTION[] = {
  {
    .location = 0,
    .binding = 0,
    .format = VK_FORMAT_R32G32_SFLOAT,
    .offset = offsetof(Vertex, pos)
  },
  {
    .location = 1,
    .binding = 0,
    .format = VK_FORMAT_R32G32B32_SFLOAT,
    .offset = offsetof(Vertex, color)
  } 
};
