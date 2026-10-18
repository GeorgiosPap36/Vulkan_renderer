#pragma once

#include <vulkan/vulkan.h>

#include "../VulkanRenderer/Allocator.h"

struct ShaderDataBuffer {
    VmaAllocation allocation = VK_NULL_HANDLE;
    VmaAllocationInfo allocationInfo {};
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceAddress deviceAddress {};
};