#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"

// vtable +0x2D2A8 in ModuleMusFish.cro, offset_to_top 0, 46 entries
// vtable +0x2D36C in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2D3C8 in ModuleMusFish.cro, offset_to_top -552, 11 entries
class AcFsMuDefault : public ::AcFishMuseumBase
{
public:
    AcFsMuDefault(); // ModuleMusFish.cro +0x004D70 (import thunk 0x00150660)
    virtual ~AcFsMuDefault(); // ModuleMusFish.cro +0x004DD8 slot 0x00
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A47C slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x004D6C slot 0x70
    u8 m_Unknown21C[0x20]; // 0x21C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuDefault, 0x23C);
