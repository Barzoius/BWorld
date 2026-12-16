#include "IDynamicRHIModule.hpp"
#include "VulkanRHI.hpp"


class VulkanRHIModule : public IDynamicRHIModule
{
public:
    bool is_supported() override;

    std::unique_ptr<DynamicRHI> create_RHI(const RHIInitInfo&) override;
};