#pragma once

#include "decomp.h"
#include "ssys/ma/dHeapAllocator.h"
#include "state/dMode.h"

namespace nfp {
// RTTI N3nfp9FrameworkE @ 0x008D101C
// vtable 0x00904758 (vptr 0x00904760), offset_to_top 0, 3 entries
class Framework : public ::state::Mode<nfp::Framework>
{
public:
    class Delegate;
    class Step;
    Framework(); // ctor candidate(s) 0x0051CB24 (unverified)
    virtual ~Framework(); // 0x0051CCB4 slot 0x00
    // 0x0051CC94 slot 0x04 (deleting dtor)

    u8 m_Unknown[0x384 - sizeof(::state::Mode<nfp::Framework>)]; // 0x24 (members not yet decompiled)
    ssys::ma::HeapAllocator m_Allocator; // 0x384
};
} // namespace nfp
