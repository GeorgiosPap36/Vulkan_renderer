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