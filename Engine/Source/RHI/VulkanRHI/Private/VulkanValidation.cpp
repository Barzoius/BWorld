#include "VulkanValidation.hpp"


#include <iostream>
#include <cstring>
#include <stdexcept>

#include "VulkanChecks.hpp"


VulkanValidation::~VulkanValidation()
{
    destroy();
}


void VulkanValidation::create(VkInstance instance)
{
    if (!enabled) return;

    m_instance = instance;

    VkDebugUtilsMessengerCreateInfoEXT createInfo{};
    populate_create_info(createInfo);

    VK_ASSERT_MSG(CreateDebugUtilsMessengerEXT(
        m_instance,
        &createInfo,
        nullptr,
        &m_messenger
    ), "Failed to create Vulkan debug messenger!");

    LOG_INFO("Vulkan Validation Layer created!");
}


void VulkanValidation::destroy()
{
    if (m_messenger != VK_NULL_HANDLE &&
        m_instance != VK_NULL_HANDLE)
    {
        DestroyDebugUtilsMessengerEXT(
            m_instance,
            m_messenger,
            nullptr
        );

        m_messenger = VK_NULL_HANDLE;
    }

    m_instance = VK_NULL_HANDLE;
}

bool VulkanValidation::is_enabled() const noexcept
{
    return enabled;
}


bool VulkanValidation::check_layer_support() const
{
    uint32_t layerCount = 0;

    vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

    std::vector<VkLayerProperties> availableLayers(layerCount);

    vkEnumerateInstanceLayerProperties(
        &layerCount,
        availableLayers.data()
    );

    for (const char* requestedLayer : m_validationLayers)
    {
        bool found = false;

        for (const auto& availableLayer : availableLayers)
        {
            if (std::strcmp(
                requestedLayer,
                availableLayer.layerName
            ) == 0)
            {
                found = true;
                break;
            }
        }

        if (!found) return false;
    }

    return true;
}


void VulkanValidation::check_support() const
{
    if (enabled && !check_layer_support())
    {
        LOG_WARNING("Requested Vulkan validation layers are unavailable!");
    }
}


const std::vector<const char*>& VulkanValidation::get_layers() const noexcept
{
    return m_validationLayers;
}

void VulkanValidation::populate_create_info(
    VkDebugUtilsMessengerCreateInfoEXT& createInfo) const
{
    createInfo = {};

    createInfo.sType =
        VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;

    createInfo.messageSeverity =
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;

    createInfo.messageType =
        VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;

    createInfo.pfnUserCallback = debug_callback;
    createInfo.pUserData = nullptr;
}



VKAPI_ATTR VkBool32 VKAPI_CALL VulkanValidation::debug_callback(
    VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
    VkDebugUtilsMessageTypeFlagsEXT messageType,
    const VkDebugUtilsMessengerCallbackDataEXT* callbackData,
    void* userData)
{
    if (messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
    {
        LOG_ERROR(callbackData->pMessage);
    }
    else if (messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
    {
        //LOG_WARNING(callbackData->pMessage);
    }
    else if (messageSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT)
    {
        LOG_INFO(callbackData->pMessage);
    }
    else
    {
        //LOG_TRACE(callbackData->pMessage);
    }

    return VK_FALSE;
}