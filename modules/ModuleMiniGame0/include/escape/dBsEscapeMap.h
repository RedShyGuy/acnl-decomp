#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDEE44 in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsEscapeMap : public ::UtlBase<Base>
{
public:
    BsEscapeMap(); // ModuleMiniGame0.cro +0x016AC0 (import thunk 0x00150E48)
    virtual ~BsEscapeMap(); // ModuleMiniGame0.cro +0x016D84 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x016944 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x016710 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x0156C4 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x014D04 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x014360 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x015D38 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x015CB4 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x015830 slot 0x54
    u8 m_Unknown14[0x1C0C]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeMap, 0x1C20);
} // namespace escape
