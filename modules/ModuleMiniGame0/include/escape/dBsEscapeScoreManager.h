#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xE0CAC in ModuleMiniGame0.cro, offset_to_top 0, 23 entries
class BsEscapeScoreManager : public ::UtlBase<Base>
{
public:
    BsEscapeScoreManager(); // ModuleMiniGame0.cro +0x081888 (import thunk 0x00150F38)
    virtual ~BsEscapeScoreManager(); // ModuleMiniGame0.cro +0x0818E0 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x081878 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x08168C slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x081638 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x081630 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x081604 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x081650 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x081648 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x081640 slot 0x54
    u8 m_Unknown14[0x198]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeScoreManager, 0x1AC);
} // namespace escape
