#include "VulkanRHIModule.hpp"


std::unique_ptr<DynamicRHI> VulkanRHIModule::create_RHI(const RHIInitInfo&  info) 
{
    const auto& vulkanInfo =
        static_cast<const VulkanRHIInitInfo&>(info);

    return std::make_unique<VulkanRHI>(vulkanInfo);
}


bool VulkanRHIModule::is_supported()
{
    return true;
}