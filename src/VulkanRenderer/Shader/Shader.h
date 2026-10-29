#ifndef VULKAN_RENDERER_SHADER_H
#define VULKAN_RENDERER_SHADER_H

#include <volk.h>

#include "slang/slang.h"
#include "slang/slang-com-ptr.h"

#include "../Shader/ShaderStructs.h"
#include "../GraphicsPipeline/GraphicsPipeline.h"
#include "../Model/GameObject.h"
#include "../Helper/HelperMethods.h"

class Shader {

public:
    virtual ~Shader() = default;

    VkShaderModule shaderModule = VK_NULL_HANDLE;
    GraphicsPipeline graphicsPipeline;
    std::array<ShaderDataBuffer, MAX_FRAMES_IN_FLIGHT> shaderDataBuffers {};

    Shader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char* shaderPath);
    Shader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const VmaAllocator &allocator, const size_t &shaderDataSize, const char* shaderPath);

    void loadShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char* shaderPath);

    void createShaderBuffers(const VkDevice &device, const VmaAllocator &allocator, const size_t &shaderDataSize);

    virtual void recordCommands(VkCommandBuffer &cb, const std::vector<GameObject*> &gameObjects, uint32_t frameIndex);
    virtual std::vector<VkDescriptorSetLayoutBinding> getLayoutBindings();

    void cleanUp(const VkDevice &device, const VmaAllocator &allocator);
};


#endif