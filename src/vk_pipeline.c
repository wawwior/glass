#include "vk_pipeline.h"

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "util/file.h"
#include "util/log.h"
#include "vk_device.h"

const usize DYNAMIC_STATE_COUNT = 2;
const VkDynamicState DYNAMIC_STATES[] = {
  VK_DYNAMIC_STATE_VIEWPORT,
  VK_DYNAMIC_STATE_SCISSOR
};

static VkShaderModuleCreateInfo build_shader_module_create_info(FileContent shader);

bool pipeline_create(PipelineContext* pipeline_context, const DeviceContext* device_context) {

  FileContent vertex_shader = read_binary_file("../shaders/shader.vert");
  FileContent fragmet_shader = read_binary_file("../shaders/shader.frag");

  VkShaderModuleCreateInfo vertex_shader_module_create_info = build_shader_module_create_info(vertex_shader);
  VkShaderModuleCreateInfo fragment_shader_module_create_info = build_shader_module_create_info(fragmet_shader);

  VkShaderModule vertex_shader_module;
  VkShaderModule fragment_shader_module;

  VK_CHECK(vkCreateShaderModule(device_context->logical_device, &vertex_shader_module_create_info, NULL, &vertex_shader_module));
  VK_CHECK(vkCreateShaderModule(device_context->logical_device, &fragment_shader_module_create_info, NULL, &fragment_shader_module));

  VkPipelineShaderStageCreateInfo shader_stage_create_infos[] = {
    {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
      .stage = VK_SHADER_STAGE_VERTEX_BIT,
      .module = vertex_shader_module,
      .pName = "main",
    },
    {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
      .stage = VK_SHADER_STAGE_FRAGMENT_BIT,
      .module = fragment_shader_module,
      .pName = "main",
    } 
  };

  VkPipelineDynamicStateCreateInfo dynamic_state_create_info = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
    .dynamicStateCount = DYNAMIC_STATE_COUNT,
    .pDynamicStates = DYNAMIC_STATES,
  };

  VkPipelineVertexInputStateCreateInfo vertex_input_create_info = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
    .vertexBindingDescriptionCount = 0,
    .pVertexBindingDescriptions = NULL,
    .vertexAttributeDescriptionCount = 0,
    .pVertexAttributeDescriptions = NULL, 
  };

  VkPipelineInputAssemblyStateCreateInfo input_assembly_create_info = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
    .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
    .primitiveRestartEnable = VK_FALSE,
  };

  VkPipelineViewportStateCreateInfo viewport_state_create_info = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
    .viewportCount = 1,
    .scissorCount = 1,
  };

  VkPipelineRasterizationStateCreateInfo rasterization_state_create_info = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
    .depthClampEnable = VK_FALSE,
    .rasterizerDiscardEnable = VK_FALSE,
    .polygonMode = VK_POLYGON_MODE_FILL,
    .lineWidth = 1.0f,
    .cullMode = VK_CULL_MODE_BACK_BIT,
    .frontFace = VK_FRONT_FACE_CLOCKWISE,
    .depthBiasEnable = VK_FALSE,
  };

  VkPipelineMultisampleStateCreateInfo multisample_state_create_info = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
    .sampleShadingEnable = VK_FALSE,
    .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT,
  };

  VkPipelineColorBlendAttachmentState color_blend_attachment_state = {
    .colorWriteMask = VK_COLOR_COMPONENT_R_BIT
                      | VK_COLOR_COMPONENT_G_BIT
                      | VK_COLOR_COMPONENT_B_BIT
                      | VK_COLOR_COMPONENT_A_BIT,
    .blendEnable = VK_TRUE,
    .srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA,
    .dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA,
    .colorBlendOp = VK_BLEND_OP_ADD,
    .srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE,
    .dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO,
    .alphaBlendOp = VK_BLEND_OP_ADD,
  };

  VkPipelineColorBlendStateCreateInfo color_blend_crate_info = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
    .logicOpEnable = VK_FALSE,
    .attachmentCount = 1,
    .pAttachments = &color_blend_attachment_state,
  };

  VkPipelineLayoutCreateInfo pipeline_layout_create_info = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
  };

  VK_CHECK(vkCreatePipelineLayout(device_context->logical_device, &pipeline_layout_create_info, NULL, &pipeline_context->layout));
 
  vkDestroyShaderModule(device_context->logical_device, fragment_shader_module, NULL);
  vkDestroyShaderModule(device_context->logical_device, vertex_shader_module, NULL);

  free(fragmet_shader.data);
  free(vertex_shader.data);
  
  return true;
}


void pipeline_destroy(PipelineContext* pipeline_context, const DeviceContext* device_context) {
  if (pipeline_context->layout != VK_NULL_HANDLE) {
    vkDestroyPipelineLayout(device_context->logical_device, pipeline_context->layout, NULL);
    pipeline_context->layout = VK_NULL_HANDLE;
  }
}

static VkShaderModuleCreateInfo build_shader_module_create_info(FileContent shader) {
  return (VkShaderModuleCreateInfo) {
    .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
    .codeSize = shader.size,
    .pCode = (u32*) shader.data,
  };
}
