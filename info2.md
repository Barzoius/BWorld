## Fix race condition in `RefCount::release()`

### Problem

`release()` currently decrements the counter and then checks it with a separate load:

```cpp
m_refs.fetch_sub(1, std::memory_order_acq_rel);
if (get_count() == 0) delete this;
```

The decrement and the check are two independent atomic operations, so the value read by `get_count()` is not necessarily the result of this thread's decrement. This causes two bugs:

**Double delete.** With a count of 2, two threads call `release()` concurrently. Both `fetch_sub` calls complete (count is now 0), then both threads load 0 and both execute `delete this`. This is undefined behavior.

**Leak.** Between a thread's `fetch_sub` and its `get_count()`, another thread can call `add_ref()` (for example, by copying a smart pointer from a still-live reference). The first thread then reads a nonzero count even though its decrement was the one that reached zero, and the object is never deleted.

### Fix

Use the value returned by `fetch_sub` (the previous value) instead of re-reading the counter. Exactly one thread observes the transition `1 -> 0`, so exactly one thread deletes the object:

```cpp
if (m_refs.fetch_sub(1, std::memory_order_acq_rel) == 1)
    delete this;
```

### Memory ordering

`acq_rel` is used so that:
- the release half guarantees all of a thread's prior writes to the object happen-before the decrement
- the acquire half guarantees the deleting thread sees all of those writes before the destructor runs

### Optional optimization

If the extra cost of `acq_rel` on every non-final release matters to you, this is the equivalent pattern used by `std::shared_ptr` implementations and Boost's `intrusive_ptr`:

```cpp
if (m_refs.fetch_sub(1, std::memory_order_release) == 1)
{
    std::atomic_thread_fence(std::memory_order_acquire);
    delete this;
}
```

The acquire barrier is only paid by the thread that actually deletes. It is correct and slightly cheaper on weakly ordered architectures (ARM, POWER); on x86 the difference is negligible. I went with the simpler `acq_rel` version in this PR, but I'm happy to switch to the fence version if you prefer.

### Notes

- No API or behavior change aside from fixing the race.
- `add_ref()` with `memory_order_relaxed` is already correct and is unchanged.
- `get_count()` is now unused by `release()`. It remains useful for diagnostics but shouldn't be used for control flow, since the value can be stale as soon as it's read.