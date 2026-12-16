#include "IDynamicRHIModule.hpp"
#include "OpenglRHI.hpp"

#include "RHIInitInfo.hpp"


class OpenglRHIModule : public IDynamicRHIModule
{
public:
    bool is_supported() override;

    std::unique_ptr<DynamicRHI> create_RHI(const RHIInitInfo&) override;
};