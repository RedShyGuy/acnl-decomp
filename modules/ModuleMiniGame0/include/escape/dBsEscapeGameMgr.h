#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDF5CC in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsEscapeGameMgr : public ::UtlBase<Base>
{
public:
    BsEscapeGameMgr(); // ModuleMiniGame0.cro +0x02FC24 (import thunk 0x00150EA0)
    virtual ~BsEscapeGameMgr(); // ModuleMiniGame0.cro +0x02FD40 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x02FB5C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x02F658 slot 0x30
    virtual void OnNotify(); // ModuleMiniGame0.cro +0x02F078 slot 0x38
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x02EF2C slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x02ED70 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x02E8D8 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x02F198 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x02F100 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x02F0AC slot 0x54
    u8 m_Unknown14[0x37C]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeGameMgr, 0x390);
} // namespace escape
