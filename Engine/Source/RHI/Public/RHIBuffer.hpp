#pragma once 

#include "RHIRescource.hpp"


class RHIBuffer : public RHIResource
{
public:
    RHIBuffer(BufferDesc desc) : RHIResource("[---]"), m_desc(desc){}
    virtual ~RHIBuffer() = default;

    virtual void map(void **data) = 0;
	virtual void unmap() = 0;

    const BufferDesc  get_desc()  const { return m_desc; }

    uint64_t    get_size()  const { return m_desc.size; }
    uint32_t    get_strid() const { return m_desc.stride; }
    BufferUsage get_usage() const { return m_desc.usage; }

    virtual uint64_t get_device_address() const = 0;

private:
    BufferDesc m_desc;
};