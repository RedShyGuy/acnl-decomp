#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDF654 in ModuleMiniGame0.cro, offset_to_top 0, 23 entries
class BsFreeHexCursor : public ::UtlBase<Base>
{
public:
    BsFreeHexCursor(); // ModuleMiniGame0.cro +0x02FF40 (import thunk 0x00150EA8)
    virtual ~BsFreeHexCursor(); // ModuleMiniGame0.cro +0x02FFBC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x02FF28 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x02FE20 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x02FD64 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x02FD5C slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x02FD54 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x02FE18 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x02FE10 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x02FDBC slot 0x54
    u8 m_Unknown14[0x2C]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsFreeHexCursor, 0x40);
} // namespace escape
