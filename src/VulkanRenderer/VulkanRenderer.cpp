#include "VulkanRenderer.h"

#include <ranges>

VulkanRenderer::VulkanRenderer() {
    setUpRenderer();
}

glm::vec3 VulkanRenderer::processInputs(GLFWwindow *window, glm::vec3 camPos) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        return camPos + glm::vec3(0, 0, 1);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        return camPos - glm::vec3(0, 0, 1);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        return camPos + glm::vec3(1, 0, 0);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        return camPos - glm::vec3(1, 0, 0);

    return camPos;
}

void VulkanRenderer::cleanUp(std::vector<Model*> &models) {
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

    for (const auto &shader: shaderMap | std::views::keys) {
        shader->cleanUp(device.device, allocator.allocator);
    }

    // Destroy textures
    for (const auto& model : models) {
        model->cleanUp(device.device, allocator.allocator);
    }

    descriptorPool.cleanUp(device.device);

    // Destroy swapChain and swapChain images
    for (auto imageView : swapChain.swapChainImageViews) {
        vkDestroyImageView(device.device, imageView, nullptr);
    }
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
