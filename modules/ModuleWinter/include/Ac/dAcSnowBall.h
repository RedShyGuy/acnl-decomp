#pragma once

#include "decomp.h"
#include "Other/dDemoActor.h"
#include "Utl/dUtlBase.h"

// vtable +0x12568 in ModuleWinter.cro, offset_to_top 0, 36 entries
class AcSnowBall : public ::UtlBase<DemoActor>
{
public:
    class SpWrapObjTalkRecept;
    AcSnowBall(); // ModuleWinter.cro +0x00B150 (import thunk 0x001504E8)
    virtual ~AcSnowBall(); // ModuleWinter.cro +0x00B2D0 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleWinter.cro +0x00A4B0 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleWinter.cro +0x009E68 slot 0x30
    virtual bool StartInitialize(); // ModuleWinter.cro +0x001810 slot 0x78
    virtual oml::framework::Result UpdateInitialize(); // ModuleWinter.cro +0x0017F4 slot 0x7C
    virtual bool EndInitialize(); // ModuleWinter.cro +0x000EF8 slot 0x80
    virtual bool StartFinalize(); // ModuleWinter.cro +0x0028E4 slot 0x84
    virtual oml::framework::Result UpdateFinalize(); // ModuleWinter.cro +0x0028DC slot 0x88
    virtual bool EndFinalize(); // ModuleWinter.cro +0x00271C slot 0x8C
    u8 m_Unknown68[0x548]; // 0x68 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcSnowBall, 0x5B0);
