#pragma once

#include "decomp.h"
#include "nn/nex/nex_Debug.h"
#include "nn/nex/nex_RootObject.h"
#include "nn/os/os_Atomic.h"

namespace nn {
namespace nex {
// A count that several threads change. The original has a statement that is empty in the release build in
// front of the store (an assertion). The names are ours.
class AtomicCounter
{
public:
    AtomicCounter() : m_Value(0) {}

    void operator=(s32 value)
    {
        NEX_ASSERT(value >= 0);
        m_Value = value;
    }
    operator s32() const { return m_Value; }
    // atomically adds delta, returns the new value
    s32 Add(s32 delta)
    {
        s32 value = AddExclusive(delta);
        return value;
    }

private:
    s32 AddExclusive(s32 delta)
    {
        s32 step = delta;
        s32 value;
        do {
            s32 old = __ldrex(&m_Value);
            value = old + step;
        } while (__strex(value, &m_Value) != 0);
        return value;
    }

    volatile s32 m_Value;
};

// An object with an atomic reference count that deletes itself when the last reference is
// released. The names of the members and of the inline functions are ours.
// RTTI N2nn3nex16RefCountedObjectE @ 0x008CE614
// vtable 0x008FD234 (vptr 0x008FD23C), offset_to_top 0, 2 entries
class RefCountedObject : public ::nn::nex::RootObject
{
public:
    RefCountedObject(); // 0x003839C4 | fefates:bytes [tier B]
    virtual ~RefCountedObject(); // 0x00383A10 slot 0x00 | fefates:callgraph
    // 0x003839E4 slot 0x04 (deleting dtor)

    // (inline)
    void AcquireRef() { m_RefCount.Add(1); }
    // (inline) deletes the object when the last reference is released
    void ReleaseRef()
    {
        if (m_RefCount.Add(-1) == 0 && !m_IsDeleted) {
            m_IsDeleted = true;
            delete this;
        }
    }

    AtomicCounter m_RefCount; // 0x4
    bool m_IsDeleted;         // 0x8
};
ASSERT_SIZE(RefCountedObject, 0xC);
} // namespace nex
} // namespace nn
