#ifndef COMPUTE_PIPELINE_H
#define COMPUTE_PIPELINE_H

#include <vector>

#include <vulkan/vulkan.h>
#include <volk.h>

#include "../VulkanConfig.h"
#include "../Helper/HelperMethods.h"

#include "../Model/Model.h"

class ComputePipeline {

public:
    VkPipelineLayout pipelineLayout;
    VkPipeline pipeline;
    VkDescriptorSetLayout descriptorSetLayout;

    ComputePipeline();

    void createDescriptorSetLayout(const VkDevice &device, const std::vector<VkDescriptorSetLayoutBinding> &layoutBindings);
    void createComputePipeline(const VkDevice &device, const VkFormat &imageFormat, const VkFormat &depthFormat, VkShaderModule &shaderModule, uint32_t pushConstantSize);
};


#endif
