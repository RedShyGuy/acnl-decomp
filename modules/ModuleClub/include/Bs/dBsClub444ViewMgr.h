#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x1427C in ModuleClub.cro, offset_to_top 0, 22 entries
class BsClub444ViewMgr : public ::UtlBase<Base>
{
public:
    BsClub444ViewMgr(); // ModuleClub.cro +0x00F450 (import thunk 0x001509E8)
    virtual ~BsClub444ViewMgr(); // ModuleClub.cro +0x00F670 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleClub.cro +0x011A24 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleClub.cro +0x011AC0 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleClub.cro +0x00EF40 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleClub.cro +0x00EEFC slot 0x30
    u32 GetTypeMask(); // ModuleClub.cro +0x011098 slot 0x3C
    virtual bool StartInitialize(); // ModuleClub.cro +0x00DDF8 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleClub.cro +0x00DC18 slot 0x44
    virtual bool EndInitialize(); // ModuleClub.cro +0x00CE54 slot 0x48
    virtual bool StartFinalize(); // ModuleClub.cro +0x00E274 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleClub.cro +0x00E26C slot 0x50
    virtual bool EndFinalize(); // ModuleClub.cro +0x00E07C slot 0x54
    u8 m_Unknown14[0x8FC]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsClub444ViewMgr, 0x910);
