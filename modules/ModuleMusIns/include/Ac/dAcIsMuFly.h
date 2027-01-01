#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x22528 in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x225E8 in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x2261C in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x22654 in ModuleMusIns.cro, offset_to_top -784, 11 entries
class AcIsMuFly : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuFly>
{
public:
    AcIsMuFly(); // ModuleMusIns.cro +0x01186C (import thunk 0x00150E00)
    virtual ~AcIsMuFly(); // ModuleMusIns.cro +0x011978 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x011530, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011FAC slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011F88 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x011740 slot 0x70
    u8 m_Unknown2E4[0x40]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuFly, 0x324);
