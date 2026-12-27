#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x66654 in ModuleIndoor.cro, offset_to_top 0, 22 entries
class BsFortuneViewMgr : public ::UtlBase<Base>
{
public:
    BsFortuneViewMgr(); // ModuleIndoor.cro +0x021DC4 (import thunk 0x001509F0)
    virtual ~BsFortuneViewMgr(); // ModuleIndoor.cro +0x021EEC slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleIndoor.cro +0x05F8CC slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleIndoor.cro +0x05F968 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x021CBC slot 0x24
    virtual oml::framework::Result Draw(); // ModuleIndoor.cro +0x021C04 slot 0x30
    u32 GetTypeMask(); // ModuleIndoor.cro +0x05A838 slot 0x3C
    virtual bool StartInitialize(); // ModuleIndoor.cro +0x021834 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleIndoor.cro +0x021474 slot 0x44
    virtual bool EndInitialize(); // ModuleIndoor.cro +0x021258 slot 0x48
    virtual bool StartFinalize(); // ModuleIndoor.cro +0x021B20 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleIndoor.cro +0x0219B8 slot 0x50
    virtual bool EndFinalize(); // ModuleIndoor.cro +0x0219B0 slot 0x54
    u8 m_Unknown14[0x34A0]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsFortuneViewMgr, 0x34B4);
