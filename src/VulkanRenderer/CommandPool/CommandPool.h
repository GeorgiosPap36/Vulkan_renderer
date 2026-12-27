#ifndef COMMAND_POOL_H
#define COMMAND_POOL_H

#include <array>
#include <unordered_map>

#include <vulkan/vulkan.h>
#include <volk.h>

#include "../VulkanConfig.h"
#include "../Shader/GraphicsShader.h"
#include "../Shader/ComputeShader.h"
#include "../Shader/ShaderStructs.h"
#include "../Model/GameObject.h"
#include "../Helper/HelperMethods.h"

class CommandPool {

public:
    VkCommandPool commandPool;
    std::array<VkCommandBuffer, MAX_FRAMES_IN_FLIGHT> commandBuffers {};
    VkCommandBuffer cb;

    CommandPool();

    void createCommandPool(const VkDevice &device, const uint32_t &queueFamily);

    void recordCommands(uint32_t &frameIndex,
        VkImage &swapChainImage, VkImageView &swapChainImageView,
        VkImage &depthImage, VkImageView &depthImageView,
        std::unordered_map<GraphicsShader*, std::vector<GameObject*>> &shaderMap,
        std::vector<ComputeShader*> &computeShaders);

    void submitCommands(uint32_t &frameIndex, const VkQueue &queue, const VkSemaphore &imageAcquireSemaphore,
        const VkSemaphore &renderCompleteSemaphore, const VkFence &fence) const;
};


#endif
