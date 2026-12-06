#include <unordered_map>

#include "VulkanRenderer/VulkanRenderer.h"
#include "Shaders/TutorialShader.h"

int main() {
    std::cout << "Starting application" << std::endl;

    CameraController camera({ 0.0f, 0.0f, -6.0f });
    Scene scene(camera);

    VulkanRenderer vulkanRenderer(scene);

    TutorialShader tutorialShader1(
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

    std::vector<Model*> models;

    Model model(
        vulkanRenderer.device.device,
        vulkanRenderer.allocator.allocator,
        vulkanRenderer.device.queue,
        vulkanRenderer.commandPool.commandPool,
        "../assets/models/suzanne/suzanne.obj",
        texturesToLoad
    );
    models.push_back(&model);
    GameObject gameObject(model, 3);
    vulkanRenderer.shaderMap[&tutorialShader1].push_back(&gameObject);

    vulkanRenderer.descriptorPool.createDescriptorPool(
        vulkanRenderer.device.device,
        vulkanRenderer.shaderMap
    );

    tutorialShader1.createDescriptorSet(
        vulkanRenderer.device.device,
        vulkanRenderer.descriptorPool.descriptorPool,
        gameObject,
        vulkanRenderer.syncObjects.frameIndex
    );

    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(vulkanRenderer.windowSurface.window)) {

        vulkanRenderer.syncObjects.waitOnFence(vulkanRenderer.device.device);

        vulkanRenderer.swapChain.acquireNextImage(
            vulkanRenderer.device.device,
            vulkanRenderer.syncObjects.imageAcquiredSemaphores[vulkanRenderer.syncObjects.frameIndex]
        );

        tutorialShader1.updateShaderData(
            vulkanRenderer.syncObjects.frameIndex,
            vulkanRenderer.scene.camera.cameraPos
        );

        vulkanRenderer.commandPool.recordCommands(
            vulkanRenderer.syncObjects.frameIndex,
            vulkanRenderer.swapChain.swapChainImages[vulkanRenderer.swapChain.imageIndex],
            vulkanRenderer.swapChain.swapChainImageViews[vulkanRenderer.swapChain.imageIndex],
            vulkanRenderer.depthAttachment.depthImage,
            vulkanRenderer.depthAttachment.depthImageView,
            vulkanRenderer.shaderMap
        );

        vulkanRenderer.commandPool.submitCommands(
            vulkanRenderer.syncObjects.frameIndex,
            vulkanRenderer.device.queue,
            vulkanRenderer.syncObjects.imageAcquiredSemaphores[vulkanRenderer.swapChain.imageIndex],
            vulkanRenderer.syncObjects.renderCompleteSemaphores[vulkanRenderer.swapChain.imageIndex],
            vulkanRenderer.syncObjects.fences[vulkanRenderer.swapChain.imageIndex]
        );

        vulkanRenderer.swapChain.presentImage(
            vulkanRenderer.syncObjects.renderCompleteSemaphores[vulkanRenderer.swapChain.imageIndex],
            vulkanRenderer.device.queue
        );

        // Poll events
        double elapsedTime = glfwGetTime() - lastTime;
        lastTime = glfwGetTime();
        // update camera pos

        vulkanRenderer.swapChain.recreateSwapChain(
            vulkanRenderer.windowSurface.surface,
            vulkanRenderer.device.deviceIndex,
            vulkanRenderer.device.devices,
            vulkanRenderer.device.device,
            vulkanRenderer.device.surfaceCaps,
            vulkanRenderer.allocator.allocator,
            vulkanRenderer.depthAttachment.depthImage,
            vulkanRenderer.depthAttachment.depthFormat,
            vulkanRenderer.depthAttachment.depthImageView,
            vulkanRenderer.depthAttachment.depthImageAllocation,
            vulkanRenderer.depthAttachment.depthImageCI,
            vulkanRenderer.syncObjects.renderCompleteSemaphores,
            vulkanRenderer.syncObjects.semaphoreCI
        );

        glfwPollEvents();
    }

    vulkanRenderer.cleanUp(models);

    return 0;
}