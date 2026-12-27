#pragma once

#include "decomp.h"
#include "esc/dBsEscModelBase.h"

namespace escape {
// vtable +0xDFEF4 in ModuleMiniGame0.cro, offset_to_top 0, 35 entries
class BsEscapeStageFish : public ::esc::BsEscModelBase
{
public:
    BsEscapeStageFish(); // ModuleMiniGame0.cro +0x045690 (import thunk 0x00150EE8)
    virtual ~BsEscapeStageFish(); // ModuleMiniGame0.cro +0x04578C slot 0x00
    u8 m_Unknown14[0x22C]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeStageFish, 0x240);
} // namespace escape
