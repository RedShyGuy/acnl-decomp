#pragma once

#include "decomp.h"
#include "Other/dBase.h"

// vtable +0xDE6C4 in ModuleMiniGame0.cro, offset_to_top 0, 16 entries
class BsEscapeFogMgr : public ::Base
{
public:
    BsEscapeFogMgr(); // ModuleMiniGame0.cro +0x001744 (import thunk 0x00150808)
    virtual ~BsEscapeFogMgr(); // ModuleMiniGame0.cro +0x0017F4 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleMiniGame0.cro +0x0016CC slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleMiniGame0.cro +0x001720 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x001700 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x0016A8 slot 0x30
    u32 GetTypeMask(); // ModuleMiniGame0.cro +0x0B6974 slot 0x3C
    u8 m_Unknown14[0x38]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeFogMgr, 0x4C);
