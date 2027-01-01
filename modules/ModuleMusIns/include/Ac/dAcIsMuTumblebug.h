#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x21508 in ModuleMusIns.cro, offset_to_top 0, 46 entries
// vtable +0x215CC in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x21600 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x21638 in ModuleMusIns.cro, offset_to_top -1180, 11 entries
class AcIsMuTumblebug : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuTumblebug>
{
public:
    AcIsMuTumblebug(); // ModuleMusIns.cro +0x00D4B8 (import thunk 0x00150898)
    virtual ~AcIsMuTumblebug(); // ModuleMusIns.cro +0x00D600 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x00CF8C, the table gets it from the import table of static.crs)
    virtual oml::framework::Result Draw(); // ModuleMusIns.cro +0x00D178 slot 0x30
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011DC8 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011DA4 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x00D0E4 slot 0x70
    u8 m_Unknown2E4[0x1CC]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuTumblebug, 0x4B0);
