find_package(Vulkan REQUIRED)

message(STATUS "Found Vulkan: ${Vulkan_LIBRARY}")

add_library(VulkanRHI STATIC
    Private/VMA/vma.cpp
    
    Private/VulkanRHI.cpp
    Private/VulkanRHIModule.cpp
    Private/VulkanChecks.cpp
    Private/VulkanUtils.cpp
    Private/VulkanInstance.cpp
    Private/VulkanValidation.cpp
    Private/VulkanDevice.cpp
    Private/VulkanDeviceFeatures.cpp
    Private/VulkanSwapchain.cpp

    Private/VulkanSemaphore.cpp
    
)

target_include_directories(VulkanRHI PRIVATE
    Public
    Private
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