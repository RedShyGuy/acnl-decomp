#pragma once

// Exclusive access (ldrex / strex / clrex) and the "update if" pattern built on it, used by the
// lock and event primitives of nn::os (SimpleLock, LightEvent, ...).
//
// The binary always shows the same shape:
//     retry: ldrex  x, [p]
//            <condition on x>   -> fails: clrex, give up
//            <new value from x>
//            strex  status, x, [p]
//            cmp    status, #0
//            bne    retry
// which is what AtomicUpdateConditional produces once the update object is inlined.
// The names in this header are ours.

#include "types.h"

namespace nn {
namespace os {
namespace detail {

inline s32 LoadExclusive(volatile s32* p)
{
    return __ldrex(p);
}

inline bool StoreExclusive(volatile s32* p, s32 value)
{
    return __strex(value, p) != 0;
}

inline void ClearExclusive() { __clrex(); }

// waits until the writes before it are done (mcr p15, 0, rX, c7, c10, 4; e.g. before a request in
// the shared memory of a module is marked as valid; the name is ours)
inline void DataSynchronizationBarrier()
{
    const u32 zero = 0;
    __asm { mcr p15, 0, zero, c7, c10, 4 }
}

// orders the memory accesses before it against those after it (mcr p15, 0, rX, c7, c10, 5; the
// name is ours)
inline void DataMemoryBarrier()
{
    const u32 zero = 0;
    __asm { mcr p15, 0, zero, c7, c10, 5 }
}


// 16 bit variants (ldrexh / strexh)
inline s16 LoadExclusive(volatile s16* p)
{
    return __ldrex(p);
}

inline bool StoreExclusive(volatile s16* p, s16 value)
{
    return __strex(value, p) != 0;
}

// One exclusive access to *p: Load, then Store, which fails if another core or thread was faster.
template <typename T>
class ExclusiveAccess
{
public:
    explicit ExclusiveAccess(volatile T* p) : m_p(p) {}

    T Load() { return __ldrex(m_p); }
    bool Store(T value)
    {
        if (__strex(value, m_p)) {
            return false;
        }
        return true;
    }
    // gives the access up without a Store
    void Clear() { __clrex(); }

private:
    volatile T* m_p;
};

// Atomically adds delta, returns the new value.
inline s32 AtomicAdd(volatile s32* p, s32 delta)
{
    ExclusiveAccess<s32> access(p);
    s32 value;
    s32 newValue;
    do {
        value = access.Load();
        newValue = value + delta;
    } while (!access.Store(newValue));
    return newValue;
}

inline s16 AtomicAdd(volatile s16* p, s16 delta)
{
    ExclusiveAccess<s16> access(p);
    s16 value;
    s16 newValue;
    do {
        value = access.Load();
        newValue = value + delta;
    } while (!access.Store(newValue));
    return newValue;
}

// If *p == compare, atomically sets it to value. Returns the old contents either way.
inline s32 AtomicCompareAndSwap(volatile s32* p, s32 compare, s32 value)
{
    ExclusiveAccess<s32> access(p);
    s32 old;
    do {
        old = access.Load();
        if (old != compare) {
            access.Clear();
            break;
        }
    } while (!access.Store(value));
    return old;
}

// Atomically replaces *p by an updated value if the update object agrees.
// Update: bool operator()(s32& newValue, const s32& value) const - returns false to leave *p unchanged, otherwise
// newValue is stored.
// Returns whether *p was updated.
template <typename Update>
inline bool AtomicUpdateConditional(volatile s32* p, const Update& update)
{
    ExclusiveAccess<s32> access(p);
    s32 value;
    s32 newValue;
    for (;;) {
        value = access.Load();
        if (!update(newValue, value)) {
            access.Clear();
            return false;
        }
        if (access.Store(newValue)) {
            return true;
        }
    }
}

// Atomically stores value (a plain store would not cancel another core's exclusive access).
template <typename T>
struct StoreValue
{
    explicit StoreValue(T value) : m_Value(value) {}
    bool operator()(T& newValue, const T&) const
    {
        newValue = m_Value;
        return true;
    }

    T m_Value;
};

inline void AtomicStore(volatile s32* p, s32 value)
{
    AtomicUpdateConditional(p, StoreValue<s32>(value));
}

inline void AtomicStore(volatile s16* p, s16 value)
{
    ExclusiveAccess<s16> access(p);
    do {
        access.Load();
    } while (!access.Store(value));
}

} // namespace detail
} // namespace os
} // namespace nn
