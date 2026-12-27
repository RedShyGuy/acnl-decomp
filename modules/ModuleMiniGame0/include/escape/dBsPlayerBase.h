#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDF044 in ModuleMiniGame0.cro, offset_to_top 0, 24 entries
class BsPlayerBase : public ::UtlBase<Base>
{
public:
    BsPlayerBase(); // ModuleMiniGame0.cro +0x02387C (import thunk 0x00150E68)
    virtual ~BsPlayerBase(); // ModuleMiniGame0.cro +0x023B78 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x023814 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x01E604 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x01CBA8 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x01CBA0 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x01C9AC slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x01CC9C slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x01CC94 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x01CBB0 slot 0x54
    u8 m_Unknown14[0x434]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsPlayerBase, 0x448);
} // namespace escape
