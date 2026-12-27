#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xE0AF8 in ModuleMiniGame0.cro, offset_to_top 0, 25 entries
class BsEscapeEventManager : public ::UtlBase<Base>
{
public:
    BsEscapeEventManager(); // ModuleMiniGame0.cro +0x080BD4 (import thunk 0x00150F30)
    virtual ~BsEscapeEventManager(); // ModuleMiniGame0.cro +0x080C44 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x080BBC slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x080AC0 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x0802EC slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x0802E4 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x0802D0 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x0809E4 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x0809DC slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x080330 slot 0x54
    u8 m_Unknown14[0xC0]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscapeEventManager, 0xD4);
} // namespace escape
