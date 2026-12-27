#pragma once

#include "decomp.h"
#include "escape/dBsEscapeEventBase.h"

namespace escape {
// vtable +0xE0FD4 in ModuleMiniGame0.cro, offset_to_top 0, 40 entries
class BsEscapeEventDayStart : public ::escape::BsEscapeEventBase
{
public:
    BsEscapeEventDayStart(); // ModuleMiniGame0.cro +0x083F24 (import thunk 0x00150F48)
    virtual ~BsEscapeEventDayStart(); // ModuleMiniGame0.cro +0x083F54 slot 0x00
    u8 m_UnknownA8[0x4]; // 0xA8 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeEventDayStart, 0xAC);
} // namespace escape
