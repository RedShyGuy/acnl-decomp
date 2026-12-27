#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// vtable +0xE0174 in ModuleMiniGame0.cro, offset_to_top 0, 22 entries
class BsEscLayoutManager : public ::UtlBase<Base>
{
public:
    BsEscLayoutManager(); // ModuleMiniGame0.cro +0x07877C (import thunk 0x00150F00)
    virtual ~BsEscLayoutManager(); // ModuleMiniGame0.cro +0x078904 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x078754 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x078640 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x0776F4 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x07731C slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x077314 slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x0781F8 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x0780C4 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x077FB8 slot 0x54
    u8 m_Unknown14[0x1BDF0]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscLayoutManager, 0x1BE04);
} // namespace escape
