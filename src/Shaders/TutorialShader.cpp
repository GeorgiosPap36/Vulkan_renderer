#include "TutorialShader.h"

TutorialShader::TutorialShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char* shaderPath) :
    Shader(device, slangSession, shaderPath) {

}

TutorialShader::TutorialShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession,
    const VmaAllocator &allocator, const size_t &shaderDataSize, const char *shaderPath) :
    Shader(device, slangSession, allocator, shaderDataSize, shaderPath) {

}

void TutorialShader::updateShaderData(const uint32_t frameIndex, const glm::vec3 camPos) {
    shaderData.projection = glm::perspective(glm::radians(45.0f), static_cast<float>(WIDTH) / static_cast<float>(HEIGHT), 0.1f, 32.0f);
    shaderData.view = glm::translate(glm::mat4(1.0f), camPos);
    for (auto i = 0; i < 3; i++) {
        auto instancePos = glm::vec3(static_cast<float>(i - 1) * 3.0f, 0.0f, 0.0f);
        shaderData.model[i] = glm::translate(glm::mat4(1.0f), instancePos);
    }
    memcpy(shaderDataBuffers[frameIndex].allocationInfo.pMappedData, &shaderData, sizeof(ShaderData));
}

void TutorialShader::recordCommands(VkCommandBuffer&cb, const std::vector<Model *> &models, uint32_t frameIndex) {
    for (const auto& model : models) {
        vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, graphicsPipeline.pipeline);
        VkDeviceSize vOffset = 0 ;
        // this can bind array of descriptorSets
        vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, graphicsPipeline.pipelineLayout, 0, 1, &model->descriptorSetTex, 0, nullptr);
        vkCmdBindVertexBuffers(cb, 0, 1, &model->vBuffer, &vOffset);
        vkCmdBindIndexBuffer(cb, model->vBuffer, model->vBufferSize, VK_INDEX_TYPE_UINT16);

        vkCmdPushConstants(cb, graphicsPipeline.pipelineLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(VkDeviceAddress), &shaderDataBuffers[frameIndex].deviceAddress);
        vkCmdDrawIndexed(cb, model->indices.size(), 3, 0, 0, 0);
    }
}
