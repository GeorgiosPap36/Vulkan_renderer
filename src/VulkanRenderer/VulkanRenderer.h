#ifndef VULKAN_RENDERER_H
#define VULKAN_RENDERER_H

#include "VulkanInstance/VulkanInstance.h"
#include "Window/WindowSurface.h"
#include "Device/Device.h"
#include "Allocator/Allocator.h"
#include "DepthAttachment/DepthAttachment.h"
#include "SwapChain/SwapChain.h"
#include "Shader/SlangContext.h"
#include "SyncObjects/SynchronizationObjects.h"
#include "CommandPool/CommandPool.h"
#include "GraphicsPipeline/GraphicsPipeline.h"

#include "VulkanConfig.h"

class VulkanRenderer {

public:
    VulkanInstance vulkanInstance;
    WindowSurface windowSurface;
    Device device;
    Allocator allocator;
    DepthAttachment depthAttachment;
    SwapChain swapChain;
    SlangContext slangContext;
    SynchronizationObjects syncObjects;
    CommandPool commandPool;

    std::unordered_map<Shader*, std::vector<Model*>> shaderMap;

    VulkanRenderer();

    glm::vec3 processInputs(GLFWwindow* window, glm::vec3 camPos);
    void cleanUp();

private:
    void setUpRenderer();

};


#endif