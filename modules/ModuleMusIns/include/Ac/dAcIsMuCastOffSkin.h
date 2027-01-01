#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceLoadAsyncSkeletal.h"

// vtable +0x2184C in ModuleMusIns.cro, offset_to_top 0, 45 entries
// vtable +0x2190C in ModuleMusIns.cro, offset_to_top -396, 11 entries
// vtable +0x21940 in ModuleMusIns.cro, offset_to_top -708, 2 entries
// vtable +0x21978 in ModuleMusIns.cro, offset_to_top -724, 11 entries
class AcIsMuCastOffSkin : public ::AcInsectMuseumBase, public ::ResourceLoadAsyncSkeletal, public ::ObjectState<AcIsMuCastOffSkin>
{
public:
    AcIsMuCastOffSkin(); // ModuleMusIns.cro +0x00DF64 (import thunk 0x00150A50)
    virtual ~AcIsMuCastOffSkin(); // ModuleMusIns.cro +0x00E034 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x00DD60, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011E20 slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011DFC slot 0x48
    virtual void SetupModel(); // ModuleMusIns.cro +0x00DD6C slot 0x70
    u8 m_Unknown2E4[0x4]; // 0x2E4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcIsMuCastOffSkin, 0x2E8);
