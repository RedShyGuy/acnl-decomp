#pragma once

#include "decomp.h"
#include "Other/dMenuBase.h"
#include "state/dMode.h"

// vtable +0x13714 in ModuleDream.cro, offset_to_top 0, 25 entries
// vtable +0x13780 in ModuleDream.cro, offset_to_top -40, 3 entries
class BsMenuAreaResult : public ::MenuBase, public ::state::Mode<BsMenuAreaResult>
{
public:
    BsMenuAreaResult(); // ModuleDream.cro +0x007A4C (import thunk 0x00150A00)
    virtual ~BsMenuAreaResult(); // ModuleDream.cro +0x004E40 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleDream.cro +0x00758C slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleDream.cro +0x0079D0 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleDream.cro +0x00789C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleDream.cro +0x007550 slot 0x30
    u32 GetTypeMask(); // ModuleDream.cro +0x00A110 slot 0x3C
    virtual void FUN_006ab3d8(); // ModuleDream.cro +0x00A058 slot 0x40
    virtual void OnClose(); // ModuleDream.cro +0x00A064 slot 0x44
    virtual void FUN_006ab3f4(bool value); // ModuleDream.cro +0x00A070 slot 0x48
    virtual bool FUN_006ab450(); // ModuleDream.cro +0x00A088 slot 0x4C
    virtual void FUN_006ab3e0(bool value); // ModuleDream.cro +0x00A05C slot 0x50
    virtual bool FUN_006ab440(); // ModuleDream.cro +0x00A080 slot 0x54
    virtual void FUN_006ab3fc(bool value); // ModuleDream.cro +0x00A078 slot 0x58
    virtual bool FUN_006ab3ec(); // ModuleDream.cro +0x00A068 slot 0x5C
    virtual bool FUN_00767b30(); // ModuleDream.cro +0x00A244 slot 0x60
    u8 m_Unknown4C[0xA7B4]; // 0x4C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsMenuAreaResult, 0xA800);
