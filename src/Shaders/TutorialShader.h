#ifndef TUTORIAL_SHADER_H
#define TUTORIAL_SHADER_H

#include <volk.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "slang/slang.h"
#include "slang/slang-com-ptr.h"

#include "../VulkanRenderer/Shader/ShaderStructs.h"
#include "../VulkanRenderer/Shader/Shader.h"
#include "../VulkanRenderer/VulkanConfig.h"
#include "../VulkanRenderer/Helper/HelperMethods.h"
#include "../VulkanRenderer/Model/GameObject.h"


struct alignas(16) ShaderData {
    glm::mat4 model[3];
    glm::vec4 lightPos{ 0.0f, -10.0f, 10.0f, 0.0f };
    uint32_t selected{1};
    uint32_t padding[3]{};
};

struct MVP {
    glm::mat4 view;
    glm::mat4 projection;
};

class TutorialShader : public Shader {

public:
    ShaderData shaderData {};
    std::array<ShaderDataBuffer, MAX_FRAMES_IN_FLIGHT> shaderDataBuffers {};

    // Since MVP will be passed as push constant we don't need ShaderDataBuffer
    MVP mvpMatrices {};

    TutorialShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession,
        const VkFormat &imageFormat, const VkFormat &depthFormat,
        const VmaAllocator &allocator, const char* shaderPath);

    void updateShaderData(uint32_t frameIndex, glm::vec3 camPos) override;

    void recordCommands(VkCommandBuffer &cb, const std::vector<GameObject*> &gameObjects, uint32_t frameIndex) override;

    void createDescriptorSet(const VkDevice &device, const VkDescriptorPool &descriptorPool, GameObject &gameObject, uint32_t frameIndex) override;

    std::vector<VkDescriptorSetLayoutBinding> getLayoutBindings() override;
    std::vector<VkDescriptorPoolSize> getPoolSizes() override;

    void cleanUp(const VkDevice &device, const VmaAllocator &allocator) override;
};


#endif