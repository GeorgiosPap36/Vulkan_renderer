#ifndef VULKAN_RENDERER_SHADER_H
#define VULKAN_RENDERER_SHADER_H

#include <volk.h>

#include "slang/slang.h"
#include "slang/slang-com-ptr.h"

#include "../Shader/ShaderStructs.h"
#include "../GraphicsPipeline/GraphicsPipeline.h"
#include "../Helper/HelperMethods.h"

class Shader {

public:
    VkShaderModule shaderModule = VK_NULL_HANDLE;
    GraphicsPipeline graphicsPipeline;

    Shader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char* shaderPath);

    void loadShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char* shaderPath);
};


#endif