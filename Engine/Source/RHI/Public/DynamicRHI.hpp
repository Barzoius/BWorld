#pragma once

#include "RHIInit.hpp"

#include <cstdint>
#include <memory>

#include "RHIDefinitions.hpp"

// class DynamicRHI;
// extern DynamicRHI* pDynamicRHI;

class DynamicRHI
{
public:
    explicit DynamicRHI(Window& wnd) : m_window(wnd) {}

    virtual ~DynamicRHI() = default;

    virtual void initialize() = 0;
    virtual void shutdown() = 0;

    virtual void begin_frame() = 0;
    virtual void begin_rendering(RHIRenderingInfo) = 0;
    virtual void end_rendering()   = 0;
    virtual void end_frame() = 0;
    virtual void present() = 0;


    // virtual RHIBuffer* CreateBuffer(...) = 0;
    // virtual RHITexture* CreateTexture(...) = 0;


    // virtual void draw_indexed(uint32_t indexCount) = 0;
protected:
    Window& m_window;
};