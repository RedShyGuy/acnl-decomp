#pragma once

#include "decomp.h"
#include "escape/dBsEscapeEventBase.h"

namespace escape {
// vtable +0xE1628 in ModuleMiniGame0.cro, offset_to_top 0, 41 entries
class BsEscapeEventBattleEnd : public ::escape::BsEscapeEventBase
{
public:
    BsEscapeEventBattleEnd(); // ModuleMiniGame0.cro +0x08B664 (import thunk 0x00150F58)
    virtual ~BsEscapeEventBattleEnd(); // ModuleMiniGame0.cro +0x08B698 slot 0x00
    u8 m_UnknownA8[0x8]; // 0xA8 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeEventBattleEnd, 0xB0);
} // namespace escape
