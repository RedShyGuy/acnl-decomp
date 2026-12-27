#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDF18C in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsGamepadMenu : public ::UtlBase<Base>
{
public:
    BsGamepadMenu(); // ModuleMiniGame0.cro +0x028EAC (import thunk 0x00150E78)
    virtual ~BsGamepadMenu(); // ModuleMiniGame0.cro +0x028EE8 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x028EA4 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x028E98 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x028E78 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x028E70 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x028E68 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x028E90 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x028E88 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x028E80 slot 0x54
    u8 m_Unknown14[0x8]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsGamepadMenu, 0x1C);
} // namespace escape
