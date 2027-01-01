#include "SynchronizationObjects.h"

#include <volk.h>

SynchronizationObjects::SynchronizationObjects() : semaphoreCI() {
}

void SynchronizationObjects::createFencesAndSemaphores(const VkDevice &device, const std::vector<VkImage> &swapChainImages) {

    semaphoreCI = {
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO
    };
    VkFenceCreateInfo fenceCI{
        .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
        .flags = VK_FENCE_CREATE_SIGNALED_BIT
    };
    for (auto i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        HelperMethods::chk(vkCreateFence(device, &fenceCI, nullptr, &fences[i]));
        HelperMethods::chk(vkCreateSemaphore(device, &semaphoreCI, nullptr, &imageAcquiredSemaphores[i]));
    }
    renderCompleteSemaphores.resize(swapChainImages.size());
    for (auto& semaphore : renderCompleteSemaphores) {
        HelperMethods::chk(vkCreateSemaphore(device, &semaphoreCI, nullptr, &semaphore));
    }
}

void SynchronizationObjects::waitOnFence(const VkDevice &device) const {
    HelperMethods::chk(vkWaitForFences(device, 1, &fences[frameIndex], true, UINT64_MAX));
    HelperMethods::chk(vkResetFences(device, 1, &fences[frameIndex]));
}
