#pragma once

#include <vulkan/vulkan.h>

#include "vk_mem_alloc.h"

struct ShaderDataBuffer {
    VmaAllocation allocation = VK_NULL_HANDLE;
    VmaAllocationInfo allocationInfo {};
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceAddress deviceAddress {};
};