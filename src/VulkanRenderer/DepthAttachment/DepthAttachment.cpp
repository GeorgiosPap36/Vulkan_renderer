#include "DepthAttachment.h"

#include <vector>

#include <volk.h>

#include "../VulkanConfig.h"
#include "../Helper/HelperMethods.h"

DepthAttachment::DepthAttachment() : depthImage(nullptr), depthImageView(nullptr), depthImageAllocation(nullptr), depthImageCI() {
}

void DepthAttachment::createDepthAttachment(const VkPhysicalDevice &physicalDevice, const VkDevice &device, const VmaAllocator &allocator) {

    std::vector<VkFormat> depthFormatList = {VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT};
    for (VkFormat& format : depthFormatList) {
        VkFormatProperties2 formatProperties {.sType = VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_2};
        vkGetPhysicalDeviceFormatProperties2(physicalDevice, format, &formatProperties);
        if (formatProperties.formatProperties.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT) {
            depthFormat = format;
            break;
        }
    }

    depthImageCI = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = depthFormat,
        .extent {.width = WIDTH, .height = HEIGHT, .depth = 1},
        .mipLevels = 1,
        .arrayLayers = 1,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
    };
    VmaAllocationCreateInfo allocationCI {
        .flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT,
        .usage = VMA_MEMORY_USAGE_AUTO
    };

    HelperMethods::chk(vmaCreateImage(allocator, &depthImageCI, &allocationCI, &depthImage, &depthImageAllocation, nullptr));

    VkImageViewCreateInfo depthImageViewCI {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = depthImage,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = depthFormat,
        .subresourceRange {.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT, .levelCount =  1, .layerCount = 1}
    };
    HelperMethods::chk(vkCreateImageView(device, &depthImageViewCI, nullptr, &depthImageView));
}
