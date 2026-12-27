#ifndef TEST_SCENE_H
#define TEST_SCENE_H

#include "VulkanRenderer/Scene/Scene.h"

#include "Shaders/TutorialShader.cpp"
#include "Shaders/TutorialComputeShader.cpp"

#include "VulkanRenderer/VulkanRenderer.h"

class TestScene : public Scene {

std::unique_ptr<TutorialShader> tutorialShader;
std::unique_ptr<TutorialComputeShader> tutorialComputeShader;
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

        vulkanRenderer.graphicsShaders[tutorialShader.get()].push_back(gameObject.get());
        std::cout << "Shader map: " << vulkanRenderer.graphicsShaders.size() << std::endl;

        tutorialComputeShader = std::make_unique<TutorialComputeShader>(
            vulkanRenderer.device.device,
            vulkanRenderer.slangContext.slangSession,
            vulkanRenderer.allocator.allocator,
            "../shaders/TestComputeShader.slang"
        );

        vulkanRenderer.computeShaders.push_back(tutorialComputeShader.get());

        vulkanRenderer.descriptorPool.createDescriptorPool(
            vulkanRenderer.device.device,
            vulkanRenderer.graphicsShaders,
            vulkanRenderer.computeShaders
        );

        tutorialShader->createDescriptorSet(
            vulkanRenderer.device.device,
            vulkanRenderer.descriptorPool.descriptorPool,
            *gameObject
        );

        tutorialComputeShader->createDescriptorSets(
            vulkanRenderer.device.device,
            vulkanRenderer.descriptorPool.descriptorPool
        );
    }

    void render(double &interpolation, uint32_t frameIndex) override {
        tutorialComputeShader->results(frameIndex);
    }

    void update(double dt, std::map<int, bool> &keyboard, glm::vec2 mouseMovement, uint32_t frameIndex) override {
        camera.processInputs(dt, keyboard, mouseMovement);
    }

};

#endif
