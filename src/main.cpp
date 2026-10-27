#include <unordered_map>

#include "VulkanRenderer/VulkanRenderer.h"

int main() {
    std::cout << "Starting application" << std::endl;

    VulkanRenderer vulkanRenderer;

    vulkanRenderer.vulkanInstance.createVulkanInstance();

    vulkanRenderer.windowSurface.createWindowAndSurface(vulkanRenderer.vulkanInstance.instance);

    vulkanRenderer.device.chooseDeviceAndQueue(
        vulkanRenderer.vulkanInstance.instance,
        vulkanRenderer.windowSurface.surface
    );

    vulkanRenderer.allocator.createVmaAllocator(
        vulkanRenderer.vulkanInstance.instance,
        vulkanRenderer.device.device,
        vulkanRenderer.device.physicalDevice
    );

    vulkanRenderer.swapChain.createSwapChain(
      vulkanRenderer.windowSurface.surface,
      vulkanRenderer.device.device,
      vulkanRenderer.device.surfaceCaps
    );

    vulkanRenderer.depthAttachment.createDepthAttachment(
        vulkanRenderer.device.physicalDevice,
        vulkanRenderer.device.device,
        vulkanRenderer.allocator.allocator
    );

    vulkanRenderer.slangContext.createSlangSession();

    vulkanRenderer.syncObjects.createFencesAndSemaphores(
        vulkanRenderer.device.device,
        vulkanRenderer.swapChain.swapChainImages
    );

    vulkanRenderer.commandPool.createCommandPool(
      vulkanRenderer.device.device,
      vulkanRenderer.device.queueFamily
    );

    TutorialShader tutorialShader1(
        vulkanRenderer.device.device,
        vulkanRenderer.slangContext.slangSession,
        vulkanRenderer.allocator.allocator,
        sizeof(TutorialShader::shaderData),
        "../shaders/TestShader.slang"
    );

    TutorialShader tutorialShader2(
        vulkanRenderer.device.device,
        vulkanRenderer.slangContext.slangSession,
        vulkanRenderer.allocator.allocator,
        sizeof(TutorialShader::shaderData),
        "../shaders/TestShader.slang"
    );

    std::vector<const char*> texturesToLoad;
    texturesToLoad.push_back("../assets/models/suzanne/suzanne0.ktx");
    texturesToLoad.push_back("../assets/models/suzanne/suzanne1.ktx");
    texturesToLoad.push_back("../assets/models/suzanne/suzanne2.ktx");

    tutorialShader1.graphicsPipeline.createDescriptorSetLayout(
        vulkanRenderer.device.device,
        static_cast<uint32_t>(texturesToLoad.size())
    );

    tutorialShader2.graphicsPipeline.createDescriptorSetLayout(
        vulkanRenderer.device.device,
        static_cast<uint32_t>(texturesToLoad.size())
    );

    Model model(
        vulkanRenderer.device.device,
        vulkanRenderer.allocator.allocator,
        vulkanRenderer.device.queue,
        vulkanRenderer.commandPool.commandPool,
        tutorialShader1.graphicsPipeline.descriptorSetLayoutTex,
        "../assets/models/suzanne/suzanne.obj",
        texturesToLoad
    );
    vulkanRenderer.shaderMap[&tutorialShader1].push_back(&model);

    Model cube(
        vulkanRenderer.device.device,
        vulkanRenderer.allocator.allocator,
        vulkanRenderer.device.queue,
        vulkanRenderer.commandPool.commandPool,
        tutorialShader1.graphicsPipeline.descriptorSetLayoutTex,
        glm::vec3(-0.5f),
        glm::vec3(0.5f),
        texturesToLoad
    );
    vulkanRenderer.shaderMap[&tutorialShader2].push_back(&cube);

    tutorialShader1.graphicsPipeline.createGraphicsPipeline(
        vulkanRenderer.device.device,
        vulkanRenderer.swapChain.imageFormat,
        vulkanRenderer.depthAttachment.depthFormat,
        tutorialShader1.shaderModule
    );

    tutorialShader2.graphicsPipeline.createGraphicsPipeline(
        vulkanRenderer.device.device,
        vulkanRenderer.swapChain.imageFormat,
        vulkanRenderer.depthAttachment.depthFormat,
        tutorialShader2.shaderModule
    );

    glm::vec3 camPos { 0.0f, 0.0f, -6.0f };

    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(vulkanRenderer.windowSurface.window)) {

        vulkanRenderer.syncObjects.waitOnFence(vulkanRenderer.device.device);

        vulkanRenderer.swapChain.acquireNextImage(
            vulkanRenderer.device.device,
            vulkanRenderer.syncObjects.imageAcquiredSemaphores[vulkanRenderer.syncObjects.frameIndex]
        );

        tutorialShader1.updateShaderData(
            vulkanRenderer.syncObjects.frameIndex,
            camPos
        );

        tutorialShader2.updateShaderData(
            vulkanRenderer.syncObjects.frameIndex,
            camPos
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
        camPos = vulkanRenderer.processInputs(vulkanRenderer.windowSurface.window, camPos);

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

    vulkanRenderer.cleanUp();


    return 0;
}