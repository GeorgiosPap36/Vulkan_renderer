#ifndef MODEL_H
#define MODEL_H

#include <volk.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include <ktx.h>
#include <ktxvulkan.h>

#include <tiny_obj_loader.h>

#include "../VulkanRenderer/Allocator.h"
#include "../VulkanRenderer/Helper/HelperMethods.h"


struct Vertex {
    glm::vec3 pos;
    glm::vec3 normal;
    glm::vec2 uv;
};

struct Texture {
    VmaAllocation allocation = VK_NULL_HANDLE;
    VkImage image = VK_NULL_HANDLE;
    VkImageView view = VK_NULL_HANDLE;
    VkSampler sampler = VK_NULL_HANDLE;
};


class Model {

public:
    std::vector<Vertex> vertices {};
    std::vector<uint16_t> indices {};
    VkBuffer vBuffer = VK_NULL_HANDLE;
    VkDeviceSize vBufferSize = 0;
    VkDeviceSize iBufferSize = 0;
    VmaAllocation vBufferAllocation = VK_NULL_HANDLE;

    std::vector<VkDescriptorImageInfo> textureDescriptors {};
    std::vector<Texture> textures {};
    VkDescriptorPool descriptorPool;
    VkDescriptorSetLayout descriptorSetLayoutTex;
    VkDescriptorSet descriptorSetTex;


    void loadObj(VmaAllocator allocator, const char* objPath);
    void loadTextures(VkDevice device, VkQueue queue, VmaAllocator allocator, VkCommandPool commandPool, const char* texturePath);

    // TODO: This could be moved
    void createTextureDescriptors(VkDevice device);
};


#endif