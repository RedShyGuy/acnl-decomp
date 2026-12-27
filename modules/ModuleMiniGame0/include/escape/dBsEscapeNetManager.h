#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xE0370 in ModuleMiniGame0.cro, offset_to_top 0, 23 entries
class BsEscapeNetManager : public ::UtlBase<Base>
{
public:
    BsEscapeNetManager(); // ModuleMiniGame0.cro +0x07A944 (import thunk 0x00150F10)
    virtual ~BsEscapeNetManager(); // ModuleMiniGame0.cro +0x07AA24 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x07A934 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x079C04 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x079BD4 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x079BCC slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x0799AC slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x079BEC slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x079BE4 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x079BDC slot 0x54
    u8 m_Unknown14[0x5E0]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeNetManager, 0x5F4);
} // namespace escape
