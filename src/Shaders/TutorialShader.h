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


struct ShaderData {
    glm::mat4 projection;
    glm::mat4 view;
    glm::mat4 model[3];
    glm::vec4 lightPos{ 0.0f, -10.0f, 10.0f, 0.0f };
    uint32_t selected{1};
};

class TutorialShader : public Shader {

public:
    ShaderData shaderData {};

    TutorialShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char* shaderPath);
    TutorialShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const VmaAllocator &allocator,
        const size_t &shaderDataSize, const char* shaderPath);
    TutorialShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const VmaAllocator &allocator,
        const VkFormat &imageFormat, const VkFormat &depthFormat,
        const size_t &shaderDataSize, const char* shaderPath);

    void updateShaderData(uint32_t frameIndex, glm::vec3 camPos);

    void recordCommands(VkCommandBuffer &cb, const std::vector<GameObject*> &gameObjects, uint32_t frameIndex) override;

    std::vector<VkDescriptorSetLayoutBinding> getLayoutBindings() override;
};


#endif