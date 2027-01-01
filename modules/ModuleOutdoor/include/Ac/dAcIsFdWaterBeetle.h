#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldSwim.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// The diving beetle of the field (item::INSECT_ID_DIVING_BEETLE; class name after the RTTI, the rest is ours). The
// virtual base ObjectResource is at 0x24C.
// vtable +0x9698C in ModuleOutdoor.cro, offset_to_top 0, 56 entries
// vtable +0x96A78 in ModuleOutdoor.cro, offset_to_top -480, 9 entries
// vtable +0x96AA4 in ModuleOutdoor.cro, offset_to_top -552, 2 entries
// vtable +0x96ADC in ModuleOutdoor.cro, offset_to_top -588, 11 entries
class AcIsFdWaterBeetle : public ::AcInsectFieldSwim, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdWaterBeetle>
{
public:
    AcIsFdWaterBeetle(); // ModuleOutdoor.cro +0x0528F0 (import thunk 0x00150A48)
    virtual ~AcIsFdWaterBeetle(); // ModuleOutdoor.cro +0x052998 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x052320, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x052754, the table gets it from the import table of static.crs)

    const AcInsectFieldSwim::Param* m_pParam; // 0x234 (OnSetup)
    s32 m_Frames;                             // 0x238 counts up to m_FrameLimit, then the state changes
    s32 m_FrameLimit;                         // 0x23C
    bool m_Unknown240;                        // 0x240
    f32 m_Unknown244;                         // 0x244
    s16 m_TurnSpeed;                          // 0x248 the step of the angle, brought to m_pParam->turnSpeed
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07E2D4 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07E2B0 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x0526E0 slot 0x70
};
ASSERT_OFFSET(AcIsFdWaterBeetle, m_pParam, 0x234);
ASSERT_OFFSET(AcIsFdWaterBeetle, m_TurnSpeed, 0x248);
