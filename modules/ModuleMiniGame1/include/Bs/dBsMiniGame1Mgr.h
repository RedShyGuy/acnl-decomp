#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x30EF0 in ModuleMiniGame1.cro, offset_to_top 0, 22 entries
class BsMiniGame1Mgr : public ::UtlBase<Base>
{
public:
    BsMiniGame1Mgr(); // ModuleMiniGame1.cro +0x011E70 (import thunk 0x00150818)
    virtual ~BsMiniGame1Mgr(); // ModuleMiniGame1.cro +0x012264 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleMiniGame1.cro +0x02E4F4 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleMiniGame1.cro +0x02E590 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleMiniGame1.cro +0x011E14 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame1.cro +0x011D30 slot 0x30
    u32 GetTypeMask(); // ModuleMiniGame1.cro +0x02CCB4 slot 0x3C
    virtual bool StartInitialize(); // ModuleMiniGame1.cro +0x0106B8 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame1.cro +0x010168 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame1.cro +0x010140 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame1.cro +0x0107FC slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame1.cro +0x0107F4 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame1.cro +0x0106EC slot 0x54
    u8 m_Unknown14[0xC14C]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsMiniGame1Mgr, 0xC160);
