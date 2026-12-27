#pragma once

#include "decomp.h"
#include "escape/dBsEscapeEventBase.h"

namespace escape {
// vtable +0xE0A54 in ModuleMiniGame0.cro, offset_to_top 0, 39 entries
class BsEscapeEventGetItem : public ::escape::BsEscapeEventBase
{
public:
    BsEscapeEventGetItem(); // ModuleMiniGame0.cro +0x08029C (import thunk 0x00150F28)
    virtual ~BsEscapeEventGetItem(); // ModuleMiniGame0.cro +0x0802CC slot 0x00
    u8 m_UnknownA8[0x4]; // 0xA8 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeEventGetItem, 0xAC);
} // namespace escape
