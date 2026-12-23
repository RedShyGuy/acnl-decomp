#pragma once

#include "types.h"

namespace sead {

// A 32-bit value with atomic read-modify-write operations over ldrex/strex (the class and its
// names are ours). Used for the findContainHeap cache of a thread (the lowest bit marks "in use").
class AtomicU32
{
public:
    AtomicU32() : mValue(0) {} // 0x00138D74 (name is ours)

    u32 load() const { return mValue; }
    void store(u32 value) { mValue = value; }

    // the value before the operation
    u32 fetchOr(u32 value)
    {
        u32 old;
        do {
            old = __ldrex(&mValue);
        } while (__strex(old | value, &mValue));
        return old;
    }

    // the value before the operation
    u32 fetchAnd(u32 value)
    {
        u32 old;
        do {
            old = __ldrex(&mValue);
        } while (__strex(old & value, &mValue));
        return old;
    }

    // stores desired if the value is expected; *original gets the value found (the original gives
    // the exclusive access up without a clrex)
    bool compareExchange(u32 expected, u32 desired, u32* original)
    {
        u32 old;
        do {
            old = __ldrex(&mValue);
            if (old != expected) {
                *original = old;
                return false;
            }
        } while (__strex(desired, &mValue));
        *original = old;
        return true;
    }

private:
    volatile u32 mValue;
};

} // namespace sead
