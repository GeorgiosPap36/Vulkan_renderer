#include "DescriptorPool.h"

void DescriptorPool::createDescriptorPool(const VkDevice &device, uint32_t size) {
    VkDescriptorPoolSize poolSize{
        .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .descriptorCount = size
    };
    VkDescriptorPoolCreateInfo descPoolCI{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .maxSets = 1,
        .poolSizeCount = 1,
        .pPoolSizes = &poolSize
    };
    HelperMethods::chk(vkCreateDescriptorPool(device, &descPoolCI, nullptr, &descriptorPool));
}

void DescriptorPool::cleanUp(const VkDevice &device) {
    vkDestroyDescriptorPool(device, descriptorPool, nullptr);
}
