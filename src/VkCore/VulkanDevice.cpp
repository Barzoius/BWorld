#include "VulkanDevice.hpp"
#include "VkUtils.hpp"
#include <set>

#include "VkLog.hpp"

VulkanDevice::VulkanDevice(const Instance& i) : instance(i) {}

VulkanDevice::~VulkanDevice() = default;

void VulkanDevice::Destroy()
{
    vkDestroyCommandPool(handle, m_transferCommandPool, nullptr); 
    vkDestroyCommandPool(handle, m_graphicsCommandPool, nullptr); 

    if(handle != VK_NULL_HANDLE) 
    {
        vkDeviceWaitIdle(handle);
        vkDestroyDevice(handle, nullptr);
    }
}
void VulkanDevice::destroy_cmd_pool(VkCommandPool pool)
{
    vkDestroyCommandPool(handle, pool, nullptr); 
}

void VulkanDevice::Initialize()
{

    pick_device();
    retrive_device_info();
    log_device_info();
    create_logical_device();

    init_tranfer_command_pool();
    init_graphics_command_pool();

}


void VulkanDevice::pick_device()
{
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance.handle, &deviceCount, nullptr);

    if (deviceCount == 0) LLOGE("Failed to find a device with Vulkan support!");
    
    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(instance.handle, &deviceCount, devices.data());

    for (const auto& device : devices)
    {
        if (is_device_suitable(device)) 
        {
            phyD = device;
            break;
        }
    }

    if (phyD == VK_NULL_HANDLE) LLOGE("Failed to find a suitable device!");
}

bool VulkanDevice::is_device_suitable(VkPhysicalDevice device)
{
    find_queue_families(device);

    bool swapChainAdequate = false;
    bool extensionsSupported = check_device_extension_support(device);


    if(extensionsSupported)
    {
        swapChainAdequate = !vkutil::QuerySwapChainSupport(device, instance.get_surface_handle()).formats.empty() &&
                            !vkutil::QuerySwapChainSupport(device, instance.get_surface_handle()).presentModes.empty();


    }


    return indices.is_complete() && extensionsSupported && swapChainAdequate;


}

void VulkanDevice::find_queue_families(VkPhysicalDevice device)
{
    indices = {};

    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties2(device, &queueFamilyCount, nullptr);
     m_queueFamilies.resize(queueFamilyCount);

    for (auto& q : m_queueFamilies)
        q.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2;
    vkGetPhysicalDeviceQueueFamilyProperties2(device, &queueFamilyCount, m_queueFamilies.data());

    //--------------------------------------[TRANSFER DEDICATED]-----------------------------------//
    for(int i = 0; i < m_queueFamilies.size(); i++)
    {
        const auto& queueFamily = m_queueFamilies[i];

        bool compute  = queueFamily.queueFamilyProperties.queueFlags & VK_QUEUE_COMPUTE_BIT;
        if(!compute) continue;

        bool graphics = queueFamily.queueFamilyProperties.queueFlags & VK_QUEUE_GRAPHICS_BIT;
        
        if(!graphics)
        {
            indices.s_compute = (uint32_t)i;
            break;
        }

        if (!indices.s_compute.has_value())
            indices.s_compute = i; // best available and most probable
    }
    //---------------------------------------------------------------------------------------------//
    //--------------------------------------[COMPUTE DEDICATED]------------------------------------//
    for (int i = 0; i < m_queueFamilies.size(); i++)
    {
        const auto& queueFamily = m_queueFamilies[i];

        bool transfer = queueFamily.queueFamilyProperties.queueFlags & VK_QUEUE_TRANSFER_BIT;
        if (!transfer) continue;

        bool graphics = queueFamily.queueFamilyProperties.queueFlags & VK_QUEUE_GRAPHICS_BIT;
        bool compute  = queueFamily.queueFamilyProperties.queueFlags & VK_QUEUE_COMPUTE_BIT;

        
        if (!graphics && !compute)
        {
            indices.s_transfer = (uint32_t)i;
            break;
        }

        if (!indices.s_transfer.has_value())
            indices.s_transfer = i; // best available and most probable

    }
    //---------------------------------------------------------------------------------------------//
    //--------------------------------------[GRAPHICS DEDICATED]-----------------------------------//
    for (int i = 0; i < m_queueFamilies.size(); i++)
    {
        const auto& queueFamily = m_queueFamilies[i];

        bool graphics = queueFamily.queueFamilyProperties.queueFlags & VK_QUEUE_GRAPHICS_BIT;

        VkBool32 presentSupport = VK_FALSE;
        vkGetPhysicalDeviceSurfaceSupportKHR(device, i, instance.get_surface_handle(), &presentSupport);

        if(graphics && presentSupport)
        {
            indices.s_graphics = (uint32_t)i;
            break;
        }

    }
    //---------------------------------------------------------------------------------------------//
    //------------------------------------------[FALLBACK-----------------------------------------//
    if (indices.s_graphics.has_value())
    {
        uint32_t g = indices.s_graphics.value();

        const auto& q = m_queueFamilies[g].queueFamilyProperties.queueFlags;

        if (!indices.s_compute.has_value())
            if(q & VK_QUEUE_COMPUTE_BIT)
                indices.s_compute = g;
        if (!indices.s_transfer.has_value())
            if (q & VK_QUEUE_TRANSFER_BIT)
                indices.s_transfer = g;
    }
    //---------------------------------------------------------------------------------------------//
    
}

bool VulkanDevice::check_device_extension_support(VkPhysicalDevice device)
{
    uint32_t extensionCount;
    vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);

    std::vector<VkExtensionProperties> availableExtensions(extensionCount);
    vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, availableExtensions.data());

    std::set<std::string> requiredExtensions(deviceExtensions.begin(), deviceExtensions.end());

    

    for (const auto& extension : availableExtensions) {
        // std::cout << extension.extensionName << '\n';
        requiredExtensions.erase(extension.extensionName);
    }

    return requiredExtensions.empty();
}


void VulkanDevice::init_queues()
{
    m_queues.clear();

    auto create_queue = [&](uint32_t familyIndex)
    {
        uint32_t queueIndex = m_familyQueueCount[familyIndex]++;

        queue_data queue{};
        queue.s_Familyindex = familyIndex;
        queue.s_flags = m_queueFamilies[familyIndex].queueFamilyProperties.queueFlags;

        vkGetDeviceQueue(handle, familyIndex, /*queueIndex*/0, &queue.s_handle);

        m_queues.push_back(queue);
    };

    if (indices.s_graphics) create_queue(*indices.s_graphics);
    if (indices.s_compute)  create_queue(*indices.s_compute);
    if (indices.s_transfer) create_queue(*indices.s_transfer);
}


void VulkanDevice::query_features() 
{

    m_features.supporteDescriptorHeap = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_FEATURES_EXT
    };

    m_features.supportedShaderObject = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OBJECT_FEATURES_EXT,
        .pNext = &m_features.supporteDescriptorHeap
    };

    m_features.supportedMaintenance1 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SWAPCHAIN_MAINTENANCE_1_FEATURES_KHR,
        .pNext = &m_features.supportedShaderObject
    };

    m_features.supported14 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES,
        .pNext = &m_features.supportedMaintenance1
    };

    m_features.supported13 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
        .pNext = &m_features.supported14
    };

    m_features.supported12 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
        .pNext = &m_features.supported13
    };

    m_features.supported = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &m_features.supported12
    };

    vkGetPhysicalDeviceFeatures2(phyD, &m_features.supported);
}


void VulkanDevice::enable_features()
{
    m_features.enabledDescriptorHeap = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_FEATURES_EXT,
        .pNext = nullptr,
        .descriptorHeap = VK_TRUE
    };

    m_features.enabledShaderObject = {
        .sType        = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OBJECT_FEATURES_EXT,
        .pNext        = &m_features.enabledDescriptorHeap,
        .shaderObject = VK_TRUE
    };

    m_features.enableMaintenance1 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SWAPCHAIN_MAINTENANCE_1_FEATURES_KHR,
        .pNext = &m_features.supportedShaderObject,
        .swapchainMaintenance1 = VK_TRUE
    };

    m_features.enabled14 = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES,
        .pNext = &m_features.enableMaintenance1,
        .maintenance5 = VK_TRUE
    };

    m_features.enabled13 = {
        .sType            = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
        .pNext            = &m_features.enabled14,
        .synchronization2 = VK_TRUE,
        .dynamicRendering = VK_TRUE
    };

    m_features.enabled12 = {
        .sType               = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
        .pNext               = &m_features.enabled13,
        .descriptorIndexing  = VK_TRUE,
        .timelineSemaphore   = VK_TRUE,
        .bufferDeviceAddress = VK_TRUE
    };

    m_features.enabled = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &m_features.enabled12,
        
    };
}

bool VulkanDevice::supports_required_features() const
{
    bool valid = true;

    if (!m_features.supported12.timelineSemaphore)
    {
        LLOGE("Required feature not supported: timelineSemaphore");
        valid = false;
    }

    if (!m_features.supported13.dynamicRendering)
    {
        LLOGE("Required feature not supported: dynamicRendering");
        valid = false;
    }

    if (!m_features.supported13.synchronization2)
    {
        LLOGE("Required feature not supported: synchronization2");
        valid = false;
    }

    if (!m_features.supportedShaderObject.shaderObject)
    {
        LLOGE("Required feature not supported: shaderObject");
        valid = false;
    }

    if (!m_features.supported.features.geometryShader)
    {
        LLOGE("Required feature not supported: geometryShader");
        valid = false;
    }

    if (!m_features.supported.features.tessellationShader)
    {
        LLOGE("Required feature not supported: tessellationShader");
        valid = false;
    }

    return valid;
}

void VulkanDevice::create_logical_device()
{
    //------------------------------------[QUEUE_CREATE_INFO]------------------------------------//
    std::set<uint32_t> uniqueFamilies;

    if (indices.s_graphics) uniqueFamilies.insert(*indices.s_graphics);
    if (indices.s_transfer) uniqueFamilies.insert(*indices.s_transfer);
    if (indices.s_compute)  uniqueFamilies.insert(*indices.s_compute);

    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
    queueCreateInfos.reserve(uniqueFamilies.size());

    for (uint32_t familyIndex : uniqueFamilies)
    {
        VkDeviceQueueCreateInfo info{};
        info.sType            = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        info.queueFamilyIndex = familyIndex;
        info.queueCount       = 1;
        info.pQueuePriorities = &m_queuePriority;

        queueCreateInfos.push_back(info);
    }


    query_features();
    bool a = supports_required_features();
    enable_features();


    VkDeviceCreateInfo createInfo{};
    createInfo.sType                   = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    createInfo.pNext                   = &m_features.enabled;
    createInfo.pQueueCreateInfos       = queueCreateInfos.data();
    createInfo.queueCreateInfoCount    = (uint32_t)queueCreateInfos.size(); 
    createInfo.enabledLayerCount       = 0; // this is depricated and enabledLayerCount must be 0
    createInfo.ppEnabledLayerNames     = NULL;
    createInfo.enabledExtensionCount   = static_cast<uint32_t>(deviceExtensions.size());
    createInfo.ppEnabledExtensionNames = deviceExtensions.data();
    
    VK_ASSERT(vkCreateDevice(phyD, &createInfo, nullptr, &handle));

    if(load_vk_ext_fns() == false) LLOGE("Unable to load all fucntions!");

    

    init_queues();

}
void VulkanDevice::init_tranfer_command_pool()
{
    //i think is a problem here 
    vkutil::QueueFamilyIndices queueFamilyIndices = indices;
    VkCommandPoolCreateInfo poolInfo
    {
        .sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .queueFamilyIndex = queueFamilyIndices.s_transfer.value()
    };

    VK_ASSERT_MSG(vkCreateCommandPool(handle, &poolInfo, nullptr, &m_transferCommandPool),
    "failed to create command pool for transfer operations!");
}

void VulkanDevice::init_graphics_command_pool()
{
    vkutil::QueueFamilyIndices queueFamilyIndices = indices;
    VkCommandPoolCreateInfo poolInfo
    {
        .sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .queueFamilyIndex = queueFamilyIndices.s_graphics.value()
    };

    VK_ASSERT_MSG(vkCreateCommandPool(handle, &poolInfo, nullptr, &m_graphicsCommandPool),
    "failed to create command pool for transfer operations!");
}

VkCommandPool VulkanDevice::create_cmd_pool(VkCommandPoolCreateInfo info)
{
    VkCommandPool pool;
    VK_ASSERT_MSG(vkCreateCommandPool(handle, &info, nullptr, &pool),
    "failed to create command pool for transfer operations!");

    return pool;
}



vkutil::QueueFamilyIndices VulkanDevice::get_device_indices() const { return indices; }

VkPhysicalDevice VulkanDevice::getPhyD() const { return phyD; }

VkDevice VulkanDevice::get() const { return handle; }


const queue_data* VulkanDevice::get_graphics_queue() const
{
    for (auto& q : m_queues)
    {
        if (q.s_flags & VK_QUEUE_GRAPHICS_BIT)
            return &q;
    }
    return nullptr;
}

//here was a bug we selected teh first queue that had transfer 
const queue_data* VulkanDevice::get_transfer_queue() const
{
    for (const auto& q : m_queues)
    {
        const auto flags = q.s_flags;

        const bool transfer = flags & VK_QUEUE_TRANSFER_BIT;
        const bool graphics = flags & VK_QUEUE_GRAPHICS_BIT;
        const bool compute  = flags & VK_QUEUE_COMPUTE_BIT;

        if (transfer && !graphics && !compute)
            return &q;
    }

    // Fallback: any transfer-capable queue
    for (const auto& q : m_queues)
    {
        if (q.s_flags & VK_QUEUE_TRANSFER_BIT)
            return &q;
    }

    return nullptr;
}
const queue_data* VulkanDevice::get_compute_queue() const
{
    for (auto& q : m_queues)
    {
        if (q.s_flags & VK_QUEUE_COMPUTE_BIT)
            return &q;
    }
    return nullptr;
}


void VulkanDevice::retrive_device_info()
{

    vkGetPhysicalDeviceProperties(
        phyD,
        &m_properties
    );
}



VkPhysicalDeviceProperties VulkanDevice::get_device_info() const
{
    return m_properties;
}

void VulkanDevice::log_device_info() const
{
     const char* deviceType = "Unknown";

    switch (m_properties.deviceType)
    {
        case VK_PHYSICAL_DEVICE_TYPE_OTHER:
            deviceType = "Other";
            break;

        case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
            deviceType = "Integrated GPU";
            break;

        case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
            deviceType = "Discrete GPU";
            break;

        case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
            deviceType = "Virtual GPU";
            break;

        case VK_PHYSICAL_DEVICE_TYPE_CPU:
            deviceType = "CPU";
            break;

        default:
            break;
    }

    LLOGI("========== Vulkan Device ==========");
    LLOGI("GPU: %s", m_properties.deviceName);
    LLOGI("Device Type: %s", deviceType);
    LLOGI("Vendor ID: 0x%X", m_properties.vendorID);
    LLOGI("Device ID: 0x%X", m_properties.deviceID);

    LLOGI(
        "Vulkan API: %u.%u.%u",
        VK_VERSION_MAJOR(m_properties.apiVersion),
        VK_VERSION_MINOR(m_properties.apiVersion),
        VK_VERSION_PATCH(m_properties.apiVersion)
    );

    LLOGI("Driver version: %u", m_properties.driverVersion);

    // {
    // LLOGI("---------- Limits ----------");

    // LLOGI(
    //     "Max 2D Image Dimension: %u",
    //     m_properties.limits.maxImageDimension2D
    // );

    // LLOGI(
    //     "Max Uniform Buffer Range: %u bytes",
    //     m_properties.limits.maxUniformBufferRange
    // );

    // LLOGI(
    //     "Max Storage Buffer Range: %u bytes",
    //     m_properties.limits.maxStorageBufferRange
    // );

    // LLOGI(
    //     "Max Push Constants Size: %u bytes",
    //     m_properties.limits.maxPushConstantsSize
    // );

    // LLOGI(
    //     "Max Bound Descriptor Sets: %u",
    //     m_properties.limits.maxBoundDescriptorSets
    // );

    // LLOGI(
    //     "Max Vertex Input Attributes: %u",
    //     m_properties.limits.maxVertexInputAttributes
    // );

    // LLOGI(
    //     "Max Vertex Input Bindings: %u",
    //     m_properties.limits.maxVertexInputBindings
    // );

    // LLOGI(
    //     "Max Viewports: %u",
    //     m_properties.limits.maxViewports
    // );

    // LLOGI(
    //     "Max Color Attachments: %u",
    //     m_properties.limits.maxColorAttachments
    // );

    // LLOGI(
    //     "Max Compute Work Group Count: [%u, %u, %u]",
    //     m_properties.limits.maxComputeWorkGroupCount[0],
    //     m_properties.limits.maxComputeWorkGroupCount[1],
    //     m_properties.limits.maxComputeWorkGroupCount[2]
    // );

    // LLOGI(
    //     "Max Compute Work Group Size: [%u, %u, %u]",
    //     m_properties.limits.maxComputeWorkGroupSize[0],
    //     m_properties.limits.maxComputeWorkGroupSize[1],
    //     m_properties.limits.maxComputeWorkGroupSize[2]
    // );
    // }

    LLOGI("===================================");

}



bool VulkanDevice::load_vk_ext_fns()
{
    bool success = true;

    auto load = [&](auto& fn, const char* name, bool req)
    {
        fn = reinterpret_cast<std::decay_t<decltype(fn)>>(vkGetDeviceProcAddr(handle, name));

        if(!fn)
        {
            if(req)
            {
                LLOGE("Failed to load %s", name);
                success = false;
            }
            else
                LLOGW("Failed to load %s", name);
        }
    };

    // Required
    load(vkCreateShadersEXT,                 "vkCreateShadersEXT",                 true);
    load(vkCmdBindShadersEXT,                "vkCmdBindShadersEXT",                true);
    load(vkDestroyShaderEXT,                 "vkDestroyShaderEXT",                 true);
    load(vkGetShaderBinaryDataEXT,           "vkGetShaderBinaryDataEXT",           true);

    // Optional
    load(vkCmdSetAlphaToCoverageEnableEXT,   "vkCmdSetAlphaToCoverageEnableEXT",   false);
    load(vkCmdSetColorBlendEnableEXT,        "vkCmdSetColorBlendEnableEXT",        false);
    load(vkCmdSetColorWriteMaskEXT,          "vkCmdSetColorWriteMaskEXT",          false);
    load(vkCmdSetCullModeEXT,                "vkCmdSetCullModeEXT",                false);
    load(vkCmdSetDepthBiasEnableEXT,         "vkCmdSetDepthBiasEnableEXT",         false);
    load(vkCmdSetDepthCompareOpEXT,          "vkCmdSetDepthCompareOpEXT",          false);
    load(vkCmdSetDepthTestEnableEXT,         "vkCmdSetDepthTestEnableEXT",         false);
    load(vkCmdSetDepthWriteEnableEXT,        "vkCmdSetDepthWriteEnableEXT",        false);
    load(vkCmdSetFrontFaceEXT,               "vkCmdSetFrontFaceEXT",               false);
    load(vkCmdSetPolygonModeEXT,             "vkCmdSetPolygonModeEXT",             false);
    load(vkCmdSetPrimitiveRestartEnableEXT,  "vkCmdSetPrimitiveRestartEnableEXT",  false);
    load(vkCmdSetPrimitiveTopologyEXT,       "vkCmdSetPrimitiveTopologyEXT",       false);
    load(vkCmdSetRasterizationSamplesEXT,    "vkCmdSetRasterizationSamplesEXT",    false);
    load(vkCmdSetRasterizerDiscardEnableEXT, "vkCmdSetRasterizerDiscardEnableEXT", false);
    load(vkCmdSetSampleMaskEXT,              "vkCmdSetSampleMaskEXT",              false);
    load(vkCmdSetScissorWithCountEXT,        "vkCmdSetScissorWithCountEXT",        false);
    load(vkCmdSetStencilTestEnableEXT,       "vkCmdSetStencilTestEnableEXT",       false);
    load(vkCmdSetViewportWithCountEXT,       "vkCmdSetViewportWithCountEXT",       false);

    load(vkCmdSetVertexInputEXT,             "vkCmdSetVertexInputEXT",             true);


    // desc heap
    load(vkWriteResourceDescriptorsEXT,      "vkWriteResourceDescriptorsEXT",      true);
    load(vkWriteSamplerDescriptorsEXT,       "vkWriteSamplerDescriptorsEXT",       true);
    load(vkCmdBindResourceHeapEXT,           "vkCmdBindResourceHeapEXT",           true);
    load(vkCmdPushDataEXT,                   "vkCmdPushDataEXT",true);                    

    return success;

}