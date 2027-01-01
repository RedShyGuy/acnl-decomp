#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x219EC in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x21AAC in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x21AE0 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x21B18 in ModuleMusIns.cro, offset_to_top -764, 11 entries
class AcIsMuMoleCricket : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuMoleCricket>
{
public:
    AcIsMuMoleCricket(); // ModuleMusIns.cro +0x00E9BC (import thunk 0x00150A58)
    virtual ~AcIsMuMoleCricket(); // ModuleMusIns.cro +0x00EAB4 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x00E4FC, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011E4C slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011E28 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x00E7D4 slot 0x70
    u8 m_Unknown2E4[0x2C]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuMoleCricket, 0x310);
