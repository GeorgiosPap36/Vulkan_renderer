#include "DescriptorPool.h"

#include <unordered_map>

#include <volk.h>

#include "../Helper/HelperMethods.h"

void DescriptorPool::createDescriptorPool(const VkDevice &device, const std::unordered_map<GraphicsShader*, std::vector<GameObject*>> &shaderMap,
    const std::vector<ComputeShader*> &computeShaders) {

    uint32_t totalSets = 0;

    std::unordered_map<VkDescriptorType, uint32_t> poolSizePerType;
    for (const auto& [shader, models]: shaderMap) {

        totalSets += (static_cast<uint32_t>(models.size())  * MAX_FRAMES_IN_FLIGHT);

        for (auto& pool : shader->getPoolSizes()) {
            poolSizePerType[pool.type] += models.size() * pool.descriptorCount * MAX_FRAMES_IN_FLIGHT;
        }
    }

    for (const ComputeShader* computeShader : computeShaders) {
        totalSets += MAX_FRAMES_IN_FLIGHT;

        for (const auto& pool : const_cast<ComputeShader*>(computeShader)->getPoolSizes()) {
            poolSizePerType[pool.type] += MAX_FRAMES_IN_FLIGHT * pool.descriptorCount;
        }
    }

    VkDescriptorPoolSize poolSizes[poolSizePerType.size()];
    uint32_t i = 0;
    for (const auto& [poolType, size] : poolSizePerType) {
        poolSizes[i++] = {
            .type = poolType,
            .descriptorCount = size
        };
    }

    VkDescriptorPoolCreateInfo descPoolCI{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .maxSets = totalSets,
        .poolSizeCount = static_cast<uint32_t>(poolSizePerType.size()),
        .pPoolSizes = poolSizes
    };
    HelperMethods::chk(vkCreateDescriptorPool(device, &descPoolCI, nullptr, &descriptorPool));
}

void DescriptorPool::cleanUp(const VkDevice &device) {
    vkDestroyDescriptorPool(device, descriptorPool, nullptr);
}
