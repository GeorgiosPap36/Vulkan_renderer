#include "Shader.h"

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

void Shader::updateShaderData(const std::array<ShaderDataBuffer, MAX_FRAMES_IN_FLIGHT> &shaderDataBuffers, const uint32_t frameIndex, const glm::vec3 camPos) {
    shaderData.projection = glm::perspective(glm::radians(45.0f), static_cast<float>(WIDTH) / static_cast<float>(HEIGHT), 0.1f, 32.0f);
    shaderData.view = glm::translate(glm::mat4(1.0f), camPos);
    for (auto i = 0; i < 3; i++) {
        auto instancePos = glm::vec3(static_cast<float>(i - 1) * 3.0f, 0.0f, 0.0f);
        shaderData.model[i] = glm::translate(glm::mat4(1.0f), instancePos);
    }
    memcpy(shaderDataBuffers[frameIndex].allocationInfo.pMappedData, &shaderData, sizeof(ShaderData));
}