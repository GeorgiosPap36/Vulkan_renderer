#include "Device.h"

#include <iostream>

#include <volk.h>

Device::Device() : device(nullptr), physicalDevice(nullptr), queue(nullptr) {
}

void Device::chooseDeviceAndQueue(VkInstance &instance, VkSurfaceKHR &surface) {

    // Choose physical device
    uint32_t deviceCount = 0;
    HelperMethods::chk(vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr));

    devices.resize(deviceCount);

    std::cout << "Found: " << deviceCount << " devices" << std::endl;
    HelperMethods::chk(vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data()));

    VkPhysicalDeviceProperties2 deviceProperties = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2
    };
    vkGetPhysicalDeviceProperties2(devices[deviceIndex], &deviceProperties);
    std::cout << "Selected device: " << deviceProperties.properties.deviceName <<  std::endl;

    // Check surface capabilities
    HelperMethods::chk(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(devices[deviceIndex], surface, &surfaceCaps));

    const bool swapChainSupportsStorage = (surfaceCaps.supportedUsageFlags & VK_IMAGE_USAGE_STORAGE_BIT) != 0;

    if (!swapChainSupportsStorage) {
        std::cerr << "Warning: swapChain does not support VK_IMAGE_USAGE_STORAGE_BIT" << std::endl;
    }

    // Choose queueFamily
    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(devices[deviceIndex], &queueFamilyCount, nullptr);
    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(devices[deviceIndex], &queueFamilyCount, queueFamilies.data());

    // Find the first queueFamily, in our device, that supports graphics and compute operations
    const VkQueueFlags requiredFlags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    for (size_t i = 0; i < queueFamilies.size(); i++) {
        if ((queueFamilies[i].queueFlags & requiredFlags) == requiredFlags) {
            queueFamily = i;
            break;
        }
    }

    HelperMethods::chk(glfwGetPhysicalDevicePresentationSupport(instance, devices[deviceIndex], queueFamily));

    const float queuePriorities = 1.0f;
    VkDeviceQueueCreateInfo queueCI {
        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
        .queueFamilyIndex = queueFamily,
        .queueCount = 1,
        .pQueuePriorities = &queuePriorities
    };

    const std::vector<const char*> deviceExtensions { VK_KHR_SWAPCHAIN_EXTENSION_NAME };

    // Enable device features
    VkPhysicalDeviceVulkan12Features enabledVk12Features {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
        .descriptorIndexing = true,
        .shaderSampledImageArrayNonUniformIndexing = true,
        .descriptorBindingVariableDescriptorCount = true,
        .runtimeDescriptorArray = true,
        .bufferDeviceAddress = true
    };

    VkPhysicalDeviceVulkan13Features enabledVk13Features {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
        .pNext = &enabledVk12Features,
        .synchronization2 = true,
        .dynamicRendering = true
    };

    VkPhysicalDeviceFeatures enabledVk10Features {
        .samplerAnisotropy = VK_TRUE
    };

    // Create device info
    VkDeviceCreateInfo deviceCI {
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext = &enabledVk13Features,
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &queueCI,
        .enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size()),
        .ppEnabledExtensionNames = deviceExtensions.data(),
        .pEnabledFeatures = &enabledVk10Features
    };

    // Create device
    HelperMethods::chk(vkCreateDevice(devices[deviceIndex], &deviceCI, nullptr, &device));
    // Get queue
    vkGetDeviceQueue(device, queueFamily, 0, &queue);

    physicalDevice = devices[deviceIndex];
}
