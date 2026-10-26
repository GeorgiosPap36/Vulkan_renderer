#include "VulkanRenderer.h"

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

void VulkanRenderer::cleanUp(const Shader &shader, const Model &model) {
    HelperMethods::chk(vkDeviceWaitIdle(device.device));

    // Destroy fences, semaphores and shader buffers
    for (auto i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        vkDestroyFence(device.device, syncObjects.fences[i], nullptr);
        vkDestroySemaphore(device.device, syncObjects.imageAcquiredSemaphores[i], nullptr);
        vmaDestroyBuffer(allocator.allocator, slangContext.shaderDataBuffers[i].buffer, slangContext.shaderDataBuffers[i].allocation);
    }

    // Destroy render semaphores
    for (auto& semaphore : syncObjects.renderCompleteSemaphores) {
        vkDestroySemaphore(device.device, semaphore, nullptr);
    }

    // Destroy textures
    for (const auto& texture : model.textures) {
        vmaDestroyImage(allocator.allocator, texture.image, texture.allocation);
        vkDestroyImageView(device.device, texture.view, nullptr);
        vkDestroySampler(device.device, texture.sampler, nullptr);
    }

    vmaDestroyBuffer(allocator.allocator, model.vBuffer, model.vBufferAllocation);

    // Destroy swapChain and swapChain images
    for (auto imageView : swapChain.swapChainImageViews) {
        vkDestroyImageView(device.device, imageView, nullptr);
    }
    vkDestroySwapchainKHR(device.device, swapChain.swapChain, nullptr);

    // Destroy depth image, image view
    vmaDestroyImage(allocator.allocator, depthAttachment.depthImage, depthAttachment.depthImageAllocation);
    vkDestroyImageView(device.device, depthAttachment.depthImageView, nullptr);

    // Destroy pipelines
    vkDestroyPipeline(device.device, graphicsPipeline.pipeline, nullptr);
    vkDestroyPipelineLayout(device.device, graphicsPipeline.pipelineLayout, nullptr);

    vkDestroyDescriptorPool(device.device, model.descriptorPool, nullptr);
    vkDestroyDescriptorSetLayout(device.device, graphicsPipeline.descriptorSetLayoutTex, nullptr);

    vkDestroyShaderModule(device.device, shader.shaderModule, nullptr);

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
