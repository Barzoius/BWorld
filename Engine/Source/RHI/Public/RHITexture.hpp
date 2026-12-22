#pragma once 

#include "RHIRescource.hpp"

class RHITexture : public RHIResource
{
public:
    RHITexture(TextureDesc desc) : RHIResource("[---]"), m_desc(desc){}
    virtual ~RHITexture() = default;

    static void load(const char *path, Format format = Format::UNDEFINED);

    const TextureDesc  get_desc()    const { return m_desc; }
    TextureUsage       get_usage()   const { return m_desc.usage; }
    uint32_t           get_height()  const { return m_desc.height; }
    uint32_t           get_width()   const { return m_desc.width; }
    uint32_t           get_depth()   const { return m_desc.depth; }
    uint16_t           get_mip_lvl() const { return m_desc.mip_levels; }
    Format             get_format()  const { return m_desc.format; }
protected:
    RHITexture() : RHIResource("[---]") {}
private:
    TextureDesc m_desc;
};