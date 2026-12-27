#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x13F74 in ModuleRealVillage.cro, offset_to_top 0, 89 entries
class AcNpcSpTunekichiEvent : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpTunekichiEvent(); // ModuleRealVillage.cro +0x00DA34 (import thunk 0x00150CE0)
    virtual ~AcNpcSpTunekichiEvent(); // ModuleRealVillage.cro +0x00DBF8 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleRealVillage.cro +0x00D8E4 slot 0x24
    u8 m_Unknown1DD4[0x774]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpTunekichiEvent, 0x2548);
