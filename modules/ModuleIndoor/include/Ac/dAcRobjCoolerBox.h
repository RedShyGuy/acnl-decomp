#pragma once

#include "decomp.h"
#include "Other/dDemoActor.h"
#include "Other/dObjTalkRecept.h"
#include "Utl/dUtlBase.h"

// vtable +0x6629C in ModuleIndoor.cro, offset_to_top 0, 38 entries
// vtable +0x6633C in ModuleIndoor.cro, offset_to_top -104, 72 entries
// vtable +0x66464 in ModuleIndoor.cro, offset_to_top -228, 14 entries
class AcRobjCoolerBox : public ::UtlBase<DemoActor>, public ::ObjTalkRecept
{
public:
    AcRobjCoolerBox(); // ModuleIndoor.cro +0x01B070 (import thunk 0x00150910)
    virtual ~AcRobjCoolerBox(); // ModuleIndoor.cro +0x033B98 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x01ADF8 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleIndoor.cro +0x01ADE0 slot 0x30
    virtual bool StartInitialize(); // ModuleIndoor.cro +0x01AA5C slot 0x78
    virtual oml::framework::Result UpdateInitialize(); // ModuleIndoor.cro +0x01A984 slot 0x7C
    virtual bool EndInitialize(); // ModuleIndoor.cro +0x01A578 slot 0x80
    virtual bool StartFinalize(); // ModuleIndoor.cro +0x01AD30 slot 0x84
    virtual oml::framework::Result UpdateFinalize(); // ModuleIndoor.cro +0x01AD28 slot 0x88
    virtual bool EndFinalize(); // ModuleIndoor.cro +0x01AC24 slot 0x8C
    u8 m_Unknown16C[0x358]; // 0x16C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjCoolerBox, 0x4C4);
