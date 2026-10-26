#ifndef DEPTH_ATTACHMENT_H
#define DEPTH_ATTACHMENT_H

#include <vector>

#include <vulkan/vulkan.h>
#include <volk.h>

#include "vk_mem_alloc.h"
#include "../VulkanConfig.h"

#include "../Helper/HelperMethods.h"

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