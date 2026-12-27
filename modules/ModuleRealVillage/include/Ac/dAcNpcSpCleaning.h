#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x12F78 in ModuleRealVillage.cro, offset_to_top 0, 89 entries
class AcNpcSpCleaning : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpCleaning(); // ModuleRealVillage.cro +0x003AB8 (import thunk 0x001508A8)
    virtual ~AcNpcSpCleaning(); // ModuleRealVillage.cro +0x003C7C slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleRealVillage.cro +0x0117B8 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleRealVillage.cro +0x011854 slot 0x18
    u32 GetTypeMask(); // ModuleRealVillage.cro +0x010E1C slot 0x3C
    u8 m_Unknown1DD4[0x770]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpCleaning, 0x2544);
