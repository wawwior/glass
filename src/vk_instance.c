
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <vulkan/vk_platform.h>
#include <vulkan/vulkan_core.h>

#include "vk_instance.h"
#include "util/log.h"
#include "vk_support.h"

bool debug_messenger_create(InstanceContext*);
void debug_messenger_destroy(InstanceContext*); 

static VKAPI_ATTR VkBool32 VKAPI_CALL debug_callback(
  VkDebugUtilsMessageSeverityFlagBitsEXT message_severity,
  VkDebugUtilsMessageTypeFlagsEXT message_type,
  const VkDebugUtilsMessengerCallbackDataEXT* callback_data,
  void* user_data
);

bool instance_create(InstanceContext* context, const InstanceCreateInfo* create_info) {

  logmsg("vk_instance: creating vulkan instance, app: \"%s\", engine: \"%s\", max_extensions: %d", create_info->application_name, create_info->engine_name, create_info->max_extensions);
  
  cstr extensions[create_info->max_extensions];
  u32 extension_count = 0;

  context->instance = VK_NULL_HANDLE;

  context->layers = NULL;
  context->layer_count = 0;

  context->validation_enabled = false;

#ifndef NDEBUG
  if (vk_has_instance_layers(create_info->validation_layers, create_info->validation_layer_count)) {
    debugmsg("vk_instance: setting up validation layers:");
    for (usize i = 0; i < create_info->validation_layer_count; i++) {
      debugmsg("\t%s", create_info->validation_layers[i]);
    }
    context->layers = create_info->validation_layers;
    context->layer_count = create_info->validation_layer_count;
    extensions[extension_count++] = VK_EXT_DEBUG_UTILS_EXTENSION_NAME;
    context->validation_enabled = true;
  } else {
    warnmsg("vk_instance: validation requested but unavailable; continuing without.");
  }
#endif

  u32 glfw_count;
  cstr *glfw_extensions = glfwGetRequiredInstanceExtensions(&glfw_count);
  if (!glfw_extensions) {
    errormsg("vk_instance: glfw: vulkan not supported");
    return false;
  }
  if (extension_count + glfw_count > create_info->max_extensions) {
    errormsg("vk_instance: too many instance extensions");
    return false;
  }
  tracemsg("vk_instance: adding glfw extensions:");
  for (u32 i = 0; i < glfw_count; i++) {
    extensions[extension_count++] = glfw_extensions[i];
    tracemsg("\t%s", glfw_extensions[i]);
  };
  
  if (!vk_has_instance_extensions(extensions, extension_count)) {
    return false;
  }

  VkApplicationInfo application_info = {
    .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
    .pApplicationName = create_info->application_name,
    .applicationVersion = create_info->application_version,
    .pEngineName = create_info->engine_name,
    .engineVersion = create_info->engine_version,
    .apiVersion = VK_API_VERSION_1_3,
  };

  VkInstanceCreateInfo instance_create_info = {
    .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
    .pApplicationInfo = &application_info,
    .enabledExtensionCount = extension_count,
    .ppEnabledExtensionNames = extensions,
    .enabledLayerCount = context->layer_count,
    .ppEnabledLayerNames = context->layers,
  };

  VK_CHECK(vkCreateInstance(&instance_create_info, NULL, &context->instance));

  if (context->validation_enabled && !debug_messenger_create(context)) return false;

  return true;
}


void instance_destroy(InstanceContext* context) {
  if (context->instance == VK_NULL_HANDLE) return;
  debug_messenger_destroy(context);
  vkDestroyInstance(context->instance, NULL);
  context->instance = VK_NULL_HANDLE;
}

void debug_messenger_fill_info(VkDebugUtilsMessengerCreateInfoEXT* debug_messenger_create_info) {
    *debug_messenger_create_info = (VkDebugUtilsMessengerCreateInfoEXT) {
        .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
        .messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                           VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT,
        .messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                       VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                       VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
        .pfnUserCallback = debug_callback,
    };
}

bool debug_messenger_create(InstanceContext* context) {

  context->debug_messenger = VK_NULL_HANDLE;
  
  if (!context->validation_enabled) return true;

  PFN_vkCreateDebugUtilsMessengerEXT create_fn = (PFN_vkCreateDebugUtilsMessengerEXT) vkGetInstanceProcAddr(context->instance, "vkCreateDebugUtilsMessengerEXT");

  if (create_fn == NULL) {
    fprintf(stderr, "vkCreateDebugUtilsMessengerEXT not available\n");
    return false;
  }

  VkDebugUtilsMessengerCreateInfoEXT debug_messenger_create_info;
  debug_messenger_fill_info(&debug_messenger_create_info);
  VK_CHECK(create_fn(context->instance, &debug_messenger_create_info, NULL, &context->debug_messenger));
  return true;
}

void debug_messenger_destroy(InstanceContext* context) {
    if (context->debug_messenger == VK_NULL_HANDLE) return;

    PFN_vkDestroyDebugUtilsMessengerEXT destroy_fn = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(context->instance, "vkDestroyDebugUtilsMessengerEXT");

    if (destroy_fn != NULL) destroy_fn(context->instance, context->debug_messenger, NULL);

    context->debug_messenger = VK_NULL_HANDLE;
}

static VKAPI_ATTR VkBool32 VKAPI_CALL debug_callback(
  VkDebugUtilsMessageSeverityFlagBitsEXT message_severity,
  VkDebugUtilsMessageTypeFlagsEXT message_type,
  const VkDebugUtilsMessengerCallbackDataEXT* callback_data,
  void* user_data
) {
    (void)message_type;
    (void)user_data;
    if (message_severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT) errormsg("[vulkan]> %s\n", callback_data->pMessage);
    else warnmsg("[vulkan]> %s\n", callback_data->pMessage);
    
    return VK_FALSE;
  }
