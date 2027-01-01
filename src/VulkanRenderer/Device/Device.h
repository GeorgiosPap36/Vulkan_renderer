#ifndef DEVICE_H
#define DEVICE_H

#include <vector>

#include <vulkan/vulkan.h>

#include "../Helper/HelperMethods.h"

class Device {

public:
    const uint32_t deviceIndex = 0;
    std::vector<VkPhysicalDevice> devices;
    VkDevice device;
    VkPhysicalDevice physicalDevice;
    VkQueue queue;
    VkSurfaceCapabilitiesKHR surfaceCaps {};
    uint32_t queueFamily = 0;

    Device();

    void chooseDeviceAndQueue(VkInstance &instance, VkSurfaceKHR &surface);
};


#endif