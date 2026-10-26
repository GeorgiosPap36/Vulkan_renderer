#ifndef COMMAND_POOL_H
#define COMMAND_POOL_H

#include <array>

#include <vulkan/vulkan.h>
#include <volk.h>

#include "../VulkanConfig.h"
#include "../../Shaders/TutorialShader.h"
#include "../Shader/ShaderStructs.h"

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
        VkPipeline &pipeline, VkPipelineLayout &pipelineLayout,
        VkBuffer &vBuffer, VkDeviceSize &vBufferSize,
        uint32_t indexCount, VkDescriptorSet &descriptorSetTex,
        ShaderDataBuffer &shaderDataBuffer);

    void recordCommands(uint32_t &frameIndex,
    VkImage &swapChainImage, VkImageView &swapChainImageView,
    VkImage &depthImage, VkImageView &depthImageView,
    std::vector<Shader> &shaders, std::vector<Model> &models,
    ShaderDataBuffer &shaderDataBuffer);

    void submitCommands(uint32_t &frameIndex, const VkQueue &queue, const VkSemaphore &imageAcquireSemaphore,
        const VkSemaphore &renderCompleteSemaphore, const VkFence &fence) const;
};


#endif
