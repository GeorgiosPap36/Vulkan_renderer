#ifndef SYNCHRONIZATION_OBJECTS_H
#define SYNCHRONIZATION_OBJECTS_H

#include <vector>
#include <array>

#include <vulkan/vulkan.h>
#include <volk.h>

#include "../VulkanConfig.h"
#include "../Helper/HelperMethods.h"


class SynchronizationObjects {

public:
    uint32_t frameIndex = 0;
    uint32_t imageIndex = 0;
    std::array<VkFence, MAX_FRAMES_IN_FLIGHT> fences {};
    std::array<VkSemaphore, MAX_FRAMES_IN_FLIGHT> imageAcquiredSemaphores {};
    std::vector<VkSemaphore> renderCompleteSemaphores;
    VkSemaphoreCreateInfo semaphoreCI;

    SynchronizationObjects();

    void createFencesAndSemaphores(const VkDevice &device, const std::vector<VkImage> &swapChainImages);

    void waitOnFence(const VkDevice &device) const;

};


#endif