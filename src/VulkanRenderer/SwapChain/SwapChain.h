#ifndef SWAP_CHAIN_H
#define SWAP_CHAIN_H

#include <vector>

#include <vulkan/vulkan.h>

#include "vk_mem_alloc.h"
#include "../Helper/HelperMethods.h"

class SwapChain {

public:
    VkSwapchainKHR swapChain;
    std::vector<VkImage> swapChainImages {};
    std::vector<VkImageView> swapChainImageViews;

    // OffScreen Image used for post-processing
    VkImage offScreenImage;
    VkImageView offScreenImageView;
    VmaAllocation offScreenImageAllocation;

    const VkFormat imageFormat = VK_FORMAT_B8G8R8A8_SRGB;
    VkSwapchainCreateInfoKHR swapChainCI;
    uint32_t imageCount = 0;
    uint32_t imageIndex = 0;

    static bool updateSwapChain ;

    SwapChain();

    void createSwapChain(const VkSurfaceKHR &surface, const VkDevice &device, const VkSurfaceCapabilitiesKHR &surfaceCaps);
    void acquireNextImage(const VkDevice &device, const VkSemaphore &imageAcquiredSemaphore);
    void presentImage(VkSemaphore &renderCompleteSemaphore, const VkQueue &queue);
    void recreateSwapChain(const VkSurfaceKHR &surface, const uint32_t &deviceIndex, const std::vector<VkPhysicalDevice> &devices, const VkDevice &device, VkSurfaceCapabilitiesKHR &surfaceCaps,
        const VmaAllocator &allocator, VkImage &depthImage, const VkFormat &depthFormat, VkImageView &depthImageView, VmaAllocation &depthImageAllocation, VkImageCreateInfo &depthImageCI,
        std::vector<VkSemaphore> &renderCompleteSemaphores, const VkSemaphoreCreateInfo &semaphoreCI);
    void createOffScreenImage(const VmaAllocator &allocator, const VkDevice &device);
    void destroyOffScreenImage(const VmaAllocator &allocator, const VkDevice &device);

private:
    static void chkSwapChain(VkResult result);

};


#endif