#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x20CE4 in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x20DA4 in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x20DD8 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x20E10 in ModuleMusIns.cro, offset_to_top -760, 11 entries
class AcIsMuMosquito : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuMosquito>
{
public:
    AcIsMuMosquito(); // ModuleMusIns.cro +0x007DC4 (import thunk 0x00150790)
    virtual ~AcIsMuMosquito(); // ModuleMusIns.cro +0x007EC0 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x007B2C, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011C78 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011C54 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x007CEC slot 0x70
    u8 m_Unknown2E4[0x28]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuMosquito, 0x30C);
