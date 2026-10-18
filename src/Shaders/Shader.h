#ifndef VULKAN_RENDERER_SHADER_H
#define VULKAN_RENDERER_SHADER_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "slang/slang.h"
#include "slang/slang-com-ptr.h"

#include "ShaderTypes.h"
#include "../VulkanRenderer/VulkanConfig.h"
#include "../VulkanRenderer/Allocator.h"
#include "../VulkanRenderer/Helper/HelperMethods.h"


struct ShaderData {
    glm::mat4 projection;
    glm::mat4 view;
    glm::mat4 model[3];
    glm::vec4 lightPos{ 0.0f, -10.0f, 10.0f, 0.0f };
    uint32_t selected{1};
};

class Shader {

public:
    ShaderData shaderData {};
    std::array<ShaderDataBuffer, MAX_FRAMES_IN_FLIGHT> shaderDataBuffers {};
    Slang::ComPtr<slang::IGlobalSession> slangGlobalSession;
    VkShaderModule shaderModule = VK_NULL_HANDLE;

    void createShaderBuffers(const VkDevice &device, const VmaAllocator &allocator);
    void loadShader(const VkDevice &device, const char* shaderPath);

    void updateShaderData(uint32_t frameIndex, glm::vec3 camPos);
};


#endif