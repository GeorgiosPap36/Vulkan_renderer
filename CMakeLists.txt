cmake_minimum_required(VERSION 4.1 FATAL_ERROR)

set(NAME Vulkan_renderer)
project(${NAME})

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Vulkan REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(slang CONFIG REQUIRED)

# KTX
set(KTX_DIR ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/ktx)
set(KTX_SOURCES
        ${KTX_DIR}/lib/texture.c
        ${KTX_DIR}/lib/hashlist.c
        ${KTX_DIR}/lib/checkheader.c
        ${KTX_DIR}/lib/swap.c
        ${KTX_DIR}/lib/memstream.c
        ${KTX_DIR}/lib/filestream.c
        ${KTX_DIR}/lib/vkloader.c
)
add_library(ktx STATIC ${KTX_SOURCES})
target_include_directories(ktx PUBLIC
        ${KTX_DIR}/include
        ${KTX_DIR}/other_include
)
target_link_libraries(ktx PRIVATE Vulkan::Vulkan)

# Volk
add_library(volk STATIC dependencies/volk/volk.c)
target_include_directories(volk PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/volk
)
target_compile_definitions(volk PUBLIC VK_NO_PROTOTYPES)
target_link_libraries(volk PUBLIC Vulkan::Vulkan)

# Vulkan Renderer
set(VULKAN_RENDERER_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/VulkanRenderer)
set(VULKAN_RENDERER_SOURCES
        ${VULKAN_RENDERER_DIR}/VulkanRenderer.cpp
        ${VULKAN_RENDERER_DIR}/Helper/HelperMethods.cpp
        ${VULKAN_RENDERER_DIR}/Device/Device.cpp
        ${VULKAN_RENDERER_DIR}/Window/WindowSurface.cpp
        ${VULKAN_RENDERER_DIR}/SwapChain/SwapChain.cpp
        ${VULKAN_RENDERER_DIR}/DepthAttachment/DepthAttachment.cpp
        ${VULKAN_RENDERER_DIR}/SyncObjects/SynchronizationObjects.cpp
        ${VULKAN_RENDERER_DIR}/CommandPool/CommandPool.cpp
        ${VULKAN_RENDERER_DIR}/Pipeline/GraphicsPipeline.cpp
        ${VULKAN_RENDERER_DIR}/VulkanInstance/VulkanInstance.cpp
        ${VULKAN_RENDERER_DIR}/DescriptorPool/DescriptorPool.cpp
        ${VULKAN_RENDERER_DIR}/Allocator/Allocator.cpp
        ${VULKAN_RENDERER_DIR}/Shader/SlangContext.cpp
        ${VULKAN_RENDERER_DIR}/Shader/Shader.cpp
        ${VULKAN_RENDERER_DIR}/Model/Model.cpp
        ${VULKAN_RENDERER_DIR}/Model/GameObject.cpp
        ${VULKAN_RENDERER_DIR}/Camera/CameraController.cpp
        ${VULKAN_RENDERER_DIR}/Scene/Scene.cpp
        ${VULKAN_RENDERER_DIR}/Shader/GraphicsShader.cpp
        ${VULKAN_RENDERER_DIR}/Shader/ComputeShader.cpp
        ${VULKAN_RENDERER_DIR}/Pipeline/ComputePipeline.cpp
)
add_library(vulkan_renderer STATIC ${VULKAN_RENDERER_SOURCES})
target_include_directories(vulkan_renderer PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/vma
        ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/tinyobj
)
target_link_libraries(vulkan_renderer PUBLIC
        volk
        ktx
        glfw
        glm::glm
        slang::slang
)

# Application
set(SOURCES
        src/main.cpp
        src/Scene/TestScene.cpp
        src/Camera/TestCameraController.cpp
        src/Shaders/TestGraphicsShader.cpp
        src/Shaders/TestComputeShader.cpp
        src/Shaders/TestChangeColorComputeShader.cpp
)
add_executable(${NAME} ${SOURCES})
target_compile_features(${NAME} PRIVATE cxx_std_20)
target_link_libraries(${NAME} PRIVATE
        vulkan_renderer
)