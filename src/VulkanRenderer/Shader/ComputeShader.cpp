#include "ComputeShader.h"

ComputeShader::ComputeShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char *shaderPath)
    : Shader(device, slangSession, shaderPath) {

}

void ComputeShader::cleanUp(const VkDevice &device, const VmaAllocator &allocator) {
    Shader::cleanUp(device, allocator);

    // Destroy pipelines
    vkDestroyPipeline(device, computePipeline.pipeline, nullptr);
    vkDestroyPipelineLayout(device, computePipeline.pipelineLayout, nullptr);

    vkDestroyDescriptorSetLayout(device, computePipeline.descriptorSetLayout, nullptr);
}
