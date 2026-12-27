#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xE0ECC in ModuleMiniGame0.cro, offset_to_top 0, 23 entries
class BsEscapeBulletManager : public ::UtlBase<Base>
{
public:
    BsEscapeBulletManager(); // ModuleMiniGame0.cro +0x082C20 (import thunk 0x00150F40)
    virtual ~BsEscapeBulletManager(); // ModuleMiniGame0.cro +0x082CEC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x082BA8 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x08284C slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x08281C slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x082814 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x08280C slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x082834 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x08282C slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x082824 slot 0x54
    u8 m_Unknown14[0x1C8]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeBulletManager, 0x1DC);
} // namespace escape
