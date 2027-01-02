#pragma once

#include "decomp.h"

namespace nw {
namespace ut {
// A pointer in a binary resource, stored as the distance from the field itself (0: none). RawOffset is the
// plain stored value (it can be a member of a union); Offset recomputes the distance when it is copied to
// another place. (Names are ours.)
class RawOffset
{
public:
    // (inline)
    const void* ToPtr() const // 0x0048BA6C
    {
        const s32 offset = m_Offset;
        if (offset != 0) {
            return reinterpret_cast<const void*>(offset + reinterpret_cast<s32>(this));
        }
        return NULL;
    }
    void* ToPtr()
    {
        const s32 offset = m_Offset;
        if (offset != 0) {
            return reinterpret_cast<void*>(offset + reinterpret_cast<s32>(this));
        }
        return NULL;
    }
    template <typename T>
    const T* To() const
    {
        return static_cast<const T*>(ToPtr());
    }
    template <typename T>
    T* To()
    {
        return static_cast<T*>(ToPtr());
    }
    void Set(const void* ptr)
    {
        m_Offset = ptr != NULL ? reinterpret_cast<const u8*>(ptr) - reinterpret_cast<const u8*>(this) : 0;
    }

    s32 m_Offset; // 0x0
};
ASSERT_SIZE(RawOffset, 0x4);

class Offset : public RawOffset
{
public:
    Offset& operator=(const Offset& other)
    {
        Set(other.ToPtr());
        return *this;
    }
};
ASSERT_SIZE(Offset, 0x4);
} // namespace ut
} // namespace nw
