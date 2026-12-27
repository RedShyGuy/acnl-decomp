#pragma once

#include "decomp.h"
#include "Other/dDemoActor.h"
#include "Other/dObjTalkRecept.h"
#include "Utl/dUtlBase.h"

// vtable +0x97404 in ModuleOutdoor.cro, offset_to_top 0, 40 entries
// vtable +0x974AC in ModuleOutdoor.cro, offset_to_top -104, 72 entries
// vtable +0x975D4 in ModuleOutdoor.cro, offset_to_top -228, 14 entries
class AcHomeTicketMachine : public ::UtlBase<DemoActor>, public ::ObjTalkRecept
{
public:
    AcHomeTicketMachine(); // ModuleOutdoor.cro +0x05C4BC (import thunk 0x00150BA8)
    virtual ~AcHomeTicketMachine(); // ModuleOutdoor.cro +0x05C5B4 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleOutdoor.cro +0x083258 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleOutdoor.cro +0x0832F4 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleOutdoor.cro +0x05C380 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleOutdoor.cro +0x05C34C slot 0x30
    u32 GetTypeMask(); // ModuleOutdoor.cro +0x07E670 slot 0x3C
    virtual bool StartInitialize(); // ModuleOutdoor.cro +0x05BEAC slot 0x78
    virtual oml::framework::Result UpdateInitialize(); // ModuleOutdoor.cro +0x05BE4C slot 0x7C
    virtual bool EndInitialize(); // ModuleOutdoor.cro +0x05BAD4 slot 0x80
    virtual bool StartFinalize(); // ModuleOutdoor.cro +0x05C1C0 slot 0x84
    virtual oml::framework::Result UpdateFinalize(); // ModuleOutdoor.cro +0x05C1B8 slot 0x88
    virtual bool EndFinalize(); // ModuleOutdoor.cro +0x05BFA8 slot 0x8C
    u8 m_Unknown16C[0x1BC]; // 0x16C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcHomeTicketMachine, 0x328);
