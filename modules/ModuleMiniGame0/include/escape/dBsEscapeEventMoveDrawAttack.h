#pragma once

#include "decomp.h"
#include "escape/dBsEscapeEventBase.h"

namespace escape {
// vtable +0xE3884 in ModuleMiniGame0.cro, offset_to_top 0, 39 entries
class BsEscapeEventMoveDrawAttack : public ::escape::BsEscapeEventBase
{
public:
    BsEscapeEventMoveDrawAttack(); // ModuleMiniGame0.cro +0x0A0188 (import thunk 0x00150F78)
    virtual ~BsEscapeEventMoveDrawAttack(); // ModuleMiniGame0.cro +0x0A01C8 slot 0x00
    u8 m_UnknownA8[0x14]; // 0xA8 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeEventMoveDrawAttack, 0xBC);
} // namespace escape
