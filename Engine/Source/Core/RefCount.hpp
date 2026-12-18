#pragma once

#include <atomic>

class RefCount
{
public:
    virtual ~RefCount() noexcept = default;

    void add_ref() const
    {
        m_refs.fetch_add(1, std::memory_order_relaxed);
    }

    void release() const
    {
        if (m_refs.fetch_sub(1, std::memory_order_release) == 1)
		{
			std::atomic_thread_fence(std::memory_order_acquire);
			delete this;
		}
    }

    uint32_t get_count() const
    {
        return m_refs.load();
    }
private:
    mutable std::atomic<uint32_t> m_refs = 0;
};