#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x21024 in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x210E4 in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x21118 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x21150 in ModuleMusIns.cro, offset_to_top -804, 11 entries
class AcIsMuButterfly : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuButterfly>
{
public:
    AcIsMuButterfly(); // ModuleMusIns.cro +0x009644 (import thunk 0x00150880)
    virtual ~AcIsMuButterfly(); // ModuleMusIns.cro +0x009780 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x0091A0, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011CD0 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011CAC slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x0094DC slot 0x70
    u8 m_Unknown2E4[0x54]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuButterfly, 0x338);
