#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xE0950 in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsActionChainManeger : public ::UtlBase<Base>
{
public:
    BsActionChainManeger(); // ModuleMiniGame0.cro +0x07F184 (import thunk 0x00150F20)
    virtual ~BsActionChainManeger(); // ModuleMiniGame0.cro +0x07F24C slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x07F14C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x07F144 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x07F0CC slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x07F0C4 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x07F0BC slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x07F0E4 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x07F0DC slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x07F0D4 slot 0x54
    u8 m_Unknown14[0xC0]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsActionChainManeger, 0xD4);
} // namespace escape
