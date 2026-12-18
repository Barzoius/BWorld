#pragma once

#include "Core/RefCount.hpp"
#include "RHIDefinitions.hpp"
#include <span>
#include <string>


class RHIResource : public RefCount
{
public:
    RHIResource(const RHIResource&)            = delete; 
    RHIResource& operator=(const RHIResource&) = delete;

    std::string_view debug_name() const noexcept { return m_name; }
    virtual void     set_debug_name(std::string_view) = 0;
protected:
    explicit RHIResource(std::string_view name) : m_name(name) {};
    virtual ~RHIResource() noexcept = default;
protected:
    std::string                m_name;
    // std::span<const std::byte> m_data{};
};