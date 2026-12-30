#ifndef TEST_COMPUTE_SHADER
#define TEST_COMPUTE_SHADER

#include <vector>

#include "slang/slang.h"
#include "slang/slang-com-ptr.h"

#include "../VulkanRenderer/Shader/ComputeShader.h"
#include "../VulkanRenderer/Allocator/Allocator.h"


struct alignas(16) ComputeData {
    int numbers[7];
    int arrayLength;
};

struct PushConstants {
    int multipliedBy;
};

class TestComputeShader : public ComputeShader {

public:
    std::array<ShaderDataBuffer, MAX_FRAMES_IN_FLIGHT> shaderDataBuffers {};

    PushConstants pushConstants {.multipliedBy = 3};
    ComputeData data {};

    TestComputeShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession,
        const VmaAllocator &allocator, const char* shaderPath) :

        ComputeShader(device, slangSession, shaderPath) {

        computePipeline.createDescriptorSetLayout(device, TestComputeShader::getLayoutBindings());
        computePipeline.createComputePipeline(device, shaderModule, sizeof(PushConstants));

        createShaderBuffers(device, allocator, shaderDataBuffers, sizeof(ComputeData));
    }

    void updateShaderData(uint32_t frameIndex, glm::vec3 camPos) override {
        data.arrayLength = 7;
        data.numbers[0] = 1;
        data.numbers[1] = 1123;
        data.numbers[2] = 543;
        data.numbers[3] = 1231;
        data.numbers[4] = 153;
        data.numbers[5] = 2;
        data.numbers[6] = 5;

        memcpy(shaderDataBuffers[frameIndex].allocationInfo.pMappedData, &data, sizeof(data));
    }

    void recordCommands(VkCommandBuffer &cb, uint32_t frameIndex) override  {
        vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_COMPUTE, computePipeline.pipeline);

        vkCmdPushConstants(
            cb,
            computePipeline.pipelineLayout,
            VK_SHADER_STAGE_COMPUTE_BIT,
            0,
            sizeof(PushConstants),
            &pushConstants
        );

        vkCmdBindDescriptorSets(
            cb,
            VK_PIPELINE_BIND_POINT_COMPUTE,
            computePipeline.pipelineLayout,
            0,
            1,
            &descriptorSets[frameIndex],
            0,
            nullptr
        );

        vkCmdDispatch(cb, 64, 1, 1);
    }

    void recordPostProcessingCommands(VkCommandBuffer &cb, uint32_t frameIndex, VkImageView swapChainStorageView) override {
        // Do nothing
    }

    bool isPostProcessing() override {
        return false;
    }

    void createDescriptorSets(const VkDevice &device, const VkDescriptorPool &descriptorPool) override  {
        for (int frameIndex = 0; frameIndex < MAX_FRAMES_IN_FLIGHT; frameIndex++) {
            VkDescriptorSetAllocateInfo descSetAlloc{
                .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
                .descriptorPool = descriptorPool,
                .descriptorSetCount = 1,
                .pSetLayouts = &computePipeline.descriptorSetLayout
            };
            HelperMethods::chk(vkAllocateDescriptorSets(device, &descSetAlloc, &descriptorSets[frameIndex]));

            VkDescriptorBufferInfo bufferInfo{
                .buffer = shaderDataBuffers[frameIndex].buffer,
                .offset = 0,
                .range = sizeof(ComputeData)
            };

            VkWriteDescriptorSet write{
                .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                .dstSet = descriptorSets[frameIndex],
                .dstBinding = 1,
                .descriptorCount = 1,
                .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
                .pBufferInfo = &bufferInfo
            };

            vkUpdateDescriptorSets(device, 1, &write, 0, nullptr);
        }
    }

    void results(uint32_t frameIndex) override {
        const auto &buf = shaderDataBuffers[frameIndex];

        ComputeData result{};
        std::memcpy(&result, buf.allocationInfo.pMappedData, sizeof(ComputeData));

        std::cout << "Compute results (frame " << frameIndex << "): ";
        for (int i = 0; i < result.arrayLength && i < 7; ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << result.numbers[i];
        }
        std::cout << '\n';
    }

    std::vector<VkDescriptorSetLayoutBinding> getLayoutBindings() override {
        return {
            VkDescriptorSetLayoutBinding{
                .binding = 1,
                .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
                .descriptorCount = 1,
                .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT
            }
        };
    }

    std::vector<VkDescriptorPoolSize> getPoolSizes() override {
        return {
            VkDescriptorPoolSize{
                .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
                .descriptorCount = MAX_FRAMES_IN_FLIGHT
            }
        };
    }

    void cleanUp(const VkDevice& device, const VmaAllocator& allocator) override {
        for (uint32_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
            vmaDestroyBuffer(allocator, shaderDataBuffers[i].buffer, shaderDataBuffers[i].allocation);
        }
        ComputeShader::cleanUp(device, allocator);
    }
};

#endif
