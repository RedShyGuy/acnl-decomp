#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x216AC in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x2176C in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x217A0 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x217D8 in ModuleMusIns.cro, offset_to_top -744, 11 entries
class AcIsMuHermitCrab : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuHermitCrab>
{
public:
    AcIsMuHermitCrab(); // ModuleMusIns.cro +0x00DC04 (import thunk 0x00150990)
    virtual ~AcIsMuHermitCrab(); // ModuleMusIns.cro +0x00DCDC slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x00D8B4, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011DF4 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011DD0 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x00DB54 slot 0x70
    u8 m_Unknown2E4[0x18]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuHermitCrab, 0x2FC);
