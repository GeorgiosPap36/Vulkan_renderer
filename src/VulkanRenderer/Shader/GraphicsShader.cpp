#include "GraphicsShader.h"

GraphicsShader::GraphicsShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char *shaderPath)
    : Shader(device, slangSession, shaderPath) {

}

void GraphicsShader::cleanUp(const VkDevice &device, const VmaAllocator &allocator) {
    Shader::cleanUp(device, allocator);

    // Destroy pipelines
    vkDestroyPipeline(device, graphicsPipeline.pipeline, nullptr);
    vkDestroyPipelineLayout(device, graphicsPipeline.pipelineLayout, nullptr);

    vkDestroyDescriptorSetLayout(device, graphicsPipeline.descriptorSetLayout, nullptr);
}
