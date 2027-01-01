#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldSwim.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// The pond skater of the field (item::INSECT_ID_PONDSKATER; class name after the RTTI, the rest is ours). The
// virtual base ObjectResource is at 0x240.
// vtable +0x96E64 in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x96F50 in ModuleOutdoor.cro, offset_to_top -480, 9 entries
// vtable +0x96F7C in ModuleOutdoor.cro, offset_to_top -552, 2 entries
// vtable +0x96FB4 in ModuleOutdoor.cro, offset_to_top -576, 11 entries
class AcIsFdWaterStrider : public ::AcInsectFieldSwim, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdWaterStrider>
{
public:
    AcIsFdWaterStrider(); // ModuleOutdoor.cro +0x0577E4 (import thunk 0x00150B08)
    virtual ~AcIsFdWaterStrider(); // ModuleOutdoor.cro +0x05787C slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x057184, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x0576A4, the table gets it from the import table of static.crs)

    const AcInsectFieldSwim::Param* m_pParam; // 0x234 (OnSetup)
    s32 m_Frames;                             // 0x238 counts up to m_FrameLimit, then the state changes
    s32 m_FrameLimit;                         // 0x23C
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07E514 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07E4F0 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x057620 slot 0x70
};
ASSERT_OFFSET(AcIsFdWaterStrider, m_pParam, 0x234);
ASSERT_OFFSET(AcIsFdWaterStrider, m_FrameLimit, 0x23C);
