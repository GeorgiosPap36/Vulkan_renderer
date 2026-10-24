#include "VulkanRenderer/VulkanRenderer.h"

int main() {
    std::cout << "Starting application" << std::endl;

    VulkanRenderer vulkanRenderer;

    vulkanRenderer.vulkanInstance.createVulkanInstance(true);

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

    Model model;
    model.loadObj(
        vulkanRenderer.allocator.allocator,
        "../assets/models/suzanne/suzanne.obj"
    );

    vulkanRenderer.slangContext.createSlangSession();

    Shader shader;
    shader.loadShader(
        vulkanRenderer.device.device,
        vulkanRenderer.slangContext.slangSession,
        "../shaders/TestShader.slang"
    );

    vulkanRenderer.slangContext.createShaderBuffers(
        vulkanRenderer.device.device,
        vulkanRenderer.allocator.allocator,
        sizeof(Shader::shaderData)
    );

    vulkanRenderer.syncObjects.createFencesAndSemaphores(
        vulkanRenderer.device.device,
        vulkanRenderer.swapChain.swapChainImages
    );

    vulkanRenderer.commandPool.createCommandPool(
      vulkanRenderer.device.device,
      vulkanRenderer.device.queueFamily
    );

    model.loadTextures(
        vulkanRenderer.device.device,
        vulkanRenderer.device.queue,
        vulkanRenderer.allocator.allocator,
        vulkanRenderer.commandPool.commandPool,
        "../assets/models/suzanne/suzanne0.ktx"
    );
    model.loadTextures(
        vulkanRenderer.device.device,
        vulkanRenderer.device.queue,
        vulkanRenderer.allocator.allocator,
        vulkanRenderer.commandPool.commandPool,
        "../assets/models/suzanne/suzanne1.ktx"
    );
    model.loadTextures(
        vulkanRenderer.device.device,
        vulkanRenderer.device.queue,
        vulkanRenderer.allocator.allocator,
        vulkanRenderer.commandPool.commandPool,
        "../assets/models/suzanne/suzanne2.ktx"
    );
    model.createTextureDescriptors(vulkanRenderer.device.device);

    vulkanRenderer.graphicsPipeline.createGraphicsPipeline(
        vulkanRenderer.device.device,
        vulkanRenderer.swapChain.imageFormat,
        vulkanRenderer.depthAttachment.depthFormat,
        model.descriptorSetLayoutTex,
        shader.shaderModule
    );

    glm::vec3 camPos { 0.0f, 0.0f, -6.0f };

    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(vulkanRenderer.windowSurface.window)) {

        vulkanRenderer.syncObjects.waitOnFence(vulkanRenderer.device.device);

        vulkanRenderer.swapChain.acquireNextImage(
            vulkanRenderer.device.device,
            vulkanRenderer.syncObjects.imageAcquiredSemaphores[vulkanRenderer.syncObjects.frameIndex]
        );

        shader.updateShaderData(
            vulkanRenderer.slangContext.shaderDataBuffers,
            vulkanRenderer.syncObjects.frameIndex,
            camPos
        );

        vulkanRenderer.commandPool.recordCommands(
            vulkanRenderer.syncObjects.frameIndex,
            vulkanRenderer.swapChain.swapChainImages[vulkanRenderer.swapChain.imageIndex],
            vulkanRenderer.swapChain.swapChainImageViews[vulkanRenderer.swapChain.imageIndex],
            vulkanRenderer.depthAttachment.depthImage,
            vulkanRenderer.depthAttachment.depthImageView,
            vulkanRenderer.graphicsPipeline.pipeline,
            vulkanRenderer.graphicsPipeline.pipelineLayout,
            model.vBuffer,
            model.vBufferSize,
            model.indices.size(),
            model.descriptorSetTex,
            vulkanRenderer.slangContext.shaderDataBuffers[vulkanRenderer.syncObjects.frameIndex]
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

    vulkanRenderer.cleanUp(shader, model);


    return 0;
}