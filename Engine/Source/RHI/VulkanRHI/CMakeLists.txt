find_package(Vulkan REQUIRED)

message(STATUS "Found Vulkan: ${Vulkan_LIBRARY}")

include("${CMAKE_CURRENT_SOURCE_DIR}/VulkanShaders.cmake")

add_library(VulkanRHI STATIC
    Private/VMA/vma.cpp

    Private/VulkanFunctions.cpp
    Private/VulkanRHI.cpp
    Private/VulkanRHIModule.cpp
    Private/VulkanAllocator.cpp
    Private/VulkanChecks.cpp
    Private/VulkanUtils.cpp
    Private/VulkanInstance.cpp
    Private/VulkanValidation.cpp
    Private/VulkanDevice.cpp
    Private/VulkanDeviceFeatures.cpp
    Private/VulkanSwapchain.cpp
    Private/VulkanQueue.hpp
    Private/VulkanShader.cpp

    Private/VulkanCommand/VulkanCommandList.cpp
    Private/VulkanCommand/VulkanCommandPool.cpp

    Private/VulkanSemaphore.cpp
    Private/VulkanSyncronization/VulkanBarrier.cpp
    Private/VulkanSyncronization/VulkanFence.cpp



    Private/VulkanResources/VulkanAllocation.cpp
    Private/VulkanResources/VulkanBuffer.cpp
    Private/VulkanResources/VulkanImage.cpp
    Private/VulkanResources/VulkanImageView.cpp
    Private/VulkanResources/VulkanSampler.cpp
    
)

target_include_directories(VulkanRHI 
PRIVATE
    Public
PRIVATE
    Private
    Private/volk
    ${PROJECT_SOURCE_DIR}/Engine/Source/Platform/Public
)

if(WIN32)
    target_compile_definitions(VulkanRHI PRIVATE
        VK_USE_PLATFORM_WIN32_KHR
    )

elseif(UNIX AND NOT APPLE)
    if(USE_X11)
        target_compile_definitions(VulkanRHI PRIVATE
            VK_USE_PLATFORM_XLIB_KHR
        )
    else()
        target_compile_definitions(VulkanRHI PRIVATE
            VK_USE_PLATFORM_WAYLAND_KHR
        )
    endif()
endif()



target_link_libraries(VulkanRHI PRIVATE
    RHI
    Vulkan::Vulkan

)


