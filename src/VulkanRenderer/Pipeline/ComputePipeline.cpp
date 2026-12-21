#include "ComputePipeline.h"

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

void ComputePipeline::createComputePipeline(const VkDevice &device, const VkFormat &imageFormat, const VkFormat &depthFormat, VkShaderModule &shaderModule,
    uint32_t pushConstantSize) {


}