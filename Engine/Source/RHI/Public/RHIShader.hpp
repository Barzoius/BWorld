#pragma once

#include <span>

enum class ShaderType : uint8_t
{
    VERTEX,
    TCS,
    TES,
    GEOMETRY,
    TASK, 
    MESH,
    FRAGMENT,
    COMPUTE,

    COUNT,
};

struct ShaderStageDesc
{
    ShaderType                type;
    std::span<const uint32_t> code;
    const char*               entry_point = "main";
};


class RHIShader
{
public:
    virtual ~RHIShader() = default;

    RHIShader(const RHIShader&)            = delete;
    RHIShader& operator=(const RHIShader&) = delete;

    bool has_stage(ShaderType type) const 
    { 
        return m_stage_mask & (1u << static_cast<uint32_t>(type)); 
    }

protected:
    RHIShader() = default;
    uint32_t m_stage_mask = 0;
};