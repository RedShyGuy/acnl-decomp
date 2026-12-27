#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDF12C in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsEscapeStage : public ::UtlBase<Base>
{
public:
    BsEscapeStage(); // ModuleMiniGame0.cro +0x028B44 (import thunk 0x00150E70)
    virtual ~BsEscapeStage(); // ModuleMiniGame0.cro +0x028DCC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x028394 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x027E24 slot 0x30
    virtual void OnNotify(); // ModuleMiniGame0.cro +0x0244E8 slot 0x38
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x024428 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x024420 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x023E98 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x025078 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x025070 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x024BE0 slot 0x54
    u8 m_Unknown14[0xAB8]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeStage, 0xACC);
} // namespace escape
