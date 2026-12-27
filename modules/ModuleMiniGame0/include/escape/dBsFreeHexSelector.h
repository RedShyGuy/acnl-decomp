#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDFF88 in ModuleMiniGame0.cro, offset_to_top 0, 23 entries
class BsFreeHexSelector : public ::UtlBase<Base>
{
public:
    BsFreeHexSelector(); // ModuleMiniGame0.cro +0x045E40 (import thunk 0x00150EF0)
    virtual ~BsFreeHexSelector(); // ModuleMiniGame0.cro +0x045ED8 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x045CE0 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x0458A4 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x0457BC slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x0457B4 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x0457AC slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x04589C slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x045894 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x04588C slot 0x54
    u8 m_Unknown14[0x44]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsFreeHexSelector, 0x58);
} // namespace escape
