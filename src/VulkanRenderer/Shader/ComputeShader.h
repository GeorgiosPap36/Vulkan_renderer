#ifndef COMPUTE_SHADER_H
#define COMPUTE_SHADER_H

#include <array>

#include "Shader.h"
#include "../Pipeline/ComputePipeline.h"

class ComputeShader : public Shader {

public:
    ComputePipeline computePipeline;
    std::array<VkDescriptorSet, MAX_FRAMES_IN_FLIGHT> descriptorSets;

    ComputeShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char* shaderPath);

    virtual void recordCommands(VkCommandBuffer &cb, uint32_t frameIndex) = 0;

    virtual void recordPostProcessingCommands(VkCommandBuffer &cb, uint32_t frameIndex, VkImageView swapChainStorageView) = 0;

    virtual bool isPostProcessing() = 0;

    virtual void createDescriptorSets(const VkDevice &device, const VkDescriptorPool &descriptorPool) = 0;

    virtual void results(uint32_t frameIndex) = 0;

    void cleanUp(const VkDevice &device, const VmaAllocator &allocator) override;
};


#endif
