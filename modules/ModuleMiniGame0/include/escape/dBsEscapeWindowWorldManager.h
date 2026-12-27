#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xE32DC in ModuleMiniGame0.cro, offset_to_top 0, 25 entries
class BsEscapeWindowWorldManager : public ::UtlBase<Base>
{
public:
    BsEscapeWindowWorldManager(); // ModuleMiniGame0.cro +0x09E460 (import thunk 0x00150F70)
    virtual ~BsEscapeWindowWorldManager(); // ModuleMiniGame0.cro +0x09E4D0 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x09E430 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x09E2B8 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x09E1F0 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x09E1E8 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x09E1DC slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x09E2A0 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x09E298 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x09E290 slot 0x54
    u8 m_Unknown14[0x50]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeWindowWorldManager, 0x64);
} // namespace escape
