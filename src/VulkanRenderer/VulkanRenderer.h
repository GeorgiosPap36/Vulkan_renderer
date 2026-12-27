#ifndef VULKAN_RENDERER_H
#define VULKAN_RENDERER_H

#include <memory>

#include "VulkanInstance/VulkanInstance.h"
#include "Window/WindowSurface.h"
#include "Device/Device.h"
#include "Allocator/Allocator.h"
#include "DepthAttachment/DepthAttachment.h"
#include "SwapChain/SwapChain.h"
#include "Shader/SlangContext.h"
#include "SyncObjects/SynchronizationObjects.h"
#include "CommandPool/CommandPool.h"
#include "DescriptorPool/DescriptorPool.h"
#include "Shader/GraphicsShader.h"
#include "Shader/ComputeShader.h"
#include "Model/GameObject.h"
#include "Scene/Scene.h"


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
    DescriptorPool descriptorPool{};
    std::unique_ptr<Scene> scene;

    std::unordered_map<GraphicsShader*, std::vector<GameObject*>> graphicsShaders;
    std::vector<ComputeShader*> computeShaders;

    VulkanRenderer(Scene *scene);

private:
    double deltaTime = 0;
    uint64_t frames = 0;
    uint64_t updates = 0;

    void loop();
    void update();
    void render(double interpolation);
    void displayFPSAndUPS(double &displayTimer);

    void setUpRenderer();
    void cleanUp();

};


#endif