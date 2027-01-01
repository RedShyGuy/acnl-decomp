#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// The virtual base ObjectResource is at 0x24C (class name after the RTTI, the rest is ours).
// vtable +0x95344 in ModuleOutdoor.cro, offset_to_top 0, 57 entries
// vtable +0x95434 in ModuleOutdoor.cro, offset_to_top -476, 9 entries
// vtable +0x95460 in ModuleOutdoor.cro, offset_to_top -548, 2 entries
// vtable +0x95498 in ModuleOutdoor.cro, offset_to_top -588, 11 entries
class AcIsFdSeaSlater : public ::AcInsectFieldRestless, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdSeaSlater>
{
public:
    // the parameters: an entry (8 bytes) of the table at 0x7EC of Insect/InsectFieldParameter.bin
    // (BsShowMgr::GetInsectFieldParam), chosen by the word at +4 of the insect's entry in the table 0x869890
    struct Param
    {
        f32 speed;     // 0x00 the speed while it walks (0 when m_IsBlocked); with unknown4 passed to 0x71F818
        f32 unknown4;  // 0x04
    };

    // a count of frames up to an end
    struct Timer
    {
        Timer() : count(0), end(0) {}

        s32 count; // 0x00 counts up to end
        s32 end;   // 0x04
    };

    AcIsFdSeaSlater(); // ModuleOutdoor.cro +0x02FB54 (import thunk 0x00150870)
    virtual ~AcIsFdSeaSlater(); // ModuleOutdoor.cro +0x02FC0C slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x02F34C, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs)
    static void PlaceFromNet(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                             u8 id); // (in ModuleOutdoor +0x02F9F4, the table gets it from the import table of static.crs)
    // the unit test (m_UnitTest): byte-identical with AcIsFdHermitCrab::TestUnit (see there)
    static bool TestUnit(s32 x, s32 z, f32 height); // ModuleOutdoor.cro +0x02F0B4

    const Param* m_pParam; // 0x230 (OnSetup, slot 0xD0)
    Timer m_Unknown234;    // 0x234 (end 90)
    Timer m_Unknown23C;    // 0x23C (end 30)
    f32 m_FadeRatio;       // 0x244 GetEscapeFadeRatio (* 255 the alpha of the model); 1 from the start
    s16 m_Unknown248;      // 0x248 the target of ChaseAngle on the rotation y (step 0x500); no store found in the module
    bool m_IsBlocked;      // 0x24A set when IsBaseUnitBlocked; the speed is then 0 instead of m_pParam->speed
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07DFB4 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07DF90 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x02F87C slot 0x70
};
ASSERT_SIZE(AcIsFdSeaSlater::Param, 0x8);
ASSERT_OFFSET(AcIsFdSeaSlater, m_pParam, 0x230);
ASSERT_OFFSET(AcIsFdSeaSlater, m_IsBlocked, 0x24A);
