#include "RHIDefinitions.hpp"
#include <cstdint>

class RHITextureView;

class RHISwapchain 
{
public:
    virtual void acquire()                               = 0;
    virtual void present()                               = 0;
    virtual void resize(uint32_t width, uint32_t height) = 0;


    uint32_t get_current_index() const { return m_current_index; }
    Format   get_format()        const { return m_description.format; }

protected:
    RHISwapchain(const SwapchainDescriptor &d): m_description(d) {}

    SwapchainDescriptor m_description;
    uint32_t            m_current_index = 0;
};