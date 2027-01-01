#ifndef COMPUTE_PIPELINE_H
#define COMPUTE_PIPELINE_H

#include <vector>

#include <vulkan/vulkan.h>

#include "../Helper/HelperMethods.h"

class ComputePipeline {

public:
    VkPipelineLayout pipelineLayout;
    VkPipeline pipeline;
    VkDescriptorSetLayout descriptorSetLayout;

    ComputePipeline();

    void createDescriptorSetLayout(const VkDevice &device, const std::vector<VkDescriptorSetLayoutBinding> &layoutBindings);
    void createComputePipeline(const VkDevice &device, const VkShaderModule &shaderModule, uint32_t pushConstantSize);
};


#endif
