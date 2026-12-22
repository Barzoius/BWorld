#pragma  once

#include <vulkan/vulkan.h>

class VulkanDevice;

class Sampler 
{
public:
    Sampler(VulkanDevice&, const VkSamplerCreateInfo &);
    Sampler(const Sampler &) = delete;
    Sampler(Sampler &&);

    ~Sampler();

    Sampler & operator = (const Sampler &) = delete;
    Sampler & operator = (Sampler &&)      = delete;
private:
    VkSampler m_handle;
};