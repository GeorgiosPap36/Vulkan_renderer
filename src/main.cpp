#include <cassert>
#include <iostream>
#include <vector>

#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

#include "volk.h"

#define VMA_IMPLEMENTATION
#include "vk_mem_alloc.h"


const uint32_t WIDTH = 1280;
const uint32_t HEIGHT = 720;
const char* WINDOW_TITLE = "Vulkan Renderer";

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
    VkSurfaceCapabilitiesKHR &surfaceCaps, const uint32_t deviceIndex) {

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
    uint32_t queueFamily = 0;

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
    chooseDeviceAndQueue(instance, surface, device, queue, devices, surfaceCaps, deviceIndex);

    VmaAllocator allocator;
    createVmaAllocator(instance, device, devices[deviceIndex], allocator);

    VkSwapchainKHR swapChain;
    std::vector<VkImage> swapChainImages;
    std::vector<VkImageView> swapChainImageViews;
    createSwapChain(surface, device, surfaceCaps, swapChain, swapChainImages, swapChainImageViews);

    VkImage depthImage;
    VkFormat depthFormat = VK_FORMAT_UNDEFINED;
    VkImageView depthImageView;
    VmaAllocation depthImageAllocation;

    createDepthAttachment(devices[deviceIndex], device, allocator, depthImage, depthFormat, depthImageView, depthImageAllocation);






    glfwTerminate();

    return 0;
}
