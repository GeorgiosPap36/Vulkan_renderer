#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>


#include "Model.h"

struct Transform {
    glm::vec3 position;
    glm::vec3 rotation;
    glm::vec3 scale;
};


class GameObject {

public:
    Model model;
    Transform transform;

    std::vector<VkDescriptorImageInfo> textureDescriptors {};
    VkDescriptorSet descriptorSetTex;

    std::vector<VkDescriptorSet> descriptorSets;

    GameObject(Model model);

    void createTextureDescriptors(const VkDevice &device, const VkDescriptorPool &descriptorPool, const VkDescriptorSetLayout &descriptorSetLayoutTex);

    void createDataDescriptor();

    void cleanUp();

};



#endif