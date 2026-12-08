#include "Shader.h"

Shader::Shader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char *shaderPath) {
    loadShader(device, slangSession, shaderPath);
}

void Shader::loadShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char* shaderPath) {
    const Slang::ComPtr<slang::IModule> slangModule{
        slangSession->loadModuleFromSource("triangle", shaderPath, nullptr, nullptr)
    };
    Slang::ComPtr<ISlangBlob> spirv;
    slangModule->getTargetCode(0, spirv.writeRef());

    const VkShaderModuleCreateInfo shaderModuleCI{
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .codeSize = spirv->getBufferSize(),
        .pCode = (uint32_t*)spirv->getBufferPointer()
    };
    HelperMethods::chk(vkCreateShaderModule(device, &shaderModuleCI, nullptr, &shaderModule));
}

void Shader::createShaderBuffers(const VkDevice &device, const VmaAllocator &allocator,
        std::array<ShaderDataBuffer, MAX_FRAMES_IN_FLIGHT> &shaderDataBuffers, const size_t &shaderDataSize) {

    for (auto i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        VkBufferCreateInfo uBufferCI{
            .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
            .size = shaderDataSize,
            .usage = VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT | VK_BUFFER_USAGE_STORAGE_BUFFER_BIT
        };
        VmaAllocationCreateInfo uBufferAllocCI{
            .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_ALLOW_TRANSFER_INSTEAD_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
            .usage = VMA_MEMORY_USAGE_AUTO
        };
        HelperMethods::chk(vmaCreateBuffer(allocator, &uBufferCI, &uBufferAllocCI, &shaderDataBuffers[i].buffer, &shaderDataBuffers[i].allocation, &shaderDataBuffers[i].allocationInfo));

        VkBufferDeviceAddressInfo uBufferBdaInfo{
            .sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,
            .buffer = shaderDataBuffers[i].buffer
        };
        shaderDataBuffers[i].deviceAddress = vkGetBufferDeviceAddress(device, &uBufferBdaInfo);
    }
}

void Shader::updateShaderData(const uint32_t frameIndex, const glm::vec3 camPos) {
}

void Shader::recordCommands(VkCommandBuffer &cb, const std::vector<GameObject*> &gameObjects, uint32_t frameIndex) {

}

void Shader::createDescriptorSet(const VkDevice &device, const VkDescriptorPool &descriptorPool, GameObject &gameObject, uint32_t frameIndex) {

}

std::vector<VkDescriptorSetLayoutBinding> Shader::getLayoutBindings() {
    return std::vector<VkDescriptorSetLayoutBinding>();
}

std::vector<VkDescriptorPoolSize> Shader::getPoolSizes() {
    return std::vector<VkDescriptorPoolSize>();
}

void Shader::cleanUp(const VkDevice &device, const VmaAllocator &allocator) {
    vkDestroyShaderModule(device, shaderModule, nullptr);

    // Destroy pipelines
    vkDestroyPipeline(device, graphicsPipeline.pipeline, nullptr);
    vkDestroyPipelineLayout(device, graphicsPipeline.pipelineLayout, nullptr);

    vkDestroyDescriptorSetLayout(device, graphicsPipeline.descriptorSetLayout, nullptr);
}
