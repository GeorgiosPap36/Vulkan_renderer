#ifndef VULKAN_RENDERER_SHADER_H
#define VULKAN_RENDERER_SHADER_H

#include <volk.h>

#include "slang/slang.h"
#include "slang/slang-com-ptr.h"

#include "../Shader/ShaderStructs.h"
#include "../Pipeline//GraphicsPipeline.h"
#include "../Model/GameObject.h"
#include "../Helper/HelperMethods.h"

class Shader {

public:
    virtual ~Shader() = default;

    VkShaderModule shaderModule = VK_NULL_HANDLE;

    Shader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char* shaderPath);

    void loadShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char* shaderPath);

    void createShaderBuffers(const VkDevice &device, const VmaAllocator &allocator,
        std::array<ShaderDataBuffer, MAX_FRAMES_IN_FLIGHT> &shaderDataBuffers, const size_t &shaderDataSize);

    virtual void updateShaderData(uint32_t frameIndex, glm::vec3 camPos) = 0;

    virtual void recordCommands(VkCommandBuffer &cb, const std::vector<GameObject*> &gameObjects, uint32_t frameIndex) = 0;

    virtual void createDescriptorSet(const VkDevice &device, const VkDescriptorPool &descriptorPool, GameObject &gameObject, uint32_t frameIndex) = 0;

    virtual std::vector<VkDescriptorSetLayoutBinding> getLayoutBindings() = 0;
    virtual std::vector<VkDescriptorPoolSize> getPoolSizes() = 0;

    virtual void cleanUp(const VkDevice &device, const VmaAllocator &allocator);
};


#endif