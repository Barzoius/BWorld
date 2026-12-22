#pragma once

#include "VMA/vk_mem_alloc.hpp"

#include "VulkanChecks.hpp"

class VulkanDevice;


template<typename Handle>
struct VMAOps;

template<>
struct VMAOps<VkBuffer>
{
    using CreateInfo = VkBufferCreateInfo;

    static VkResult create
    (
        const VkBufferCreateInfo* create_info, 
        const VmaAllocationCreateInfo* alloc_create_info, 
        VkBuffer* buffer, 
        VmaAllocation* allocation, 
        VmaAllocationInfo* alloc_info
    )
    {
        // return vmaCreateBuffer(get_memory_allocator(), create_info, alloc_create_info, buffer, allocation, alloc_info);  

        return VK_SUCCESS;
    }

    static void destroy(VkBuffer buffer, VmaAllocation allocation) 
    {
        //vmaDestroyBuffer(get_memory_allocator(), buffer, allocation);
    };
};


template<>
struct VMAOps<VkImage>
{
    using CreateInfo = VkImageCreateInfo;

    static VkResult create
    (
        const VkImageCreateInfo* create_info, 
        const VmaAllocationCreateInfo* alloc_create_info, 
        VkImage* image, 
        VmaAllocation* allocation, 
        VmaAllocationInfo* alloc_info
    )
    { 
        // return vmaCreateImage(get_memory_allocator(), create_info, alloc_create_info, image, allocation, alloc_info);  
        return VK_SUCCESS;
    }

    static void destroy(VkImage image, VmaAllocation allocation) 
    {
        //vmaDestroyImage(get_memory_allocator(), image, allocation);
    };
};


template <typename Handle>
class Allocated
{
public:
    using AllocOps = VMAOps<Handle>;
private:
    static constexpr auto VK_MPHC_BIT = VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
public:
    explicit Allocated(Handle external) : m_handle(external) {}

    Allocated()                  = default;
    ~Allocated()             { destroy(); };
    Allocated(const Allocated &) = delete;

    Allocated(Allocated&& o) noexcept { swap(o); }

    Allocated &operator=(Allocated const &other) = delete;
    Allocated &operator=(Allocated&& o) noexcept 
    {
        Allocated tmp(std::move(o));
        swap(tmp);                   
        return *this;
    }

    VkResult create(const typename AllocOps::CreateInfo& info,
                    const VmaAllocationCreateInfo& alloc_info);
    VkResult create(const typename AllocOps::CreateInfo& create_info);
    void     destroy();
private:
    void swap(Allocated& o) noexcept  
    {
        std::swap(m_handle, o.m_handle);
        std::swap(m_alloc, o.m_alloc);
        std::swap(m_alloc_info, o.m_alloc_info);
        std::swap(m_mapped_data, o.m_mapped_data);
        std::swap(m_persistent, o.m_persistent);
    }

public:
    const Handle* get()           const;
    const uint8_t* get_data()     const;
    uint8_t *get_mapped_data()    const;
    VkDeviceMemory get_memory()   const;
    VkDeviceSize get_mem_offset() const;

    uint8_t* map();
    void     unmap();
    bool     mapped() const;
    void     flush(VkDeviceSize, VkDeviceSize);

    // this requiers VMA 3.1 or newer !!!!
    // size_t update(const void* data, size_t size, size_t offset = 0)
    // {
    //     // copies and flushes; leaves existing mappings alone
    //     VkResult result = vmaCopyMemoryToAllocation(get_memory_allocator(), data, m_alloc, offset, size);
    //     return result == VK_SUCCESS ? size : 0;
    // }

    //these need to change 
    size_t update(const uint8_t* data, size_t size, size_t offset = 0);
    size_t update(void const* data, size_t size, size_t offset = 0);
    size_t update(const char* data, size_t size, size_t offset = 0);


    template <class T>
	size_t update(const T &object, size_t offset = 0)
	{
        
		return update(reinterpret_cast<const uint8_t *>(&object), sizeof(T), offset);
	}

    template <typename T>
	size_t update(std::vector<T> const &data, size_t offset = 0)
	{
		return update(data.data(), data.size() * sizeof(T), offset);
	}

    VmaAllocation     get_allocation() const;
    VmaAllocationInfo get_alloc_info() const;
    void set_allocation(VmaAllocation alloc);
    void set_alloc_mem_props();
private:
    Handle                  m_handle;
    VmaAllocationCreateInfo m_alloc_create_info = {};
	VmaAllocation           m_alloc             = VK_NULL_HANDLE;
    VmaAllocationInfo       m_alloc_info        = {};

    // pointer to the memory
    // no nullptr only when persitent mapped
  
    uint8_t * m_mapped_data = nullptr; // pMappedData

    bool m_coherent   = false;
    bool m_persistent = false;
};




template <typename Handle>
VkResult Allocated<Handle>::create(const typename AllocOps::CreateInfo& info,
                const VmaAllocationCreateInfo& alloc_info)
{
    destroy();
    VkResult result = AllocOps::create(&info, &alloc_info, &m_handle, &m_alloc, &m_alloc_info);
    if (result == VK_SUCCESS)
    {
        m_mapped_data = static_cast<uint8_t*>(m_alloc_info.pMappedData);
        m_persistent  = m_mapped_data != nullptr;
    }
    return result;
}

template <typename Handle>
VkResult Allocated<Handle>::create(const typename AllocOps::CreateInfo& create_info)
{ 
    destroy();
    return AllocOps::create(&create_info, &m_alloc_create_info, 
    &m_handle, &m_alloc, &m_alloc_info); 

}

template <typename Handle>
void Allocated<Handle>::destroy() 
{ 
    // if(m_handle != nullptr)
    // {
    //     AllocOps::destroy(m_handle, m_alloc);
    //     m_handle = VK_NULL_HANDLE;
    //     m_alloc            = VK_NULL_HANDLE;
    // }

    if (m_alloc != VK_NULL_HANDLE)
    {
        unmap();
        AllocOps::destroy(m_handle, m_alloc);
    }
    m_handle      = VK_NULL_HANDLE;
    m_alloc       = VK_NULL_HANDLE;
    m_alloc_info  = {};
    m_mapped_data = nullptr;
    m_persistent  = false;
}

template <typename Handle>
inline const Handle* Allocated<Handle>::get() const
{
    return &m_handle;
}

template <typename Handle>
inline const uint8_t* Allocated<Handle>::get_data() const
{
    return m_mapped_data;
}

template <typename Handle>
inline uint8_t* Allocated<Handle>::get_mapped_data() const
{
    return m_mapped_data;
}

template <typename Handle>
inline VkDeviceMemory Allocated<Handle>::get_memory() const
{
    // use m_alloc_info
    VmaAllocationInfo alloc_info;
	vmaGetAllocationInfo(get_memory_allocator(), m_alloc, &alloc_info);
    return alloc_info.deviceMemory;
}

template <typename Handle>
inline VkDeviceSize Allocated<Handle>::get_mem_offset() const
{
    // use m_alloc_info
    VmaAllocationInfo alloc_info;
	vmaGetAllocationInfo(get_memory_allocator(), m_alloc, &alloc_info);
    return alloc_info.offset;
}

template <typename Handle>
inline uint8_t* Allocated<Handle>::map()
{
    if(!m_persistent && !mapped())
    {
        VK_ASSERT_MSG(vmaMapMemory(get_memory_allocator(), m_alloc, reinterpret_cast<void**>(&m_mapped_data)), "VMA::failed to map memeory!");
        assert(m_mapped_data);
    }
    return m_mapped_data;
}

template <typename Handle>
inline void Allocated<Handle>::unmap() 
{ 
    if(!m_persistent && mapped())
    {
        //vmaUnmapMemory(get_memory_allocator(), m_alloc);
        m_mapped_data = nullptr;
    }
}

template <typename Handle>
inline bool Allocated<Handle>::mapped() const { return m_mapped_data != nullptr; }

template <typename Handle>

inline void Allocated<Handle>::flush(VkDeviceSize offset, VkDeviceSize size)
{
    if(m_coherent)
        vmaFlushAllocation(get_memory_allocator(), m_alloc, offset, size);
}

template <typename Handle>
inline VmaAllocation Allocated<Handle>::get_allocation() const { return m_alloc; }

template <typename Handle>
inline VmaAllocationInfo Allocated<Handle>::get_alloc_info() const
{
    if(m_alloc != VK_NULL_HANDLE)
        return m_alloc_info;
    // else something :))
    return m_alloc_info;
}
   
template <typename Handle>
inline void Allocated<Handle>::set_allocation(VmaAllocation alloc) { m_alloc = alloc; }

template <typename Handle>
inline void Allocated<Handle>::set_alloc_mem_props()
{
    VkMemoryPropertyFlags mem_props;
    vmaGetAllocationMemoryProperties(get_memory_allocator(), m_alloc, &mem_props);
    m_coherent = (mem_props & VK_MPHC_BIT) == VK_MPHC_BIT;
    m_mapped_data = static_cast<uint8_t *>(m_alloc_info.pMappedData);
    m_persistent = mapped();
}


template <typename Handle>
inline size_t Allocated<Handle>::update(const uint8_t *data, size_t size, size_t offset)
{
    
    if(m_persistent)
    {
        std::copy(data, data + size, m_mapped_data + offset);
        flush(offset, size);
    }
    else
    {
        map();
        std::copy(data, data + size, m_mapped_data + offset);
        flush(offset, size);
        unmap();
    }

    
    return size;
}

template <typename Handle>
inline size_t Allocated<Handle>::update(void const *data, size_t size, size_t offset)
{
	return update(reinterpret_cast<const uint8_t *>(data), size, offset);
}

template <typename Handle>
inline size_t Allocated<Handle>::update(const char* data, size_t size, size_t offset)
{
	return update(reinterpret_cast<const uint8_t *>(data), size, offset);
}

