#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x1F458 in ModuleMusIns.cro, offset_to_top 0, 46 entries
// vtable +0x1F51C in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x1F550 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x1F588 in ModuleMusIns.cro, offset_to_top -760, 11 entries
class AcIsMuFlea : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuFlea>
{
public:
    AcIsMuFlea(); // ModuleMusIns.cro +0x00093C (import thunk 0x001504C0)
    virtual ~AcIsMuFlea(); // ModuleMusIns.cro +0x000A2C slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x00066C, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x0119D0 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x0119AC slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x000774 slot 0x70
    u8 m_Unknown2E4[0x28]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuFlea, 0x30C);
