#ifndef GRAPHICS_PIPELINE_H
#define GRAPHICS_PIPELINE_H

#include <vector>

#include <vulkan/vulkan.h>
#include <volk.h>

#include "../VulkanConfig.h"
#include "../Helper/HelperMethods.h"

#include "../Model/Model.h"

class GraphicsPipeline {

public:
    VkPipelineLayout pipelineLayout;
    VkPipeline pipeline;
    VkDescriptorSetLayout descriptorSetLayout;

    GraphicsPipeline();

    void createDescriptorSetLayout(const VkDevice &device, const std::vector<VkDescriptorSetLayoutBinding> &layoutBindings);
    void createGraphicsPipeline(const VkDevice &device, const VkFormat &imageFormat, const VkFormat &depthFormat, VkShaderModule &shaderModule, uint32_t pushConstantSize);
};


#endif