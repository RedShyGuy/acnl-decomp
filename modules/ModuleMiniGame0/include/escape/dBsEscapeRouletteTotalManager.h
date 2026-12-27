#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xE3DDC in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsEscapeRouletteTotalManager : public ::UtlBase<Base>
{
public:
    BsEscapeRouletteTotalManager(); // ModuleMiniGame0.cro +0x0A3A2C (import thunk 0x00150F80)
    virtual ~BsEscapeRouletteTotalManager(); // ModuleMiniGame0.cro +0x0A3AA0 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x0A3418 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x0A3410 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x0A1C4C slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x0A1C44 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x0A1BD8 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x0A20C0 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x0A20B8 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x0A20B0 slot 0x54
    u8 m_Unknown14[0xE4]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeRouletteTotalManager, 0xF8);
} // namespace escape
