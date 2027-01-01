#define VMA_IMPLEMENTATION
#include "Allocator.h"

#include <volk.h>

Allocator::Allocator() : allocator(nullptr) {
}

void Allocator::createVmaAllocator(const VkInstance &instance, const VkDevice &device, const VkPhysicalDevice &physicalDevice) {
    VmaVulkanFunctions vkFunctions {
        .vkGetInstanceProcAddr = vkGetInstanceProcAddr,
        .vkGetDeviceProcAddr = vkGetDeviceProcAddr,
        .vkCreateImage = vkCreateImage
    };

    VmaAllocatorCreateInfo vmaAllocatorCI {
        .flags = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT,
        .physicalDevice = physicalDevice,
        .device = device,
        .pVulkanFunctions = &vkFunctions,
        .instance = instance,
    };

    HelperMethods::chk(vmaCreateAllocator(&vmaAllocatorCI, &allocator));
}
