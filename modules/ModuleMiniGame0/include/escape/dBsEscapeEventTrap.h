#pragma once

#include "decomp.h"
#include "escape/dBsEscapeEventBase.h"

namespace escape {
// vtable +0xDFDA4 in ModuleMiniGame0.cro, offset_to_top 0, 41 entries
class BsEscapeEventTrap : public ::escape::BsEscapeEventBase
{
public:
    BsEscapeEventTrap(); // ModuleMiniGame0.cro +0x044F94 (import thunk 0x00150EE0)
    virtual ~BsEscapeEventTrap(); // ModuleMiniGame0.cro +0x044FD0 slot 0x00
    u8 m_UnknownA8[0x10]; // 0xA8 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeEventTrap, 0xB8);
} // namespace escape
