#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x988DC in ModuleOutdoor.cro, offset_to_top 0, 22 entries
class BsBuoyMgr : public ::UtlBase<Base>
{
public:
    BsBuoyMgr(); // ModuleOutdoor.cro +0x07D02C (import thunk 0x00150E20)
    virtual ~BsBuoyMgr(); // ModuleOutdoor.cro +0x07D160 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleOutdoor.cro +0x082F30 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleOutdoor.cro +0x082FCC slot 0x18
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x07CC60 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x07C8D8 slot 0x30
    u32 GetTypeMask(); // ModuleOutdoor.cro +0x07E638 slot 0x3C
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x07C584 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x07C284 slot 0x44
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x07BA20 slot 0x48
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x07C8D0 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x07C8C8 slot 0x50
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x07C6CC slot 0x54
    u8 m_Unknown14[0x1CC]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsBuoyMgr, 0x1E0);
