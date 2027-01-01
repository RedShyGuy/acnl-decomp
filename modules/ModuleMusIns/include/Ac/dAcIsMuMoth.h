#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x1F79C in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x1F85C in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x1F890 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x1F8C8 in ModuleMusIns.cro, offset_to_top -760, 11 entries
class AcIsMuMoth : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuMoth>
{
public:
    AcIsMuMoth(); // ModuleMusIns.cro +0x0016B8 (import thunk 0x001504D0)
    virtual ~AcIsMuMoth(); // ModuleMusIns.cro +0x00178C slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x0012DC, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011A28 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011A04 slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x001484 slot 0x70
    u8 m_Unknown2E4[0x28]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuMoth, 0x30C);
