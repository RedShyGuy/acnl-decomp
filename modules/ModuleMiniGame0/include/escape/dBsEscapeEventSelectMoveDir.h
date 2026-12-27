#pragma once

#include "decomp.h"
#include "escape/dBsEscapeEventBase.h"

namespace escape {
// vtable +0xE3238 in ModuleMiniGame0.cro, offset_to_top 0, 39 entries
class BsEscapeEventSelectMoveDir : public ::escape::BsEscapeEventBase
{
public:
    BsEscapeEventSelectMoveDir(); // ModuleMiniGame0.cro +0x09E168 (import thunk 0x00150F68)
    virtual ~BsEscapeEventSelectMoveDir(); // ModuleMiniGame0.cro +0x09E198 slot 0x00
    u8 m_UnknownA8[0x4]; // 0xA8 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeEventSelectMoveDir, 0xAC);
} // namespace escape
