#pragma once

#include <vulkan/vulkan.h>
#include <vector>
#include <string_view>

class VulkanDeviceFeatures
{
public:
    //======================================================//
    //===================[Core Features]====================//
    //======================================================//

    struct Core
    {
        VkPhysicalDeviceFeatures2 supported{};
        VkPhysicalDeviceFeatures2 enabled{};
    };

    //=======================================================//
    //=================[Vk Verison Features]=================//
    //=======================================================//

    struct Version
    {
        struct Vulkan12
        {
            VkPhysicalDeviceVulkan12Features supported{};
            VkPhysicalDeviceVulkan12Features enabled{};
        } v12;

        struct Vulkan13
        {
            VkPhysicalDeviceVulkan13Features supported{};
            VkPhysicalDeviceVulkan13Features enabled{};
        } v13;

        struct Vulkan14
        {
            VkPhysicalDeviceVulkan14Features supported{};
            VkPhysicalDeviceVulkan14Features enabled{};
        } v14;
    };

    //======================================================//
    //=================[Extension Features]=================//
    //======================================================//

    struct Extensions
    {
        struct ShaderObject
        {
            VkPhysicalDeviceShaderObjectFeaturesEXT supported{};
            VkPhysicalDeviceShaderObjectFeaturesEXT enabled{};
        } shaderObject;

        struct MeshShadde
        {
            VkPhysicalDeviceMeshShaderFeaturesEXT supported{};
            VkPhysicalDeviceMeshShaderFeaturesEXT enabled{};        
        } meshShader;

        struct DescriptorHeap
        {
            VkPhysicalDeviceDescriptorHeapFeaturesEXT supported{};
            VkPhysicalDeviceDescriptorHeapFeaturesEXT enabled{};
        } descriptorHeap;

        struct SwapchainMaintenance1
        {
            VkPhysicalDeviceSwapchainMaintenance1FeaturesKHR supported{};
            VkPhysicalDeviceSwapchainMaintenance1FeaturesKHR enabled{};
        } swapchainMaintenance1;
    };

public:

    bool query(
        VkPhysicalDevice device,
        uint32_t api_ver,
        const std::vector<VkExtensionProperties>& available_exts
    );

    bool validate() const;

    void configure();

    const VkPhysicalDeviceFeatures2& get_enabled() const;


    bool is_shader_object_enabled() const;
    bool is_mesh_shader_enabled() const;
    bool is_descriptor_heap_enabled() const;

private:

    bool has_extension(
        const std::vector<VkExtensionProperties>& extensions,
        const char* extension_name
    ) const;

    void build_supported_chain(
        uint32_t apiVersion,
        bool shaderObject,
        bool descriptorHeap,
        bool maintenance1,
        bool meshShader
    );

    void build_enabled_chain();

private:

    Core       m_core;
    Version    m_version;
    Extensions m_extensions;

    uint32_t m_apiVersion = VK_API_VERSION_1_0;

    bool m_hasShaderObject   = false;
    bool m_hasDescriptorHeap = false;
    bool m_hasMaintenance1   = false;
    bool m_hasMeshShader     = false;
};