#include "VulkanRenderer.h"

#include <iostream>
#include <format>
#include <ranges>

VulkanRenderer::VulkanRenderer(Scene *scene) : scene(scene) {
    setUpRenderer();

    this->scene->start(*this);

    loop();

    cleanUp();
}

void VulkanRenderer::loop() {
    double displayTimer = 0;
    double lastCounter = glfwGetTime();
    double current = 0;
    double lag = 0.0;

    while (!glfwWindowShouldClose(windowSurface.window)) {
        current = glfwGetTime();
        deltaTime = current - lastCounter;
        lastCounter = current;
        lag += deltaTime;

        while (lag >= SEC_PER_UPDATE) {
            update();
            lag -= SEC_PER_UPDATE;
        }

        render(lag / SEC_PER_UPDATE);

        displayFPSAndUPS(displayTimer);

        glfwPollEvents();
    }
}

void VulkanRenderer::setUpRenderer() {
    vulkanInstance.createVulkanInstance();

    windowSurface.createWindowAndSurface(vulkanInstance.instance);

    device.chooseDeviceAndQueue(
        vulkanInstance.instance,
        windowSurface.surface
    );

    allocator.createVmaAllocator(
        vulkanInstance.instance,
        device.device,
        device.physicalDevice
    );

    swapChain.createSwapChain(
      windowSurface.surface,
      device.device,
      device.surfaceCaps
    );

    swapChain.createOffScreenImage(
        allocator.allocator,
        device.device
    );

    depthAttachment.createDepthAttachment(
        device.physicalDevice,
        device.device,
        allocator.allocator
    );

    slangContext.createSlangSession();

    syncObjects.createFencesAndSemaphores(
        device.device,
        swapChain.swapChainImages
    );

    commandPool.createCommandPool(
      device.device,
      device.queueFamily
    );
}

void VulkanRenderer::update() {
    updates++;

    if (WindowSurface::keyboard[GLFW_KEY_ESCAPE]) {
        glfwSetWindowShouldClose(windowSurface.window, true);
    }

    scene->update(SEC_PER_UPDATE, WindowSurface::keyboard, WindowSurface::mouseMovement, syncObjects.frameIndex);

    WindowSurface::mouseMovement = glm::vec2(0.0f);
}

void VulkanRenderer::render(double interpolation) {
    frames++;

    syncObjects.waitOnFence(device.device);

    swapChain.acquireNextImage(
        device.device,
        syncObjects.imageAcquiredSemaphores[syncObjects.frameIndex]
    );

    scene->render(interpolation, syncObjects.frameIndex);

    for (const auto &shader: graphicsShaders | std::views::keys) {
        shader->updateShaderData(
            syncObjects.frameIndex,
            scene->camera.cameraPos
        );
    }

    for (const auto& computeShader : computeShaders) {
        computeShader->updateShaderData(
            syncObjects.frameIndex,
            scene->camera.cameraPos
        );
    }

    commandPool.recordCommands(
            syncObjects.frameIndex,
            swapChain.swapChainImages[swapChain.imageIndex],
            swapChain.swapChainImageViews[swapChain.imageIndex],
            depthAttachment.depthImage,
            depthAttachment.depthImageView,
            swapChain.offScreenImage,
            swapChain.offScreenImageView,
            graphicsShaders,
            computeShaders
        );

    commandPool.submitCommands(
        syncObjects.frameIndex,
        device.queue,
        syncObjects.imageAcquiredSemaphores[syncObjects.frameIndex],
        syncObjects.renderCompleteSemaphores[swapChain.imageIndex],
        syncObjects.fences[syncObjects.frameIndex]
    );

    swapChain.presentImage(
        syncObjects.renderCompleteSemaphores[swapChain.imageIndex],
        device.queue
    );

    swapChain.recreateSwapChain(
            windowSurface.surface,
            device.deviceIndex,
            device.devices,
            device.device,
            device.surfaceCaps,
            allocator.allocator,
            depthAttachment.depthImage,
            depthAttachment.depthFormat,
            depthAttachment.depthImageView,
            depthAttachment.depthImageAllocation,
            depthAttachment.depthImageCI,
            syncObjects.renderCompleteSemaphores,
            syncObjects.semaphoreCI
        );
}

void VulkanRenderer::displayFPSAndUPS(double &displayTimer) {
    displayTimer += deltaTime;
    if (displayTimer >= 1.0){
        const std::string newTitle = std::format("{} - FPS: {} - UPS: {}", WINDOW_TITLE, std::to_string(frames), std::to_string(updates));
        glfwSetWindowTitle(windowSurface.window, newTitle.c_str());
        frames = 0;
        updates = 0;
        displayTimer = 0;
    }
}

void VulkanRenderer::cleanUp() {
    HelperMethods::chk(vkDeviceWaitIdle(device.device));

    // Destroy fences, semaphores and shader buffers
    for (auto i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        vkDestroyFence(device.device, syncObjects.fences[i], nullptr);
        vkDestroySemaphore(device.device, syncObjects.imageAcquiredSemaphores[i], nullptr);
    }

    // Destroy render semaphores
    for (auto& semaphore : syncObjects.renderCompleteSemaphores) {
        vkDestroySemaphore(device.device, semaphore, nullptr);
    }

    for (const auto &shader: graphicsShaders | std::views::keys) {
        // TODO: Collect and clear models
        shader->cleanUp(device.device, allocator.allocator);
    }

    for (const auto &computeShader : computeShaders) {
        computeShader->cleanUp(device.device, allocator.allocator);
    }

    // Destroy textures
    for (const auto& model : scene->models) {
        model->cleanUp(device.device, allocator.allocator);
    }

    descriptorPool.cleanUp(device.device);

    // Destroy swapChain and swapChain images
    for (auto imageView : swapChain.swapChainImageViews) {
        vkDestroyImageView(device.device, imageView, nullptr);
    }

    vmaDestroyImage(allocator.allocator, swapChain.offScreenImage, swapChain.offScreenImageAllocation);
    vkDestroyImageView(device.device, swapChain.offScreenImageView, nullptr);

    vkDestroySwapchainKHR(device.device, swapChain.swapChain, nullptr);

    // Destroy depth image, image view
    vmaDestroyImage(allocator.allocator, depthAttachment.depthImage, depthAttachment.depthImageAllocation);
    vkDestroyImageView(device.device, depthAttachment.depthImageView, nullptr);

    // Destroy the surface, command pool and allocator
    vkDestroySurfaceKHR(vulkanInstance.instance, windowSurface.surface, nullptr);
    vkDestroyCommandPool(device.device, commandPool.commandPool, nullptr);
    vmaDestroyAllocator(allocator.allocator);

    // Destroy device, debugMessenger and instance
    vkDestroyDevice(device.device, nullptr);
    if (vulkanInstance.debugMessenger != VK_NULL_HANDLE) {
        vkDestroyDebugUtilsMessengerEXT(vulkanInstance.instance, vulkanInstance.debugMessenger, nullptr);
    }
    vkDestroyInstance(vulkanInstance.instance, nullptr);

    // Terminate glfw
    glfwDestroyWindow(windowSurface.window);
    glfwTerminate();
}
