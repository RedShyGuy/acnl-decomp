#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xE0110 in ModuleMiniGame0.cro, offset_to_top 0, 23 entries
class BsCharaHexSelector : public ::UtlBase<Base>
{
public:
    BsCharaHexSelector(); // ModuleMiniGame0.cro +0x077190 (import thunk 0x00150EF8)
    virtual ~BsCharaHexSelector(); // ModuleMiniGame0.cro +0x077310 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x077178 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x07689C slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x075894 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x07588C slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x075884 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x076128 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x076120 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x076118 slot 0x54
    u8 m_Unknown14[0x1D4]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsCharaHexSelector, 0x1E8);
} // namespace escape
