#ifndef MODEL_H
#define MODEL_H

#include <volk.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include <ktx.h>
#include <ktxvulkan.h>

#include <tiny_obj_loader.h>

#include "../Allocator/Allocator.h"
#include "../Helper/HelperMethods.h"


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

    std::vector<Texture> textures {};
    std::vector<VkDescriptorImageInfo> textureDescriptors {};
    VkDescriptorSet descriptorSetTex;
    VkDescriptorPool descriptorPool;


    void loadObj(VmaAllocator allocator, const char* objPath);

    void createTriangle(VmaAllocator allocator, glm::vec3 v1, glm::vec3 v2, glm::vec3 v3, glm::vec3 normal);
    void createCube(VmaAllocator allocator, glm::vec3 v1, glm::vec3 v2);

    void loadTextures(VkDevice device, VkQueue queue, VmaAllocator allocator, VkCommandPool commandPool, const char* texturePath);
    void createTextureDescriptors(const VkDevice &device, const VkDescriptorSetLayout &descriptorSetLayoutTex);

private:
    void allocateMemory(VmaAllocator allocator);
};


#endif