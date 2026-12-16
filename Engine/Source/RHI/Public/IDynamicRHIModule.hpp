#pragma once 

#include <memory>

#include "DynamicRHI.hpp"

#include "RHIInitInfo.hpp"

#include <vector>



class IDynamicRHIModule
{
public:
    virtual ~IDynamicRHIModule() = default;

    virtual bool is_supported() = 0;

    virtual std::unique_ptr<DynamicRHI> create_RHI(const RHIInitInfo&) = 0;
};