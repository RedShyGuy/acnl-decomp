#pragma once

#include "decomp.h"
#include "Other/dDemoActor.h"
#include "Utl/dUtlBase.h"
#include "script/dITalkRecept.h"

// vtable +0x8850 in ModuleExhibition.cro, offset_to_top 0, 43 entries
// vtable +0x8904 in ModuleExhibition.cro, offset_to_top -104, 63 entries
class AcStrcModelHousePlate : public ::UtlBase<DemoActor>, public ::script::ITalkRecept
{
public:
    AcStrcModelHousePlate(); // ModuleExhibition.cro +0x00664C (import thunk 0x00150CE8)
    virtual ~AcStrcModelHousePlate(); // ModuleExhibition.cro +0x0066F0 slot 0x00
    virtual bool CanInitialize() const; // ModuleExhibition.cro +0x00661C slot 0x08
    virtual oml::framework::Result Calc(); // ModuleExhibition.cro +0x0062CC slot 0x24
    virtual oml::framework::Result Draw(); // ModuleExhibition.cro +0x006230 slot 0x30
    virtual bool StartInitialize(); // ModuleExhibition.cro +0x005FE0 slot 0x78
    virtual oml::framework::Result UpdateInitialize(); // ModuleExhibition.cro +0x005F68 slot 0x7C
    virtual bool EndInitialize(); // ModuleExhibition.cro +0x005D30 slot 0x80
    virtual bool StartFinalize(); // ModuleExhibition.cro +0x0060C8 slot 0x84
    virtual oml::framework::Result UpdateFinalize(); // ModuleExhibition.cro +0x0060C0 slot 0x88
    virtual bool EndFinalize(); // ModuleExhibition.cro +0x006068 slot 0x8C
    u8 m_UnknownE4[0x34]; // 0xE4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcStrcModelHousePlate, 0x118);
