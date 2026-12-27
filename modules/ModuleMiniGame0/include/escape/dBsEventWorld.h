#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDEFE4 in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsEventWorld : public ::UtlBase<Base>
{
public:
    BsEventWorld(); // ModuleMiniGame0.cro +0x01C74C (import thunk 0x00150E60)
    virtual ~BsEventWorld(); // ModuleMiniGame0.cro +0x01C988 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x01C73C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x01C228 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x01ACFC slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x01ACF4 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x0178D8 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x01ADF8 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x01ADF0 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x01AD24 slot 0x54
    u8 m_Unknown14[0xAF4]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEventWorld, 0xB08);
} // namespace escape
