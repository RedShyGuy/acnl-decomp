#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x13B30 in ModuleRealVillage.cro, offset_to_top 0, 89 entries
class AcNpcSpCleaningVisit : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpCleaningVisit(); // ModuleRealVillage.cro +0x00B26C (import thunk 0x00150C28)
    virtual ~AcNpcSpCleaningVisit(); // ModuleRealVillage.cro +0x00B450 slot 0x00
    u8 m_Unknown1DD4[0x77C]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpCleaningVisit, 0x2550);
