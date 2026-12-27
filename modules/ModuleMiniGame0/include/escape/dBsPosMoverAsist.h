#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xDF71C in ModuleMiniGame0.cro, offset_to_top 0, 23 entries
class BsPosMoverAsist : public ::UtlBase<Base>
{
public:
    BsPosMoverAsist(); // ModuleMiniGame0.cro +0x033C84 (import thunk 0x00150EB8)
    virtual ~BsPosMoverAsist(); // ModuleMiniGame0.cro +0x033DAC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x033C6C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x033C10 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x033358 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x033350 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x033348 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x033370 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x033368 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x033360 slot 0x54
    u8 m_Unknown14[0x154]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsPosMoverAsist, 0x168);
} // namespace escape
