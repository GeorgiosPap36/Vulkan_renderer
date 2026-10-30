#include "TutorialShader.h"

TutorialShader::TutorialShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession,
    const VkFormat &imageFormat, const VkFormat &depthFormat,
    const VmaAllocator &allocator, const char* shaderPath) :

    Shader(device, slangSession, shaderPath) {

    graphicsPipeline.createDescriptorSetLayout(device, TutorialShader::getLayoutBindings());
    graphicsPipeline.createGraphicsPipeline(device, imageFormat, depthFormat, shaderModule, sizeof(MVP));

    createShaderBuffers(device, allocator, shaderDataBuffers, sizeof(ShaderData));
}

void TutorialShader::updateShaderData(const uint32_t frameIndex, const glm::vec3 camPos) {
    mvpMatrices.projection = glm::perspective(glm::radians(45.0f), static_cast<float>(WIDTH) / static_cast<float>(HEIGHT), 0.1f, 32.0f);
    mvpMatrices.view = glm::translate(glm::mat4(1.0f), camPos);
    for (auto i = 0; i < 3; i++) {
        auto instancePos = glm::vec3(static_cast<float>(i - 1) * 3.0f, 0.0f, 0.0f);
        shaderData.model[i] = glm::translate(glm::mat4(1.0f), instancePos);
    }

    memcpy(shaderDataBuffers[frameIndex].allocationInfo.pMappedData, &shaderData, sizeof(shaderData));
}

void TutorialShader::recordCommands(VkCommandBuffer&cb, const std::vector<GameObject*> &gameObjects, uint32_t frameIndex) {
    for (const auto& gameObject : gameObjects) {
        vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, graphicsPipeline.pipeline);
        VkDeviceSize vOffset = 0;

        // this can bind array of descriptorSets
        // Bind texture
        // vkCmdBindDescriptorSets(
        //     cb,
        //     VK_PIPELINE_BIND_POINT_GRAPHICS,
        //     graphicsPipeline.pipelineLayout,
        //     0,
        //     1,
        //     &gameObject->descriptorSetTex,
        //     0,
        //     nullptr
        // );

        vkCmdBindVertexBuffers(cb, 0, 1, &gameObject->model.vBuffer, &vOffset);
        vkCmdBindIndexBuffer(cb, gameObject->model.vBuffer, gameObject->model.vBufferSize, VK_INDEX_TYPE_UINT16);

        // Push constants
        vkCmdPushConstants(cb, graphicsPipeline.pipelineLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(MVP), &mvpMatrices);

        // Bind DescriptorSet
        vkCmdBindDescriptorSets(
            cb,
            VK_PIPELINE_BIND_POINT_GRAPHICS,
            graphicsPipeline.pipelineLayout,
            0,
            1,
            &gameObject->descriptorSet,
            0,
            nullptr
        );

        vkCmdDrawIndexed(cb, gameObject->model.indices.size(), 3, 0, 0, 0);
    }
}

void TutorialShader::createDescriptorSet(const VkDevice &device, const VkDescriptorPool &descriptorPool, GameObject &gameObject, uint32_t frameIndex) {

    if (gameObject.model.textures.empty()) {
        std::cout << "No textures! Will not created descriptors" << std::endl;
    }

    for (const auto& texture : gameObject.model.textures) {
        gameObject.textureDescriptors.push_back({
           .sampler = texture.sampler, .imageView = texture.view,
           .imageLayout = VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL
       });
    }

    VkDescriptorSetAllocateInfo descSetAlloc{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .descriptorPool = descriptorPool,
        .descriptorSetCount = 1,
        .pSetLayouts = &graphicsPipeline.descriptorSetLayout
    };
    HelperMethods::chk(vkAllocateDescriptorSets(device, &descSetAlloc, &gameObject.descriptorSet));

    VkDescriptorBufferInfo bufferInfo{
        .buffer = shaderDataBuffers[frameIndex].buffer,
        .offset = 0,
        .range = sizeof(ShaderData)
    };

    VkWriteDescriptorSet writes[2]{};

    // Textures
    writes[0] = {
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = gameObject.descriptorSet,
        .dstBinding = 0,
        .descriptorCount = static_cast<uint32_t>(gameObject.textureDescriptors.size()),
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .pImageInfo = gameObject.textureDescriptors.data()
    };

    // Shader data
    writes[1]= {
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = gameObject.descriptorSet,
        .dstBinding = 1,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
        .pBufferInfo = &bufferInfo
    };

    vkUpdateDescriptorSets(device, 2, writes, 0, nullptr);
}

std::vector<VkDescriptorSetLayoutBinding> TutorialShader::getLayoutBindings() {
    std::vector<VkDescriptorSetLayoutBinding> bindings(2);

    bindings[0] = {
        .binding = 0,
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .descriptorCount = 3,
        .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT
    };

    bindings[1] = {
        .binding = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
        .descriptorCount = 1,
        .stageFlags = VK_SHADER_STAGE_VERTEX_BIT
    };

    return bindings;
}

std::vector<VkDescriptorPoolSize> TutorialShader::getPoolSizes() {
    std::vector<VkDescriptorPoolSize> poolSizes = {
        {
            .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
            .descriptorCount = 3
        },
        {
            .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
            .descriptorCount = 1
        }
    };
    return poolSizes;
}

void TutorialShader::cleanUp(const VkDevice &device, const VmaAllocator &allocator) {
    for (auto i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        vmaDestroyBuffer(allocator, shaderDataBuffers[i].buffer, shaderDataBuffers[i].allocation);
    }

    Shader::cleanUp(device, allocator);
}
