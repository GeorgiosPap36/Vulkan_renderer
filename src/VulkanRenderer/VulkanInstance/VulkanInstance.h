#ifndef VULKAN_INSTANCE_H
#define VULKAN_INSTANCE_H


#include <vulkan/vulkan.h>

class VulkanInstance {

public:
    VkInstance instance;
    VkDebugUtilsMessengerEXT debugMessenger = VK_NULL_HANDLE;

    VulkanInstance();

    void createVulkanInstance();

private:
    static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
        VkDebugUtilsMessageTypeFlagsEXT messageType, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, void* pUserData);

};


#endif