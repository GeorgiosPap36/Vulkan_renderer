#ifndef DEPTH_ATTACHMENT_H
#define DEPTH_ATTACHMENT_H

#include <vulkan/vulkan.h>

#include "vk_mem_alloc.h"

class DepthAttachment {

public:
    VkImage depthImage;
    VkFormat depthFormat = VK_FORMAT_UNDEFINED;
    VkImageView depthImageView;
    VmaAllocation depthImageAllocation;
    VkImageCreateInfo depthImageCI;

    DepthAttachment();

    void createDepthAttachment(const VkPhysicalDevice &physicalDevice, const VkDevice &device, const VmaAllocator &allocator);
};


#endif