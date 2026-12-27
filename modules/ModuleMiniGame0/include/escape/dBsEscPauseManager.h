#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDFAB4 in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsEscPauseManager : public ::UtlBase<Base>
{
public:
    BsEscPauseManager(); // ModuleMiniGame0.cro +0x03F988 (import thunk 0x00150ED8)
    virtual ~BsEscPauseManager(); // ModuleMiniGame0.cro +0x03FA24 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x03F978 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x03F628 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x03EE60 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x03EE14 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x03EE0C slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x03EE84 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x03EE7C slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x03EE68 slot 0x54
    u8 m_Unknown14[0x14F0]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscPauseManager, 0x1504);
} // namespace escape
