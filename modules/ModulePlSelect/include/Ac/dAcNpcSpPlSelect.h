#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x6554 in ModulePlSelect.cro, offset_to_top 0, 89 entries
class AcNpcSpPlSelect : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpPlSelect(); // ModulePlSelect.cro +0x003B58 (import thunk 0x001508D0)
    virtual ~AcNpcSpPlSelect(); // ModulePlSelect.cro +0x003DCC slot 0x00
    virtual oml::framework::Result Initialize(); // ModulePlSelect.cro +0x004FA8 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModulePlSelect.cro +0x005044 slot 0x18
    virtual oml::framework::Result Calc(); // ModulePlSelect.cro +0x0039A0 slot 0x24
    u32 GetTypeMask(); // ModulePlSelect.cro +0x0049E8 slot 0x3C
    u8 m_Unknown1DD4[0xAB4]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpPlSelect, 0x2888);
