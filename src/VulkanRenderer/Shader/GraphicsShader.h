#ifndef GRAPHICS_SHADER_H
#define GRAPHICS_SHADER_H

#include "Shader.h"

class GraphicsShader : public Shader {

public:
    GraphicsPipeline graphicsPipeline;

    GraphicsShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char* shaderPath);

    virtual void recordCommands(VkCommandBuffer &cb, const std::vector<GameObject*> &gameObjects, uint32_t frameIndex) = 0;

    virtual void createDescriptorSet(const VkDevice &device, const VkDescriptorPool &descriptorPool, GameObject &gameObject) = 0;

    void cleanUp(const VkDevice &device, const VmaAllocator &allocator) override;
};


#endif
