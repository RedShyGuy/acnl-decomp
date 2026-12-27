#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xE0728 in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsEscapeEventWindow : public ::UtlBase<Base>
{
public:
    BsEscapeEventWindow(); // ModuleMiniGame0.cro +0x07DFC0 (import thunk 0x00150F18)
    virtual ~BsEscapeEventWindow(); // ModuleMiniGame0.cro +0x07E010 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x07DFB8 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x07DFB0 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x07DF90 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x07DF88 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x07DF80 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x07DFA8 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x07DFA0 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x07DF98 slot 0x54
    u8 m_Unknown14[0x10]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeEventWindow, 0x24);
} // namespace escape
