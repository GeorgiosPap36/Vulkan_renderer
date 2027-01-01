#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <array>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "Model.h"
#include "VulkanRenderer/VulkanConfig.h"

struct Transform {
    glm::vec3 position;
    glm::vec3 rotation;
    glm::vec3 scale;
};


class GameObject {

public:
    Model model;
    Transform transform{};

    std::vector<VkDescriptorImageInfo> textureDescriptors {};
    std::array<VkDescriptorSet, MAX_FRAMES_IN_FLIGHT> descriptorSets{};

    GameObject(Model model);

    void cleanUp();

};



#endif