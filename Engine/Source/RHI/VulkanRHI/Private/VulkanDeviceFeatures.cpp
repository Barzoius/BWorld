#include "VulkanDeviceFeatures.hpp"
#include "VulkanChecks.hpp"

#include <algorithm>
#include <cstring>

bool VulkanDeviceFeatures::has_extension(
    const std::vector<VkExtensionProperties>& extensions,
    const char* extensionName
) const
{
    return std::ranges::any_of(
        extensions,
        [&](const VkExtensionProperties& extension)
        {
            return std::strcmp(
                extension.extensionName,
                extensionName
            ) == 0;
        }
    );
}


bool VulkanDeviceFeatures::query(
    VkPhysicalDevice device,
    uint32_t apiVersion,
    const std::vector<VkExtensionProperties>& availableExtensions
)
{
    m_apiVersion = apiVersion;

    m_hasShaderObject = has_extension(
        availableExtensions,
        VK_EXT_SHADER_OBJECT_EXTENSION_NAME
    );

    m_hasMeshShader = has_extension(
        availableExtensions,
        VK_EXT_MESH_SHADER_EXTENSION_NAME
    );

    m_hasDescriptorHeap = has_extension(
        availableExtensions,
        VK_EXT_DESCRIPTOR_HEAP_EXTENSION_NAME
    );

    m_hasMaintenance1 = has_extension(
        availableExtensions,
        VK_KHR_SWAPCHAIN_MAINTENANCE_1_EXTENSION_NAME
    );

    build_supported_chain(
        apiVersion,
        m_hasShaderObject,
        m_hasDescriptorHeap,
        m_hasMaintenance1,
        m_hasMeshShader
    );

    vkGetPhysicalDeviceFeatures2(
        device,
        &m_core.supported
    );

    return true;

}



void VulkanDeviceFeatures::build_supported_chain(
    uint32_t apiVersion,
    bool shaderObject,
    bool descriptorHeap,
    bool maintenance1,
    bool meshShader
)
{
    void* chain = nullptr;

    // Extensions

    if (descriptorHeap)
    {
        auto& feature = m_extensions.descriptorHeap.supported;

        feature = {};
        feature.sType =
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_FEATURES_EXT;

        feature.pNext = chain;
        chain = &feature;
    }

    if (shaderObject)
    {
        auto& feature = m_extensions.shaderObject.supported;

        feature = {};
        feature.sType =
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OBJECT_FEATURES_EXT;

        feature.pNext = chain;
        chain = &feature;
    }

    if (meshShader)
    {
        auto& feature = m_extensions.meshShader.supported;

        feature = {};
        feature.sType =
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_FEATURES_EXT;

        feature.pNext = chain;
        chain = &feature;
    }

    if (maintenance1)
    {
        auto& feature = m_extensions.swapchainMaintenance1.supported;

        feature = {};
        feature.sType =
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SWAPCHAIN_MAINTENANCE_1_FEATURES_KHR;

        feature.pNext = chain;
        chain = &feature;
    }

    // Vulkan versions

    if (apiVersion >= VK_API_VERSION_1_4)
    {
        auto& feature = m_version.v14.supported;

        feature = {};
        feature.sType =
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES;

        feature.pNext = chain;
        chain = &feature;
    }

    if (apiVersion >= VK_API_VERSION_1_3)
    {
        auto& feature = m_version.v13.supported;

        feature = {};
        feature.sType =
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;

        feature.pNext = chain;
        chain = &feature;
    }

    if (apiVersion >= VK_API_VERSION_1_2)
    {
        auto& feature = m_version.v12.supported;

        feature = {};
        feature.sType =
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;

        feature.pNext = chain;
        chain = &feature;
    }

    // Core

    m_core.supported = {};
    m_core.supported.sType =
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;

    m_core.supported.pNext = chain;
}


bool VulkanDeviceFeatures::validate() const
{
    bool valid = true;

    auto require = [&](VkBool32 supported, std::string_view name)
    {
        if (supported != VK_TRUE)
        {
            LOG_CRITICAL("Required feature not supported: {}", name);
            valid = false;
        }
    };

    require(m_version.v12.supported.timelineSemaphore,
            "timelineSemaphore");

    require(m_version.v13.supported.dynamicRendering,
            "dynamicRendering");

    require(m_version.v13.supported.synchronization2,
            "synchronization2");

    require(m_core.supported.features.geometryShader,
            "geometryShader");

    require(m_core.supported.features.tessellationShader,
            "tessellationShader");

    require(m_version.v12.supported.bufferDeviceAddress,
            "bufferDeviceAddress");

    return valid;
}

void VulkanDeviceFeatures::configure()
{        
    if(!validate())
        VK_NO_RESULT_MSG("Physical device does not meet feature requirements!");
    // Core

    m_core.enabled = {};
    m_core.enabled.sType =
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;

    m_core.enabled.features.geometryShader =
        m_core.supported.features.geometryShader;

    m_core.enabled.features.tessellationShader =
        m_core.supported.features.tessellationShader;

    // Vulkan 1.2

    m_version.v12.enabled = {};
    m_version.v12.enabled.sType =
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;

    m_version.v12.enabled.timelineSemaphore = VK_TRUE;
    m_version.v12.enabled.bufferDeviceAddress = VK_TRUE;

    // Vulkan 1.3

    m_version.v13.enabled = {};
    m_version.v13.enabled.sType =
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;

    m_version.v13.enabled.dynamicRendering = VK_TRUE;
    m_version.v13.enabled.synchronization2 = VK_TRUE;

    // Vulkan 1.4

    m_version.v14.enabled = {};
    m_version.v14.enabled.sType =
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES;

    if (m_apiVersion >= VK_API_VERSION_1_4)
    {
        m_version.v14.enabled.maintenance5 =
            m_version.v14.supported.maintenance5;
    }

    // Shader Object

    m_extensions.shaderObject.enabled = {};
    m_extensions.shaderObject.enabled.sType =
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OBJECT_FEATURES_EXT;

    if (m_hasShaderObject)
    {
        m_extensions.shaderObject.enabled.shaderObject =
            m_extensions.shaderObject.supported.shaderObject;
    }

    // Descriptor Heap

    m_extensions.descriptorHeap.enabled = {};
    m_extensions.descriptorHeap.enabled.sType =
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_FEATURES_EXT;

    if (m_hasDescriptorHeap)
    {
        m_extensions.descriptorHeap.enabled.descriptorHeap =
            m_extensions.descriptorHeap.supported.descriptorHeap;
    }

    // Swapchain Maintenance 1

    m_extensions.swapchainMaintenance1.enabled = {};
    m_extensions.swapchainMaintenance1.enabled.sType =
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SWAPCHAIN_MAINTENANCE_1_FEATURES_KHR;

    if (m_hasMaintenance1)
    {
        m_extensions.swapchainMaintenance1.enabled.swapchainMaintenance1 =
            m_extensions.swapchainMaintenance1.supported.swapchainMaintenance1;
    }


    build_enabled_chain();


}


void VulkanDeviceFeatures::build_enabled_chain()
{
    void* chain = nullptr;

    if (m_hasDescriptorHeap)
    {
        auto& feature = m_extensions.descriptorHeap.enabled;
        feature.pNext = chain;
        chain = &feature;
    }

    if (m_hasShaderObject)
    {
        auto& feature = m_extensions.shaderObject.enabled;
        feature.pNext = chain;
        chain = &feature;
    }

    if (m_hasMaintenance1)
    {
        auto& feature = m_extensions.swapchainMaintenance1.enabled;
        feature.pNext = chain;
        chain = &feature;
    }

    if (m_apiVersion >= VK_API_VERSION_1_4)
    {
        auto& feature = m_version.v14.enabled;
        feature.pNext = chain;
        chain = &feature;
    }

    if (m_apiVersion >= VK_API_VERSION_1_3)
    {
        auto& feature = m_version.v13.enabled;
        feature.pNext = chain;
        chain = &feature;
    }

    if (m_apiVersion >= VK_API_VERSION_1_2)
    {
        auto& feature = m_version.v12.enabled;
        feature.pNext = chain;
        chain = &feature;
    }

    m_core.enabled.pNext = chain;
}


const VkPhysicalDeviceFeatures2& VulkanDeviceFeatures::get_enabled() const
{
    return m_core.enabled;
}


