#ifndef VULKAN_RENDERER_H
#define VULKAN_RENDERER_H

#include <iostream>
#include <format>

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
#include "Model/GameObject.h"
#include "Scene/Scene.h"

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
    DescriptorPool descriptorPool{};
    Scene scene;

    std::unordered_map<Shader*, std::vector<GameObject*>> shaderMap;

    VulkanRenderer(Scene &scene);

    void loop();
    void cleanUp(const std::vector<Model*> &models);

private:
    double deltaTime = 0;
    uint64_t frames = 0;
    uint64_t updates = 0;

    void update();
    void render(double interpolation);
    void displayFPSAndUPS(double &displayTimer);

    void setUpRenderer();

};


#endif