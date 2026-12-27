#ifndef SCENE_H
#define SCENE_H

#include <map>
#include <memory>

#include "../Camera/CameraController.h"
#include "../Model/Model.h"

class VulkanRenderer;

class Scene {

public:

    CameraController& camera;
    std::vector<std::unique_ptr<Model>> models;

    Scene(CameraController& camera);
    virtual ~Scene() = default;

    virtual void start(VulkanRenderer& vulkanRenderer) = 0;

    virtual void render(double &interpolation, uint32_t frameIndex) = 0;

    virtual void update(double dt, std::map<int, bool> &keyboard, glm::vec2 mouseMovement, uint32_t frameIndex) = 0;
};


#endif