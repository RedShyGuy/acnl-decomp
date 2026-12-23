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
};
