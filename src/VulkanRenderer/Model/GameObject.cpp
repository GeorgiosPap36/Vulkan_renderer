#include "GameObject.h"

GameObject::GameObject(Model model) : model(model){
    transform = {
        glm::vec3(0.0),
        glm::vec3(0.0),
        glm::vec3(1.0)
    };
}

void GameObject::createTextureDescriptors(const VkDevice &device, const VkDescriptorPool &descriptorPool,
    const VkDescriptorSetLayout &descriptorSetLayoutTex) {

    if (model.textures.empty()) {
        std::cout << "No textures! Will not created descriptors" << std::endl;
    }

    for (const auto& texture : model.textures) {
        textureDescriptors.push_back({
           .sampler = texture.sampler, .imageView = texture.view,
           .imageLayout = VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL
       });
    }

    uint32_t variableDescCount{ static_cast<uint32_t>(model.textures.size()) };
    VkDescriptorSetVariableDescriptorCountAllocateInfo variableDescCountAI{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_ALLOCATE_INFO_EXT,
        .descriptorSetCount = 1,
        .pDescriptorCounts = &variableDescCount
    };
    VkDescriptorSetAllocateInfo texDescSetAlloc{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO, .pNext = &variableDescCountAI,
        .descriptorPool = descriptorPool,
        .descriptorSetCount = 1,
        .pSetLayouts = &descriptorSetLayoutTex
    };
    HelperMethods::chk(vkAllocateDescriptorSets(device, &texDescSetAlloc, &descriptorSetTex));
    VkWriteDescriptorSet writeDescSet{
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = descriptorSetTex,
        .dstBinding = 0,
        .descriptorCount = static_cast<uint32_t>(textureDescriptors.size()),
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .pImageInfo = textureDescriptors.data()
    };
    vkUpdateDescriptorSets(device, 1, &writeDescSet, 0, nullptr);
}

// TODO: Find how to create SSBO descriptor!
void GameObject::createDataDescriptor() {

}

void GameObject::cleanUp() {

}

