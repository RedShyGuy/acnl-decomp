#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0xCA80 in ModuleStation.cro, offset_to_top 0, 89 entries
class AcNpcSpStationMaster : public ::AcNpcSp
{
public:
    class AsyncAction;
    class TalkRecept;
    AcNpcSpStationMaster(); // ModuleStation.cro +0x0058A4 (import thunk 0x00150C88)
    virtual ~AcNpcSpStationMaster(); // ModuleStation.cro +0x006FD4 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleStation.cro +0x00B918 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleStation.cro +0x00B9B4 slot 0x18
    u32 GetTypeMask(); // ModuleStation.cro +0x00A4C8 slot 0x3C
    u8 m_Unknown1DD4[0x84C]; // 0x1DD4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcSpStationMaster, 0x2620);
