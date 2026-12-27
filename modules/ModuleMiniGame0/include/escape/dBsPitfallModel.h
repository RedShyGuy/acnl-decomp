#pragma once

#include "decomp.h"
#include "esc/dBsEscModelBase.h"

namespace escape {
// vtable +0xDF37C in ModuleMiniGame0.cro, offset_to_top 0, 35 entries
class BsPitfallModel : public ::esc::BsEscModelBase
{
public:
    BsPitfallModel(); // ModuleMiniGame0.cro +0x02B1B4 (import thunk 0x00150E90)
    virtual ~BsPitfallModel(); // ModuleMiniGame0.cro +0x02B23C slot 0x00
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x0113E4 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x0113DC slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x0113D4 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x0114F8 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x0114F0 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x06F940 slot 0x54
    u8 m_Unknown14[0x21C]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsPitfallModel, 0x230);
} // namespace escape
