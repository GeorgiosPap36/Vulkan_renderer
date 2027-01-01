#include "ComputePipeline.h"

#include <volk.h>

#include "../Model/Model.h"

ComputePipeline::ComputePipeline() : pipelineLayout(nullptr), pipeline(nullptr), descriptorSetLayout(nullptr) {

}

void ComputePipeline::createDescriptorSetLayout(const VkDevice &device, const std::vector<VkDescriptorSetLayoutBinding> &layoutBindings) {

    // descriptorCount is greater than 1, if we bind multiple resources in a single binding
    // e.g. if we have Sampler2D textures[3] (descriptorCound would be 3).

    VkDescriptorSetLayoutCreateInfo descLayoutCI{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .bindingCount = static_cast<uint32_t>(layoutBindings.size()),
        .pBindings = layoutBindings.data()
    };
    HelperMethods::chk(vkCreateDescriptorSetLayout(device, &descLayoutCI, nullptr, &descriptorSetLayout));
}

void ComputePipeline::createComputePipeline(const VkDevice &device, const VkShaderModule &shaderModule, uint32_t pushConstantSize) {

    VkPipelineLayoutCreateInfo pipelineLayoutCI{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .setLayoutCount = (descriptorSetLayout != VK_NULL_HANDLE) ? 1u : 0u,
        .pSetLayouts = (descriptorSetLayout != VK_NULL_HANDLE) ? &descriptorSetLayout : nullptr,
        .pushConstantRangeCount = 0,
        .pPushConstantRanges = nullptr
    };

    VkPushConstantRange pushConstantRange{};
    if (pushConstantSize > 0) {
        pushConstantRange.stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;
        pushConstantRange.offset = 0;
        pushConstantRange.size = pushConstantSize;
        pipelineLayoutCI.pushConstantRangeCount = 1;
        pipelineLayoutCI.pPushConstantRanges = &pushConstantRange;
    }

    HelperMethods::chk(vkCreatePipelineLayout(device, &pipelineLayoutCI, nullptr, &pipelineLayout));

    VkPipelineShaderStageCreateInfo stageCI{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
        .stage = VK_SHADER_STAGE_COMPUTE_BIT,
        .module = shaderModule,
        .pName = "main"
    };

    VkComputePipelineCreateInfo computePipelineCI{
        .sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,
        .stage = stageCI,
        .layout = pipelineLayout
    };

    HelperMethods::chk(vkCreateComputePipelines(device, VK_NULL_HANDLE, 1, &computePipelineCI, nullptr, &pipeline));
}