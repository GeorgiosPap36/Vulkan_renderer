#ifndef TEST_SCENE_H
#define TEST_SCENE_H

#include "VulkanRenderer/Scene/Scene.h"

#include "Shaders/TutorialShader.cpp"

#include "VulkanRenderer/VulkanRenderer.h"

class TestScene : public Scene {

std::unique_ptr<TutorialShader> tutorialShader;
std::unique_ptr<GameObject> gameObject;

public:
    TestScene(CameraController &camera) : Scene(camera) {

    }

    void start(VulkanRenderer &vulkanRenderer) override {
        tutorialShader = std::make_unique<TutorialShader>(
            vulkanRenderer.device.device,
            vulkanRenderer.slangContext.slangSession,
            vulkanRenderer.swapChain.imageFormat,
            vulkanRenderer.depthAttachment.depthFormat,
            vulkanRenderer.allocator.allocator,
            "../shaders/TestShader.slang"
        );

        std::vector<const char*> texturesToLoad;
        texturesToLoad.push_back("../assets/models/suzanne/suzanne0.ktx");
        texturesToLoad.push_back("../assets/models/suzanne/suzanne1.ktx");
        texturesToLoad.push_back("../assets/models/suzanne/suzanne2.ktx");

        std::cout << "Textures: " << texturesToLoad.size() << std::endl;

        auto model = std::make_unique<Model>(
            vulkanRenderer.device.device,
            vulkanRenderer.allocator.allocator,
            vulkanRenderer.device.queue,
            vulkanRenderer.commandPool.commandPool,
            "../assets/models/suzanne/suzanne.obj",
            texturesToLoad
        );
        models.push_back(std::move(model));
        gameObject = std::make_unique<GameObject>(*models.back());

        vulkanRenderer.shaderMap[tutorialShader.get()].push_back(gameObject.get());
        std::cout << "Shader map: " << vulkanRenderer.shaderMap.size() << std::endl;

        vulkanRenderer.descriptorPool.createDescriptorPool(
            vulkanRenderer.device.device,
            vulkanRenderer.shaderMap
        );

        tutorialShader->createDescriptorSet(
            vulkanRenderer.device.device,
            vulkanRenderer.descriptorPool.descriptorPool,
            *gameObject,
            vulkanRenderer.syncObjects.frameIndex
        );
    }

    void render(double &interpolation) override {

    }

    void update(double dt, std::map<int, bool> &keyboard, glm::vec2 mouseMovement) override {
        camera.processInputs(dt, keyboard, mouseMovement);
    }

};

#endif
