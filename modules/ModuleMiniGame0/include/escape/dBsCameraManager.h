#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDF564 in ModuleMiniGame0.cro, offset_to_top 0, 24 entries
class BsCameraManager : public ::UtlBase<Base>
{
public:
    BsCameraManager(); // ModuleMiniGame0.cro +0x02E880 (import thunk 0x00150E98)
    virtual ~BsCameraManager(); // ModuleMiniGame0.cro +0x02E8D4 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x02E868 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x02E844 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x02E804 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x02E7FC slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x02E7E0 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x02E82C slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x02E824 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x02E80C slot 0x54
    u8 m_Unknown14[0x20]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsCameraManager, 0x34);
} // namespace escape
