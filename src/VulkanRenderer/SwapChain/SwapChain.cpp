#include "SwapChain.h"

#include <iostream>

#include <volk.h>

#include "../VulkanConfig.h"

bool SwapChain::updateSwapChain = false;

SwapChain::SwapChain() : swapChain(nullptr), swapChainCI() {
}

void SwapChain::createSwapChain(const VkSurfaceKHR &surface, const VkDevice &device, const VkSurfaceCapabilitiesKHR &surfaceCaps) {

    VkExtent2D swapChainExtent = surfaceCaps.currentExtent;
    if (surfaceCaps.currentExtent.width == 0xFFFFFFFF) {
        swapChainExtent = {
            .width = WIDTH,
            .height = HEIGHT
        };
    }

    VkPresentModeKHR presentMode = VK_PRESENT_MODE_IMMEDIATE_KHR;
    if (VSYNC) {
        presentMode = VK_PRESENT_MODE_FIFO_KHR;
    }

    swapChainCI = {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .surface = surface,
        .minImageCount = surfaceCaps.minImageCount,
        .imageFormat = imageFormat,
        .imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR,
        .imageExtent {.width = swapChainExtent.width, .height = swapChainExtent.height},
        .imageArrayLayers = 1,
        .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
        .preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
        .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode = presentMode
    };

    HelperMethods::chk(vkCreateSwapchainKHR(device, &swapChainCI, nullptr, &swapChain));

    HelperMethods::chk(vkGetSwapchainImagesKHR(device, swapChain, &imageCount, nullptr));

    swapChainImages.resize(imageCount);
    HelperMethods::chk(vkGetSwapchainImagesKHR(device, swapChain, &imageCount, swapChainImages.data()));
    swapChainImageViews.resize(imageCount);

    for (uint32_t i = 0; i < imageCount; i++) {
        VkImageViewCreateInfo viewCI{
            .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
            .image = swapChainImages[i],
            .viewType = VK_IMAGE_VIEW_TYPE_2D,
            .format = imageFormat,
            .subresourceRange = {.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .levelCount = 1, .layerCount = 1}
        };
        HelperMethods::chk(vkCreateImageView(device, &viewCI, nullptr, &swapChainImageViews[i]));
    }
}

void SwapChain::acquireNextImage(const VkDevice &device, const VkSemaphore &imageAcquiredSemaphore) {
    chkSwapChain(vkAcquireNextImageKHR(device, swapChain, UINT64_MAX, imageAcquiredSemaphore, VK_NULL_HANDLE, &imageIndex));
}

void SwapChain::presentImage(VkSemaphore &renderCompleteSemaphore, const VkQueue &queue) {
    VkPresentInfoKHR presentInfo{
        .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &renderCompleteSemaphore,
        .swapchainCount = 1,
        .pSwapchains = &swapChain,
        .pImageIndices = &imageIndex
    };
    chkSwapChain(vkQueuePresentKHR(queue, &presentInfo));
}

void SwapChain::recreateSwapChain(const VkSurfaceKHR &surface, const uint32_t &deviceIndex, const std::vector<VkPhysicalDevice> &devices, const VkDevice &device, VkSurfaceCapabilitiesKHR &surfaceCaps,
        const VmaAllocator &allocator, VkImage &depthImage, const VkFormat &depthFormat, VkImageView &depthImageView, VmaAllocation &depthImageAllocation, VkImageCreateInfo &depthImageCI,
        std::vector<VkSemaphore> &renderCompleteSemaphores, const VkSemaphoreCreateInfo &semaphoreCI) {

    if (updateSwapChain) {
        updateSwapChain = false;
        HelperMethods::chk(vkDeviceWaitIdle(device));
        HelperMethods::chk(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(devices[deviceIndex], surface, &surfaceCaps));
        swapChainCI.oldSwapchain = swapChain;
        swapChainCI.imageExtent = { .width = WIDTH, .height = HEIGHT };
        HelperMethods::chk(vkCreateSwapchainKHR(device, &swapChainCI, nullptr, &swapChain));
        for (auto i = 0; i < imageCount; i++) {
            vkDestroyImageView(device, swapChainImageViews[i], nullptr);
        }
        HelperMethods::chk(vkGetSwapchainImagesKHR(device, swapChain, &imageCount, nullptr));
        swapChainImages.resize(imageCount);
        HelperMethods::chk(vkGetSwapchainImagesKHR(device, swapChain, &imageCount, swapChainImages.data()));
        swapChainImageViews.resize(imageCount);
        for (auto i = 0; i < imageCount; i++) {
            VkImageViewCreateInfo viewCI{
                .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
                .image = swapChainImages[i],
                .viewType = VK_IMAGE_VIEW_TYPE_2D,
                .format = imageFormat,
                .subresourceRange = {.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .levelCount = 1, .layerCount = 1}
            };
            HelperMethods::chk(vkCreateImageView(device, &viewCI, nullptr, &swapChainImageViews[i]));
        }
        for (auto& semaphore : renderCompleteSemaphores) {
            vkDestroySemaphore(device, semaphore, nullptr);
        }
        renderCompleteSemaphores.resize(imageCount);
        for (auto& semaphore : renderCompleteSemaphores) {
            HelperMethods::chk(vkCreateSemaphore(device, &semaphoreCI, nullptr, &semaphore));
        }
        vkDestroySwapchainKHR(device, swapChainCI.oldSwapchain, nullptr);
        vmaDestroyImage(allocator, depthImage, depthImageAllocation);
        vkDestroyImageView(device, depthImageView, nullptr);
        depthImageCI.extent = { .width = WIDTH, .height = HEIGHT, .depth = 1 };
        VmaAllocationCreateInfo allocCI{
            .flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT,
            .usage = VMA_MEMORY_USAGE_AUTO
        };
        HelperMethods::chk(vmaCreateImage(allocator, &depthImageCI, &allocCI, &depthImage, &depthImageAllocation, nullptr));
        VkImageViewCreateInfo viewCI{
            .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
            .image = depthImage,
            .viewType = VK_IMAGE_VIEW_TYPE_2D,
            .format = depthFormat,
            .subresourceRange = {.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT, .levelCount = 1, .layerCount = 1 }
        };
        HelperMethods::chk(vkCreateImageView(device, &viewCI, nullptr, &depthImageView));

        destroyOffScreenImage(allocator, device);
        createOffScreenImage(allocator, device);
    }
}

void SwapChain::createOffScreenImage(const VmaAllocator &allocator, const VkDevice &device) {
    VkExtent2D extent = swapChainCI.imageExtent;

    VkImageCreateInfo imageCI{
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = VK_FORMAT_R8G8B8A8_UNORM,
        .extent = { .width = extent.width, .height = extent.height, .depth = 1 },
        .mipLevels = 1,
        .arrayLayers = 1,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .tiling = VK_IMAGE_TILING_OPTIMAL,
        .usage = VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
    };

    VmaAllocationCreateInfo allocCI{
        .flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT,
        .usage = VMA_MEMORY_USAGE_AUTO
    };

    HelperMethods::chk(vmaCreateImage(allocator, &imageCI, &allocCI, &offScreenImage, &offScreenImageAllocation, nullptr));

    VkImageViewCreateInfo viewCI{
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = offScreenImage,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = VK_FORMAT_R8G8B8A8_UNORM,
        .subresourceRange = {
            .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1
        }
    };
    HelperMethods::chk(vkCreateImageView(device, &viewCI, nullptr, &offScreenImageView));
}

void SwapChain::destroyOffScreenImage(const VmaAllocator &allocator, const VkDevice &device) {
    if (offScreenImageView != VK_NULL_HANDLE) {
        vkDestroyImageView(device, offScreenImageView, nullptr);
        offScreenImageView = VK_NULL_HANDLE;
    }
    if (offScreenImage != VK_NULL_HANDLE) {
        vmaDestroyImage(allocator, offScreenImage, offScreenImageAllocation);
        offScreenImage = VK_NULL_HANDLE;
        offScreenImageAllocation = VK_NULL_HANDLE;
    }
}

void SwapChain::chkSwapChain(const VkResult result) {
    if (result < VK_SUCCESS) {
        if (result == VK_ERROR_OUT_OF_DATE_KHR) {
            updateSwapChain = true;
            return;
        }
        std::cerr << "Vulkan call returned an error (" << result << ")\n";
        exit(result);
    }
}
