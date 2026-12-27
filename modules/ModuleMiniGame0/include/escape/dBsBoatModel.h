#pragma once

#include "decomp.h"
#include "esc/dBsEscModelBase.h"

namespace escape {
// vtable +0xDEDB0 in ModuleMiniGame0.cro, offset_to_top 0, 35 entries
class BsBoatModel : public ::esc::BsEscModelBase
{
public:
    BsBoatModel(); // ModuleMiniGame0.cro +0x013FCC (import thunk 0x00150E40)
    virtual ~BsBoatModel(); // ModuleMiniGame0.cro +0x0142C8 slot 0x00
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x0113E4 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x013BE4 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x013B3C slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x0114F8 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x0114F0 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x013C34 slot 0x54
    u8 m_Unknown14[0x2E7C]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsBoatModel, 0x2E90);
} // namespace escape
