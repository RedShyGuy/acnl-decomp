#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x5470 in ModuleFsInsAward.cro, offset_to_top 0, 89 entries
class AcNpcSpKameyama : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpKameyama(); // ModuleFsInsAward.cro +0x004760 (import thunk 0x001508C8)
    virtual ~AcNpcSpKameyama(); // ModuleFsInsAward.cro +0x004920 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleFsInsAward.cro +0x004CE8 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleFsInsAward.cro +0x004D84 slot 0x18
    u32 GetTypeMask(); // ModuleFsInsAward.cro +0x004AA4 slot 0x3C
    u8 m_Unknown1DD4[0x770]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpKameyama, 0x2544);
