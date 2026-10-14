#include <cassert>
#include <iostream>
#include <vector>

#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <volk.h>

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

#define VMA_IMPLEMENTATION
#include <vk_mem_alloc.h>

#include <ktx.h>
#include <ktxvulkan.h>

#include "slang/slang.h"
#include "slang/slang-com-ptr.h"


constexpr uint32_t WIDTH = 1280;
constexpr uint32_t HEIGHT = 720;
const char* WINDOW_TITLE = "Vulkan Renderer";

constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 2;

struct Vertex {
    glm::vec3 pos;
    glm::vec3 normal;
    glm::vec2 uv;
};

struct ShaderData {
    glm::mat4 projection;
    glm::mat4 view;
    glm::mat4 model[3];
    glm::vec4 lightPos{ 0.0f, -10.0f, 10.0f, 0.0f };
    uint32_t selected{1};
} shaderData{};

struct ShaderDataBuffer {
    VmaAllocation allocation { VK_NULL_HANDLE };
    VmaAllocationInfo allocationInfo {};
    VkBuffer buffer { VK_NULL_HANDLE };
    VkDeviceAddress deviceAddress{};
};

struct Texture {
    VmaAllocation allocation{ VK_NULL_HANDLE };
    VkImage image { VK_NULL_HANDLE };
    VkImageView view { VK_NULL_HANDLE };
    VkSampler sampler { VK_NULL_HANDLE };
};


static void chk(const VkResult result) {
    if (result != VK_SUCCESS) {
        std::cerr << "Vulkan call returned an error (" << result << ")" << std::endl;
        exit(result);
    }
}

static void chk(const uint32_t i) {
    if (i != GLFW_TRUE) {
        std::cerr << "GLFW call returned error" << std::endl;
        exit(i);
    }
}

void createVulkanInstance(VkInstance &instance) {
    if (!glfwInit()) {
        std::cerr << "GLFW initialization failed!" << std::endl;
    }

    chk(volkInitialize());

    VkApplicationInfo appInfo {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pApplicationName = "Vulkan renderer",
        .apiVersion = VK_API_VERSION_1_3
    };

    uint32_t instanceExtensionsCount = 0;
    const char** instanceExtensions = glfwGetRequiredInstanceExtensions(&instanceExtensionsCount);

    VkInstanceCreateInfo instanceCI {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo = &appInfo,
        .enabledExtensionCount = instanceExtensionsCount,
        .ppEnabledExtensionNames = instanceExtensions
    };

    chk(vkCreateInstance(&instanceCI, nullptr, &instance));
    volkLoadInstance(instance);
}

void chooseDeviceAndQueue(VkInstance instance, VkSurfaceKHR surface, VkDevice &device, VkQueue &queue, std::vector<VkPhysicalDevice> &devices,
    VkSurfaceCapabilitiesKHR &surfaceCaps, const uint32_t deviceIndex, uint32_t &queueFamily) {

    // Choose physical device
    uint32_t deviceCount = 0;
    chk(vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr));

    devices.resize(deviceCount);

    std::cout << "Found: " << deviceCount << " devices" << std::endl;
    chk(vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data()));

    VkPhysicalDeviceProperties2 deviceProperties = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2
    };
    vkGetPhysicalDeviceProperties2(devices[deviceIndex], &deviceProperties);
    std::cout << "Selected device: " << deviceProperties.properties.deviceName <<  std::endl;

    // Check surface capabilities
    chk(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(devices[deviceIndex], surface, &surfaceCaps));

    // Choose queueFamily
    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(devices[deviceIndex], &queueFamilyCount, nullptr);
    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(devices[deviceIndex], &queueFamilyCount, queueFamilies.data());

    // Find the first queueFamily, in our device, that supports graphics and compute operations
    const VkQueueFlags requiredFlags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    for (size_t i = 0; i < queueFamilies.size(); i++) {
        if ((queueFamilies[i].queueFlags & requiredFlags) == requiredFlags) {
            queueFamily = i;
            break;
        }
    }

    chk(glfwGetPhysicalDevicePresentationSupport(instance, devices[deviceIndex], queueFamily));

    const float queuePriorities = 1.0f;
    VkDeviceQueueCreateInfo queueCI {
        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
        .queueFamilyIndex = queueFamily,
        .queueCount = 1,
        .pQueuePriorities = &queuePriorities
    };

    const std::vector<const char*> deviceExtensions { VK_KHR_SWAPCHAIN_EXTENSION_NAME };

    // Enable device features
    VkPhysicalDeviceVulkan12Features enabledVk12Features {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
        .descriptorIndexing = true,
        .shaderSampledImageArrayNonUniformIndexing = true,
        .descriptorBindingVariableDescriptorCount = true,
        .runtimeDescriptorArray = true,
        .bufferDeviceAddress = true
    };

    VkPhysicalDeviceVulkan13Features enabledVk13Features {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
        .pNext = &enabledVk12Features,
        .synchronization2 = true,
        .dynamicRendering = true
    };

    VkPhysicalDeviceFeatures enabledVk10Features {
        .samplerAnisotropy = VK_TRUE
    };

    // Create device info
    VkDeviceCreateInfo deviceCI {
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext = &enabledVk13Features,
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &queueCI,
        .enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size()),
        .ppEnabledExtensionNames = deviceExtensions.data(),
        .pEnabledFeatures = &enabledVk10Features
    };

    // Create device
    chk(vkCreateDevice(devices[deviceIndex], &deviceCI, nullptr, &device));
    // Get queue
    vkGetDeviceQueue(device, queueFamily, 0, &queue);
}

void createVmaAllocator(VkInstance instance, VkDevice device, VkPhysicalDevice physicalDevice, VmaAllocator &allocator) {
    VmaVulkanFunctions vkFunctions {
        .vkGetInstanceProcAddr = vkGetInstanceProcAddr,
        .vkGetDeviceProcAddr = vkGetDeviceProcAddr,
        .vkCreateImage = vkCreateImage
    };

    VmaAllocatorCreateInfo vmaAllocatorCI {
        .flags = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT,
        .physicalDevice = physicalDevice,
        .device = device,
        .pVulkanFunctions = &vkFunctions,
        .instance = instance,
    };

    chk(vmaCreateAllocator(&vmaAllocatorCI, &allocator));
}

void createWindowAndSurface(VkInstance instance, GLFWwindow* &window, VkSurfaceKHR &surface) {
    // Don't create graphics API for the window (e.g. OpenGL), since the window will be used with a Vulkan surface.
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    window = glfwCreateWindow(WIDTH, HEIGHT, WINDOW_TITLE, nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window!" << std::endl;
        exit(-1);
    }

    chk(glfwCreateWindowSurface(instance, window, nullptr, &surface));
}

void createSwapChain(VkSurfaceKHR surface, VkDevice device, VkSurfaceCapabilitiesKHR surfaceCaps,
    VkSwapchainKHR &swapChain, std::vector<VkImage> &swapChainImages, std::vector<VkImageView> &swapChainImageViews) {

    VkExtent2D swapChainExtent = surfaceCaps.currentExtent;
    if (surfaceCaps.currentExtent.width == 0xFFFFFFFF) {
        swapChainExtent = {
            .width = static_cast<uint32_t>(WIDTH),
            .height = static_cast<uint32_t>(HEIGHT)
        };
    }

    const VkFormat imageFormat = VK_FORMAT_B8G8R8A8_SRGB;
    const VkSwapchainCreateInfoKHR swapChainCI {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .surface = surface,
        .minImageCount = surfaceCaps.minImageCount,
        .imageFormat = imageFormat,
        .imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR,
        .imageExtent {.width = swapChainExtent.width, .height = swapChainExtent.height},
        .imageArrayLayers = 1,
        .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
        .preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
        .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode = VK_PRESENT_MODE_FIFO_KHR
    };

    chk(vkCreateSwapchainKHR(device, &swapChainCI, nullptr, &swapChain));

    uint32_t imageCount = 0;
    chk(vkGetSwapchainImagesKHR(device, swapChain, &imageCount, nullptr));

    swapChainImages.resize(imageCount);
    chk(vkGetSwapchainImagesKHR(device, swapChain, &imageCount, swapChainImages.data()));
    swapChainImageViews.resize(imageCount);
}

void createDepthAttachment(VkPhysicalDevice physicalDevice, VkDevice device, VmaAllocator allocator,
    VkImage &depthImage, VkFormat &depthFormat, VkImageView &depthImageView, VmaAllocation &depthImageAllocation) {

    std::vector<VkFormat> depthFormatList = {VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT};
    for (VkFormat& format : depthFormatList) {
        VkFormatProperties2 formatProperties {.sType = VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_2};
        vkGetPhysicalDeviceFormatProperties2(physicalDevice, format, &formatProperties);
        if (formatProperties.formatProperties.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT) {
            depthFormat = format;
            break;
        }
    }

    VkImageCreateInfo depthImageCI {
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = depthFormat,
        .extent {.width = static_cast<uint32_t>(WIDTH), .height = static_cast<uint32_t>(HEIGHT), .depth = 1},
        .mipLevels = 1,
        .arrayLayers = 1,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
    };
    VmaAllocationCreateInfo allocationCI {
        .flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT,
        .usage = VMA_MEMORY_USAGE_AUTO
    };

    chk(vmaCreateImage(allocator, &depthImageCI, &allocationCI, &depthImage, &depthImageAllocation, nullptr));

    VkImageViewCreateInfo depthImageViewCI {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = depthImage,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = depthFormat,
        .subresourceRange {.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT, .levelCount =  1, .layerCount = 1}
    };
    chk(vkCreateImageView(device, &depthImageViewCI, nullptr, &depthImageView));
}

void loadObj(VmaAllocator allocator, std::vector<Vertex> &vertices, std::vector<uint16_t> &indices, VkBuffer &vBuffer, const char* objPath) {
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    chk(tinyobj::LoadObj(&attrib, &shapes, &materials, nullptr, nullptr, objPath));

    for (auto& index : shapes[0].mesh.indices) {
        Vertex v {
            .pos = { attrib.vertices[index.vertex_index * 3], -attrib.vertices[index.vertex_index * 3 + 1], attrib.vertices[index.vertex_index * 3 + 2] },
            .normal = { attrib.normals[index.normal_index * 3], -attrib.normals[index.normal_index * 3 + 1], attrib.normals[index.normal_index * 3 + 2] },
            .uv = { attrib.texcoords[index.texcoord_index * 2], 1.0 - attrib.texcoords[index.texcoord_index * 2 + 1] }
        };
        vertices.push_back(v);
        indices.push_back(indices.size());
    }

    VkDeviceSize vBufferSize = sizeof(Vertex) * vertices.size();
    VkDeviceSize iBufferSize = sizeof(uint16_t) * indices.size();
    VkBufferCreateInfo bufferCI {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = vBufferSize + iBufferSize,
        .usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT
    };

    VmaAllocationCreateInfo vBufferAllocCI {
        .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_ALLOW_TRANSFER_INSTEAD_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
        .usage = VMA_MEMORY_USAGE_AUTO
    };

    VmaAllocation vBufferAllocation;
    VmaAllocationInfo vBufferAllocInfo {};
    chk(vmaCreateBuffer(allocator, &bufferCI, &vBufferAllocCI, &vBuffer, &vBufferAllocation, &vBufferAllocInfo));

    memcpy(vBufferAllocInfo.pMappedData, vertices.data(), vBufferSize);
    memcpy(static_cast<char*>(vBufferAllocInfo.pMappedData) + vBufferSize, indices.data(), iBufferSize);
}

void createCommandPool(VkDevice device, uint32_t queueFamily, std::array<VkCommandBuffer, MAX_FRAMES_IN_FLIGHT> &commandBuffers, VkCommandPool &commandPool) {
    VkCommandPoolCreateInfo commandPoolCI{
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
        .queueFamilyIndex = queueFamily
    };
    chk(vkCreateCommandPool(device, &commandPoolCI, nullptr, &commandPool));

    VkCommandBufferAllocateInfo cbAllocCI{
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = commandPool,
        .commandBufferCount = MAX_FRAMES_IN_FLIGHT
    };
    chk(vkAllocateCommandBuffers(device, &cbAllocCI, commandBuffers.data()));
}

void createFencesAndSemaphores(VkDevice device, const std::vector<VkImage> &swapChainImages,
    std::array<VkFence, MAX_FRAMES_IN_FLIGHT> &fences, std::array<VkSemaphore, MAX_FRAMES_IN_FLIGHT> &imageAcquiredSemaphores, std::vector<VkSemaphore> &renderCompleteSemaphores) {

    VkSemaphoreCreateInfo semaphoreCI{
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO
    };
    VkFenceCreateInfo fenceCI{
        .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
        .flags = VK_FENCE_CREATE_SIGNALED_BIT
    };
    for (auto i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        chk(vkCreateFence(device, &fenceCI, nullptr, &fences[i]));
        chk(vkCreateSemaphore(device, &semaphoreCI, nullptr, &imageAcquiredSemaphores[i]));
    }
    renderCompleteSemaphores.resize(swapChainImages.size());
    for (auto& semaphore : renderCompleteSemaphores) {
        chk(vkCreateSemaphore(device, &semaphoreCI, nullptr, &semaphore));
    }
}

void createShaderBuffers(VkDevice device, VmaAllocator allocator, std::array<ShaderDataBuffer, MAX_FRAMES_IN_FLIGHT> &shaderDataBuffers) {

    for (auto i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        VkBufferCreateInfo uBufferCI{
            .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
            .size = sizeof(ShaderData),
            .usage = VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT
        };
        VmaAllocationCreateInfo uBufferAllocCI{
            .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_ALLOW_TRANSFER_INSTEAD_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
            .usage = VMA_MEMORY_USAGE_AUTO
        };
        chk(vmaCreateBuffer(allocator, &uBufferCI, &uBufferAllocCI, &shaderDataBuffers[i].buffer, &shaderDataBuffers[i].allocation, &shaderDataBuffers[i].allocationInfo));

        VkBufferDeviceAddressInfo uBufferBdaInfo{
            .sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,
            .buffer = shaderDataBuffers[i].buffer
        };
        shaderDataBuffers[i].deviceAddress = vkGetBufferDeviceAddress(device, &uBufferBdaInfo);
    }
}

void loadTextures(VkDevice device, VkQueue queue, VmaAllocator allocator, VkCommandPool commandPool, std::vector<VkDescriptorImageInfo> &textureDescriptors, std::array<Texture, 3> &textures) {
    for (auto i = 0; i < textures.size(); i++) {
        ktxTexture* ktxTexture{ nullptr };
        std::string filename = "../assets/models/suzanne/suzanne" + std::to_string(i) + ".ktx";
        ktxTexture_CreateFromNamedFile(filename.c_str(), KTX_TEXTURE_CREATE_LOAD_IMAGE_DATA_BIT, &ktxTexture);
        VkImageCreateInfo texImgCI{
            .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
            .imageType = VK_IMAGE_TYPE_2D,
            .format = ktxTexture_GetVkFormat(ktxTexture),
            .extent = {.width = ktxTexture->baseWidth, .height = ktxTexture->baseHeight, .depth = 1 },
            .mipLevels = ktxTexture->numLevels,
            .arrayLayers = 1,
            .samples = VK_SAMPLE_COUNT_1_BIT,
            .tiling = VK_IMAGE_TILING_OPTIMAL,
            .usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
        };
        VmaAllocationCreateInfo texImageAllocCI{ .usage = VMA_MEMORY_USAGE_AUTO };
        chk(vmaCreateImage(allocator, &texImgCI, &texImageAllocCI, &textures[i].image, &textures[i].allocation, nullptr));
        VkImageViewCreateInfo texViewCI {
            .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
            .image = textures[i].image,
            .viewType = VK_IMAGE_VIEW_TYPE_2D,
            .format = texImgCI.format,
            .subresourceRange = {.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .levelCount = ktxTexture->numLevels, .layerCount = 1 }
        };
        chk(vkCreateImageView(device, &texViewCI, nullptr, &textures[i].view));
        // Upload
        VkBuffer imgSrcBuffer{};
        VmaAllocation imgSrcAllocation{};
        VkBufferCreateInfo imgSrcBufferCI {
            .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
            .size = (uint32_t)ktxTexture->dataSize,
            .usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT
        };
        VmaAllocationCreateInfo imgSrcAllocCI{
            .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
            .usage = VMA_MEMORY_USAGE_AUTO
        };
        VmaAllocationInfo imgSrcAllocInfo{};
        chk(vmaCreateBuffer(allocator, &imgSrcBufferCI, &imgSrcAllocCI, &imgSrcBuffer, &imgSrcAllocation, &imgSrcAllocInfo));
        memcpy(imgSrcAllocInfo.pMappedData, ktxTexture->pData, ktxTexture->dataSize);
        VkFenceCreateInfo fenceOneTimeCI{
            .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO
        };
        VkFence fenceOneTime{};
        chk(vkCreateFence(device, &fenceOneTimeCI, nullptr, &fenceOneTime));
        VkCommandBuffer cbOneTime{};
        VkCommandBufferAllocateInfo cbOneTimeAI{
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
            .commandPool = commandPool,
            .commandBufferCount = 1
        };
        chk(vkAllocateCommandBuffers(device, &cbOneTimeAI, &cbOneTime));
        VkCommandBufferBeginInfo cbOneTimeBI{
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
            .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT
        };
        chk(vkBeginCommandBuffer(cbOneTime, &cbOneTimeBI));
        VkImageMemoryBarrier2 barrierTexImage{
            .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
            .srcStageMask = VK_PIPELINE_STAGE_2_NONE,
            .srcAccessMask = VK_ACCESS_2_NONE,
            .dstStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT,
            .dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT,
            .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            .image = textures[i].image,
            .subresourceRange = { .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .levelCount = ktxTexture->numLevels, .layerCount = 1 }
        };
        VkDependencyInfo barrierTexInfo{ .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .imageMemoryBarrierCount = 1, .pImageMemoryBarriers = &barrierTexImage };
        vkCmdPipelineBarrier2(cbOneTime, &barrierTexInfo);
        std::vector<VkBufferImageCopy> copyRegions{};
        for (auto j = 0; j < ktxTexture->numLevels; j++) {
            ktx_size_t mipOffset{0};
            KTX_error_code ret = ktxTexture_GetImageOffset(ktxTexture, j, 0, 0, &mipOffset);
            copyRegions.push_back({
                .bufferOffset = mipOffset,
                .imageSubresource{.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .mipLevel = static_cast<uint32_t>(j), .layerCount = 1},
                .imageExtent{.width = ktxTexture->baseWidth >> j, .height = ktxTexture->baseHeight >> j, .depth = 1 },
            });
        }
        vkCmdCopyBufferToImage(cbOneTime, imgSrcBuffer, textures[i].image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, static_cast<uint32_t>(copyRegions.size()), copyRegions.data());
        VkImageMemoryBarrier2 barrierTexRead{
            .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
            .srcStageMask = VK_PIPELINE_STAGE_TRANSFER_BIT,
            .srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
            .dstStageMask = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
            .dstAccessMask = VK_ACCESS_SHADER_READ_BIT,
            .oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            .newLayout = VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL,
            .image = textures[i].image,
            .subresourceRange = {
                .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                .levelCount = ktxTexture->numLevels,
                .layerCount = 1
            }
        };
        barrierTexInfo.pImageMemoryBarriers = &barrierTexRead;
        vkCmdPipelineBarrier2(cbOneTime, &barrierTexInfo);
        chk(vkEndCommandBuffer(cbOneTime));
        VkCommandBufferSubmitInfo cbOneTimeSubmitInfo{
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
            .commandBuffer = cbOneTime
        };
        VkSubmitInfo2 oneTimeSI{
            .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
            .commandBufferInfoCount = 1,
            .pCommandBufferInfos = &cbOneTimeSubmitInfo
        };
        chk(vkQueueSubmit2(queue, 1, &oneTimeSI, fenceOneTime));
        chk(vkWaitForFences(device, 1, &fenceOneTime, VK_TRUE, UINT64_MAX));
        vkDestroyFence(device, fenceOneTime, nullptr);
        vmaDestroyBuffer(allocator, imgSrcBuffer, imgSrcAllocation);
        // Sampler
        VkSamplerCreateInfo samplerCI{
            .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
            .magFilter = VK_FILTER_LINEAR,
            .minFilter = VK_FILTER_LINEAR,
            .mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR,
            .anisotropyEnable = VK_TRUE,
            .maxAnisotropy = 8.0f,
            .maxLod = static_cast<float>(ktxTexture->numLevels),
        };
        chk(vkCreateSampler(device, &samplerCI, nullptr, &textures[i].sampler));
        ktxTexture_Destroy(ktxTexture);
        textureDescriptors.push_back({
            .sampler = textures[i].sampler, .imageView = textures[i].view,
            .imageLayout = VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL
        });
    }
}

void createTextureDescriptors(VkDevice device, std::vector<VkDescriptorImageInfo> textureDescriptors, std::array<Texture, 3> textures,
    VkDescriptorPool &descriptorPool, VkDescriptorSetLayout &descriptorSetLayoutTex, VkDescriptorSet &descriptorSetTex) {

    // Descriptor (indexing)
    VkDescriptorBindingFlags descVariableFlag = VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT;
    VkDescriptorSetLayoutBindingFlagsCreateInfo descBindingFlags{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO,
        .bindingCount = 1,
        .pBindingFlags = &descVariableFlag
    };
    VkDescriptorSetLayoutBinding descLayoutBindingTex{
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .descriptorCount = static_cast<uint32_t>(textures.size()),
        .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT
    };
    VkDescriptorSetLayoutCreateInfo descLayoutTexCI{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .pNext = &descBindingFlags,
        .bindingCount = 1,
        .pBindings = &descLayoutBindingTex
    };
    chk(vkCreateDescriptorSetLayout(device, &descLayoutTexCI, nullptr, &descriptorSetLayoutTex));
    VkDescriptorPoolSize poolSize{
        .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .descriptorCount = static_cast<uint32_t>(textures.size())
    };
    VkDescriptorPoolCreateInfo descPoolCI{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .maxSets = 1,
        .poolSizeCount = 1,
        .pPoolSizes = &poolSize
    };
    chk(vkCreateDescriptorPool(device, &descPoolCI, nullptr, &descriptorPool));
    uint32_t variableDescCount{ static_cast<uint32_t>(textures.size()) };
    VkDescriptorSetVariableDescriptorCountAllocateInfo variableDescCountAI{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_ALLOCATE_INFO_EXT,
        .descriptorSetCount = 1,
        .pDescriptorCounts = &variableDescCount
    };
    VkDescriptorSetAllocateInfo texDescSetAlloc{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO, .pNext = &variableDescCountAI,
        .descriptorPool = descriptorPool,
        .descriptorSetCount = 1,
        .pSetLayouts = &descriptorSetLayoutTex
    };
    chk(vkAllocateDescriptorSets(device, &texDescSetAlloc, &descriptorSetTex));
    VkWriteDescriptorSet writeDescSet{
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = descriptorSetTex,
        .dstBinding = 0,
        .descriptorCount = static_cast<uint32_t>(textureDescriptors.size()),
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .pImageInfo = textureDescriptors.data()
    };
    vkUpdateDescriptorSets(device, 1, &writeDescSet, 0, nullptr);
}

void loadShader(VkDevice device, Slang::ComPtr<slang::IGlobalSession> &slangGlobalSession, const char* shaderPath) {
    slang::createGlobalSession(slangGlobalSession.writeRef());
    auto slangTargets{
        std::to_array<slang::TargetDesc>({
            {
                .format = SLANG_SPIRV,
                .profile = slangGlobalSession->findProfile("spirv_1_4")
            }
        })
    };
    auto slangOptions{
        std::to_array<slang::CompilerOptionEntry>({
            {
                slang::CompilerOptionName::EmitSpirvDirectly,
                {slang::CompilerOptionValueKind::Int, 1}
            }
        })
    };
    slang::SessionDesc slangSessionDesc{
        .targets = slangTargets.data(),
        .targetCount = static_cast<SlangInt>(slangTargets.size()),
        .defaultMatrixLayoutMode = SLANG_MATRIX_LAYOUT_COLUMN_MAJOR,
        .compilerOptionEntries = slangOptions.data(),
        .compilerOptionEntryCount = static_cast<uint32_t>(slangOptions.size())
    };
    Slang::ComPtr<slang::ISession> slangSession;
    slangGlobalSession->createSession(slangSessionDesc, slangSession.writeRef());

    Slang::ComPtr<slang::IModule> slangModule{
        slangSession->loadModuleFromSource("triangle", shaderPath, nullptr, nullptr)
    };
    Slang::ComPtr<ISlangBlob> spirv;
    slangModule->getTargetCode(0, spirv.writeRef());

    VkShaderModuleCreateInfo shaderModuleCI{
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .codeSize = spirv->getBufferSize(),
        .pCode = (uint32_t*)spirv->getBufferPointer()
    };
    VkShaderModule shaderModule{};
    chk(vkCreateShaderModule(device, &shaderModuleCI, nullptr, &shaderModule));
}

int main() {
    std::cout << "Starting application" << std::endl;

    VkInstance instance;
    createVulkanInstance(instance);

    GLFWwindow* window = nullptr;
    VkSurfaceKHR surface;
    createWindowAndSurface(instance, window, surface);

    constexpr uint32_t deviceIndex = 0;
    std::vector<VkPhysicalDevice> devices;
    VkDevice device;
    VkQueue queue;
    VkSurfaceCapabilitiesKHR surfaceCaps {};
    uint32_t queueFamily = 0;
    chooseDeviceAndQueue(instance, surface, device, queue, devices, surfaceCaps, deviceIndex, queueFamily);

    VmaAllocator allocator;
    createVmaAllocator(instance, device, devices[deviceIndex], allocator);

    VkSwapchainKHR swapChain;
    std::vector<VkImage> swapChainImages {};
    std::vector<VkImageView> swapChainImageViews;
    createSwapChain(surface, device, surfaceCaps, swapChain, swapChainImages, swapChainImageViews);

    VkImage depthImage;
    VkFormat depthFormat = VK_FORMAT_UNDEFINED;
    VkImageView depthImageView;
    VmaAllocation depthImageAllocation;
    createDepthAttachment(devices[deviceIndex], device, allocator, depthImage, depthFormat, depthImageView, depthImageAllocation);

    std::vector<Vertex> vertices {};
    std::vector<uint16_t> indices {};
    VkBuffer vBuffer;
    loadObj(allocator, vertices, indices, vBuffer, "../assets/models/suzanne/suzanne.obj");
    std::cout << "Vertices: " << vertices.size() << ", Indices: " << indices.size() << std::endl;

    std::array<ShaderDataBuffer, MAX_FRAMES_IN_FLIGHT> shaderDataBuffers {};
    createShaderBuffers(device, allocator, shaderDataBuffers);

    std::array<VkFence, MAX_FRAMES_IN_FLIGHT> fences {};
    std::array<VkSemaphore, MAX_FRAMES_IN_FLIGHT> imageAcquiredSemaphores {};
    std::vector<VkSemaphore> renderCompleteSemaphores;
    createFencesAndSemaphores(device, swapChainImages, fences, imageAcquiredSemaphores, renderCompleteSemaphores);

    VkCommandPool commandPool;
    std::array<VkCommandBuffer, MAX_FRAMES_IN_FLIGHT> commandBuffers {};
    createCommandPool(device, queueFamily, commandBuffers, commandPool);

    std::vector<VkDescriptorImageInfo> textureDescriptors {};
    std::array<Texture, 3> textures {};
    VkDescriptorPool descriptorPool;
    VkDescriptorSetLayout descriptorSetLayoutTex;
    VkDescriptorSet descriptorSetTex;
    loadTextures(device, queue, allocator, commandPool, textureDescriptors, textures);
    createTextureDescriptors(device, textureDescriptors, textures, descriptorPool, descriptorSetLayoutTex, descriptorSetTex);

    Slang::ComPtr<slang::IGlobalSession> slangGlobalSession;
    loadShader(device, slangGlobalSession, "../shaders/TestShader.slang");

    glfwTerminate();

    return 0;
}
