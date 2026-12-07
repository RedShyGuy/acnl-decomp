#pragma once

#include "decomp.h"

// Instantiations found in the binary:
//   ObjectState<AcFsFdShadow>  typeinfo 0x008CB308  vtable 0x008ECC6C
template <typename T0>
class ObjectState
{
public:
    // (only the constructor of AcFsFdShadow shows the members; names are ours)
    ObjectState() : m_Unknown04(-1), m_Unknown08(0) {}
    virtual ~ObjectState() {}

    s32 m_Unknown04; // 0x04 (-1 after the constructor)
    u32 m_Unknown08; // 0x08
};
