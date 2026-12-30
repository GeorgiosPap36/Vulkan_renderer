#ifndef TEST_CHANGE_COLOR_COMPUTE_SHADER
#define TEST_CHANGE_COLOR_COMPUTE_SHADER

#include <vector>

#include "slang/slang.h"
#include "slang/slang-com-ptr.h"

#include "../VulkanRenderer/Shader/ComputeShader.h"
#include "../VulkanRenderer/Allocator/Allocator.h"


class TestChangeColorComputeShader : public ComputeShader {

VkDevice device = VK_NULL_HANDLE;

public:

    TestChangeColorComputeShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession,
        const VmaAllocator &allocator, const char* shaderPath) :

        ComputeShader(device, slangSession, shaderPath), device(device) {

        computePipeline.createDescriptorSetLayout(device, TestChangeColorComputeShader::getLayoutBindings());
        computePipeline.createComputePipeline(device, shaderModule, 0);
    }

    void updateShaderData(uint32_t frameIndex, glm::vec3 camPos) override {

    }

    void recordCommands(VkCommandBuffer &cb, uint32_t frameIndex) override  {
        // Do nothing
    }

    void recordPostProcessingCommands(VkCommandBuffer &cb, uint32_t frameIndex, VkImageView swapChainStorageView) override {
        VkDescriptorImageInfo imageInfo{
            .sampler = VK_NULL_HANDLE,
            .imageView = swapChainStorageView,
            .imageLayout = VK_IMAGE_LAYOUT_GENERAL
        };

        VkWriteDescriptorSet imageWrite{
            .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
            .dstSet = descriptorSets[frameIndex],
            .dstBinding = 0,
            .descriptorCount = 1,
            .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,
            .pImageInfo = &imageInfo
        };
        vkUpdateDescriptorSets(device, 1, &imageWrite, 0, nullptr);

        vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_COMPUTE, computePipeline.pipeline);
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

        int groupCountX = WIDTH / 16;
        int groupCountY = HEIGHT / 16;

        vkCmdDispatch(cb, WIDTH, HEIGHT, 1);
    }

    bool isPostProcessing() override {
        return true;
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
        }
    }

    void results(uint32_t frameIndex) override {

    }

    std::vector<VkDescriptorSetLayoutBinding> getLayoutBindings() override {
        return {
            VkDescriptorSetLayoutBinding{
                .binding = 0,
                .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,
                .descriptorCount = 1,
                .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT
            }
        };
    }

    std::vector<VkDescriptorPoolSize> getPoolSizes() override {
        return {
            VkDescriptorPoolSize{
                .type = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,
                .descriptorCount = MAX_FRAMES_IN_FLIGHT
            }
        };
    }

    void cleanUp(const VkDevice& device, const VmaAllocator& allocator) override {
        ComputeShader::cleanUp(device, allocator);
    }
};

#endif
