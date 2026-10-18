#ifndef GRAPHICS_PIPELINE_H
#define GRAPHICS_PIPELINE_H

#include <vector>

#include <vulkan/vulkan.h>
#include <volk.h>

#include "VulkanConfig.h"
#include "Helper/HelperMethods.h"

#include "../Model/Model.h"

class GraphicsPipeline {

public:
    VkPipelineLayout pipelineLayout;
    VkPipeline pipeline;

    GraphicsPipeline();

    void createGraphicsPipeline(VkDevice &device, const VkFormat &imageFormat, VkFormat &depthFormat,
        VkDescriptorSetLayout &descriptorSetLayoutTex, VkShaderModule &shaderModule);
};


#endif