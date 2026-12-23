#include "RHIRescource.hpp"

class RHITexture;

class RHITextureView : public RHIResource
{
public:
    RHITexture&            get_texture() const { return *m_texture; }
    const TextureViewDesc& get_desc()    const { return m_desc; }

protected:
    RHITextureView(RHITexture& texture, const TextureViewDesc& desc)
        : RHIResource("TextureView"), m_texture(&texture), m_desc(desc) {}  

    RHITexture*     m_texture;  
    TextureViewDesc m_desc;
};