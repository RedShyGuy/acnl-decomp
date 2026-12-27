#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xE01D4 in ModuleMiniGame0.cro, offset_to_top 0, 23 entries
class BsEscapeBgmManager : public ::UtlBase<Base>
{
public:
    BsEscapeBgmManager(); // ModuleMiniGame0.cro +0x07915C (import thunk 0x00150F08)
    virtual ~BsEscapeBgmManager(); // ModuleMiniGame0.cro +0x079234 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x079144 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x078F58 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x078B08 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x078B00 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x078AE8 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x078B34 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x078B2C slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x078B24 slot 0x54
    u8 m_Unknown14[0x90]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeBgmManager, 0xA4);
} // namespace escape
