#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x13250 in ModuleRealVillage.cro, offset_to_top 0, 89 entries
class AcNpcSpKaburiba : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpKaburiba(); // ModuleRealVillage.cro +0x005CF4 (import thunk 0x001508C0)
    virtual ~AcNpcSpKaburiba(); // ModuleRealVillage.cro +0x005E70 slot 0x00
    u8 m_Unknown1DD4[0x754]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpKaburiba, 0x2528);
