#include "vk_pipeline.h"

#include <stdbool.h>
#include <vulkan/vulkan_core.h>

#include "util/file.h"
#include "util/log.h"
#include "vk_device.h"

static VkShaderModuleCreateInfo build_shader_module_create_info(FileContent shader);

bool pipeline_create(PipelineContext* pipeline_context, const DeviceContext* device_context) {

  VkShaderModuleCreateInfo vertex_shader_module_create_info = build_shader_module_create_info(read_binary_file("../shaders/shader.vert"));
  VkShaderModuleCreateInfo fragment_shader_module_create_info = build_shader_module_create_info(read_binary_file("../shaders/shader.frag"));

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
  
  vkDestroyShaderModule(device_context->logical_device, fragment_shader_module, NULL);
  vkDestroyShaderModule(device_context->logical_device, vertex_shader_module, NULL);
  
  return true;
}


void pipeline_destroy(PipelineContext* context) {
  
}

static VkShaderModuleCreateInfo build_shader_module_create_info(FileContent shader) {
  return (VkShaderModuleCreateInfo) {
    .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
    .codeSize = shader.size,
    .pCode = (u32*) shader.data,
  };
}
