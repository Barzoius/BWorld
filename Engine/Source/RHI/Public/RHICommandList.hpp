#pragma once

#include "RHIDefinitions.hpp"

#include <cstdint>
#include <vector>


class RHICommandList
{
public:
    virtual ~RHICommandList() = default;

    virtual void begin()                           = 0;
    virtual void end()                             = 0;
    virtual void begin_rendering(const RHIRenderingInfo&) = 0;
    virtual void end_rendering()                   = 0;
    virtual void bind_pipeline()                   = 0;
    virtual void bind_vertex_buffer()              = 0;
    virtual void draw()                            = 0;
    virtual void draw_indexed()                    = 0;

    virtual void set_states()                      = 0;
};