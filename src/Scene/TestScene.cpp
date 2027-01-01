#ifndef TEST_SCENE_H
#define TEST_SCENE_H

#include "VulkanRenderer/Scene/Scene.h"

#include "Shaders/TestGraphicsShader.cpp"
#include "Shaders/TestComputeShader.cpp"
#include "Shaders/TestChangeColorComputeShader.cpp"

#include "VulkanRenderer/VulkanRenderer.h"

class TestScene : public Scene {

std::unique_ptr<TestGraphicsShader> testShader;
std::unique_ptr<TestComputeShader> testComputeShader;
std::unique_ptr<TestChangeColorComputeShader> testChangeColorComputeShader;
std::unique_ptr<GameObject> gameObject;

public:
    TestScene(CameraController &camera) : Scene(camera) {

    }

    void start(VulkanRenderer &vulkanRenderer) override {
        testShader = std::make_unique<TestGraphicsShader>(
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

        vulkanRenderer.graphicsShaders[testShader.get()].push_back(gameObject.get());
        std::cout << "Shader map: " << vulkanRenderer.graphicsShaders.size() << std::endl;

        testComputeShader = std::make_unique<TestComputeShader>(
            vulkanRenderer.device.device,
            vulkanRenderer.slangContext.slangSession,
            vulkanRenderer.allocator.allocator,
            "../shaders/TestComputeShader.slang"
        );
        vulkanRenderer.computeShaders.push_back(testComputeShader.get());

        testChangeColorComputeShader = std::make_unique<TestChangeColorComputeShader>(
            vulkanRenderer.device.device,
            vulkanRenderer.slangContext.slangSession,
            vulkanRenderer.allocator.allocator,
            "../shaders/ChangeColorComputeShader.slang"
        );
        vulkanRenderer.computeShaders.push_back(testChangeColorComputeShader.get());

        vulkanRenderer.descriptorPool.createDescriptorPool(
            vulkanRenderer.device.device,
            vulkanRenderer.graphicsShaders,
            vulkanRenderer.computeShaders
        );

        testShader->createDescriptorSet(
            vulkanRenderer.device.device,
            vulkanRenderer.descriptorPool.descriptorPool,
            *gameObject
        );

        testComputeShader->createDescriptorSets(
            vulkanRenderer.device.device,
            vulkanRenderer.descriptorPool.descriptorPool
        );

        testChangeColorComputeShader->createDescriptorSets(
            vulkanRenderer.device.device,
            vulkanRenderer.descriptorPool.descriptorPool
        );
    }

    void render(double &interpolation, uint32_t frameIndex) override {
        // testComputeShader->results(frameIndex);
    }

    void update(double dt, std::map<int, bool> &keyboard, glm::vec2 mouseMovement, uint32_t frameIndex) override {
        camera.processInputs(dt, keyboard, mouseMovement);
    }

};

#endif
