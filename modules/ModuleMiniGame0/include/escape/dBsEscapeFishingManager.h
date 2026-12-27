#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xE18CC in ModuleMiniGame0.cro, offset_to_top 0, 23 entries
class BsEscapeFishingManager : public ::UtlBase<Base>
{
public:
    BsEscapeFishingManager(); // ModuleMiniGame0.cro +0x08DCF4 (import thunk 0x00150F60)
    virtual ~BsEscapeFishingManager(); // ModuleMiniGame0.cro +0x08DD70 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x08DCE4 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x08CE94 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x08CE64 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x08CE5C slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x08CE54 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x08CE7C slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x08CE74 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x08CE6C slot 0x54
    u8 m_Unknown14[0x2C]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeFishingManager, 0x40);
} // namespace escape
