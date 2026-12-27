#pragma once

#include "decomp.h"
#include "escape/dBsEscapeEventBase.h"

namespace escape {
// vtable +0xE11C4 in ModuleMiniGame0.cro, offset_to_top 0, 39 entries
class BsEscapeEventMoveWait : public ::escape::BsEscapeEventBase
{
public:
    BsEscapeEventMoveWait(); // ModuleMiniGame0.cro +0x085B3C (import thunk 0x00150F50)
    virtual ~BsEscapeEventMoveWait(); // ModuleMiniGame0.cro +0x085B6C slot 0x00
    u8 m_UnknownA8[0x4]; // 0xA8 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeEventMoveWait, 0xAC);
} // namespace escape
