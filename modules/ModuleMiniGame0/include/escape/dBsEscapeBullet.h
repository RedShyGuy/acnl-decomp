#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDF31C in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsEscapeBullet : public ::UtlBase<Base>
{
public:
    BsEscapeBullet(); // ModuleMiniGame0.cro +0x02AE94 (import thunk 0x00150E88)
    virtual ~BsEscapeBullet(); // ModuleMiniGame0.cro +0x02AF6C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x02AE84 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x02AB2C slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x02AB0C slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x02AB04 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x02A458 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x02AB24 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x02AB1C slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x02AB14 slot 0x54
    u8 m_Unknown14[0x68]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeBullet, 0x7C);
} // namespace escape
