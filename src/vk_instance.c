
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <vulkan/vk_platform.h>
#include <vulkan/vulkan_core.h>

#include "vk_instance.h"
#include "util/log.h"
#include "vk_support.h"

const usize MAX_EXTENSIONS = 16;

const usize VALIDATION_LAYER_COUNT = 1;
const char* VALIDATION_LAYERS[] = { "VK_LAYER_KHRONOS_validation" };


bool debug_messenger_create(InstanceContext*);
void debug_messenger_destroy(InstanceContext*); 

static VKAPI_ATTR VkBool32 VKAPI_CALL debug_callback(
  VkDebugUtilsMessageSeverityFlagBitsEXT message_severity,
  VkDebugUtilsMessageTypeFlagsEXT message_type,
  const VkDebugUtilsMessengerCallbackDataEXT* callback_data,
  void* user_data
);

bool instance_create(InstanceContext* context) {

  puts("--- Vulkan Instance Creation ---");

  cstr extensions[MAX_EXTENSIONS];
  u32 extension_count = 0;

  context->instance = VK_NULL_HANDLE;

  context->layers = NULL;
  context->layer_count = 0;

  context->validation_enabled = false;

#ifndef NDEBUG
  if (vk_has_instance_layers(VALIDATION_LAYERS, VALIDATION_LAYER_COUNT)) {
    context->layers = VALIDATION_LAYERS;
    context->layer_count = VALIDATION_LAYER_COUNT;
    extensions[extension_count++] = VK_EXT_DEBUG_UTILS_EXTENSION_NAME;
    context->validation_enabled = true;
    if (!debug_messenger_create(context)) return false;
  } else {
    fprintf(stderr, "Validation requested but unavailable; continuing without.\n");
  }
#endif

  u32 glfw_count;
  cstr *glfw_extensions = glfwGetRequiredInstanceExtensions(&glfw_count);
  if (!glfw_extensions) {
    fprintf(stderr, "GLFW: Vulkan not supported\n");
    return false;
  }
  if (extension_count + glfw_count > MAX_EXTENSIONS) {
    fprintf(stderr, "Too many instance extensions\n");
    return false;
  }
  for (u32 i = 0; i < glfw_count; i++) {
    extensions[extension_count++] = glfw_extensions[i];
  }

  if (!vk_has_instance_extensions(extensions, extension_count)) {
    return false;
  }

  VkApplicationInfo application_info = {
    .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
    .pApplicationName = "Hello Triangle",
    .applicationVersion = VK_MAKE_VERSION(0, 1, 0),
    .pEngineName = "No Engine",
    .engineVersion = VK_MAKE_VERSION(1, 0, 0),
    .apiVersion = VK_API_VERSION_1_0,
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
    cstr tag = (message_severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT) ? "ERROR" : "WARN";
    fprintf(stderr, "[vulkan %s] %s\n", tag, callback_data->pMessage);
    return VK_FALSE;
  }
