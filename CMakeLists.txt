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
target_compile_definitions(volk PRIVATE VK_NO_PROTOTYPES)
target_link_libraries(volk PUBLIC Vulkan::Vulkan)

# Application
set(SOURCES
        src/main.cpp
        src/VulkanRenderer/VulkanRenderer.cpp
        src/VulkanRenderer/Helper/HelperMethods.cpp
        src/VulkanRenderer/Device/Device.cpp
        src/VulkanRenderer/Window/WindowSurface.cpp
        src/VulkanRenderer/SwapChain/SwapChain.cpp
        src/VulkanRenderer/DepthAttachment/DepthAttachment.cpp
        src/VulkanRenderer/SyncObjects/SynchronizationObjects.cpp
        src/VulkanRenderer/CommandPool/CommandPool.cpp
        src/VulkanRenderer/GraphicsPipeline/GraphicsPipeline.cpp
        src/VulkanRenderer/VulkanInstance/VulkanInstance.cpp
        src/VulkanRenderer/DescriptorPool/DescriptorPool.cpp
        src/VulkanRenderer/Allocator/Allocator.cpp
        src/VulkanRenderer/Shader/SlangContext.cpp
        src/VulkanRenderer/Shader/Shader.cpp
        src/VulkanRenderer/Model/Model.cpp
        src/VulkanRenderer/Model/GameObject.cpp

        src/Shaders/TutorialShader.cpp
)

add_executable(${NAME} ${SOURCES})

target_include_directories(${NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/vma
        ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/tinyobj
)

target_compile_definitions(${PROJECT_NAME} PRIVATE VK_NO_PROTOTYPES)
target_compile_features(${NAME} PRIVATE cxx_std_20)
target_link_libraries(${NAME} PRIVATE
        volk
        ktx
        glfw
        glm::glm
        slang::slang
)