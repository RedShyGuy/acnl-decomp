#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDF2BC in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsCombineScene : public ::UtlBase<Base>
{
public:
    BsCombineScene(); // ModuleMiniGame0.cro +0x02A41C (import thunk 0x00150E80)
    virtual ~BsCombineScene(); // ModuleMiniGame0.cro +0x02A454 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x02A40C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x029CCC slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x029C14 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x029C0C slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x029C04 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x029C2C slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x029C24 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x029C1C slot 0x54
    u8 m_Unknown14[0x4]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsCombineScene, 0x18);
} // namespace escape
