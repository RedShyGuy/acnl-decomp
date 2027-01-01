#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// The virtual base ObjectResource is at 0x25C (class name after the RTTI, the rest is ours). Its unit test is IsCrawlingInsectUnit.
// vtable +0x91D1C in ModuleOutdoor.cro, offset_to_top 0, 57 entries
// vtable +0x91E0C in ModuleOutdoor.cro, offset_to_top -476, 9 entries
// vtable +0x91E38 in ModuleOutdoor.cro, offset_to_top -548, 2 entries
// vtable +0x91E70 in ModuleOutdoor.cro, offset_to_top -604, 11 entries
class AcIsFdLeaf : public ::AcInsectFieldRestless, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdLeaf>
{
public:
    // the parameters: an entry (24 bytes) of the table at 0x748 of Insect/InsectFieldParameter.bin
    // (BsShowMgr::GetInsectFieldParam), chosen by the word at +4 of the insect's entry in the table 0x869890
    struct Param
    {
        s32 unknown0;     // 0x00 (as a float: the divisor of the start speed and of m_FallSpeed / m_FallAcceleration)
        f32 acceleration; // 0x04 copied to m_Acceleration
        f32 unknown8;     // 0x08 (the start speed: unknown8 / unknown0 - acceleration * unknown0 * 0.5)
        f32 speed;        // 0x0C the speed while it walks (0 when m_IsBlocked)
        f32 unknown10;    // 0x10 * 30: the end of m_Unknown23C (OnSetup)
        f32 fallDistance; // 0x14 passed to UpdateFall
    };

    // a count of frames up to an end
    struct Timer
    {
        Timer() : count(0), end(0) {}

        s32 count; // 0x00 counts up to end
        s32 end;   // 0x04
    };

    AcIsFdLeaf(); // ModuleOutdoor.cro +0x00426C (import thunk 0x001504B0)
    virtual ~AcIsFdLeaf(); // ModuleOutdoor.cro +0x004334 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x00393C, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs; in the main program)
    static void PlaceFromNet(ssys::ma::Vec3*, math::Angle16Vec3*, u8) // 0x0018D168
    {
        // empty (in the original too)
    }

    const Param* m_pParam; // 0x230 (OnSetup, slot 0xD0)
    Timer m_Unknown234;    // 0x234 (end 120 or 90)
    // (end m_pParam->unknown10 * 30) when it ends: IsBaseUnitBlocked sets m_IsBlocked, else IsBaseUnitSurrounded is tested
    Timer m_Unknown23C;    // 0x23C
    Timer m_Unknown244;    // 0x244 (end 30)
    Timer m_Unknown24C;    // 0x24C (end 2)
    s16 m_TurnStep;        // 0x254 the step of ChaseAngle on the rotation y; brought to 0x500 by 0x100 a frame
    u8 m_Unknown256[2];    // 0x256 (not used)
    bool m_Unknown258;     // 0x258 (HasPartIn891697 at the unit, or the result of IsLineBlocked with m_UnitTest)
    bool m_IsBlocked;      // 0x259 set when IsBaseUnitBlocked; the speed is then 0 instead of m_pParam->speed
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07D21C slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07D1F8 slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x003F38 slot 0x70
};
ASSERT_SIZE(AcIsFdLeaf::Param, 0x18);
ASSERT_OFFSET(AcIsFdLeaf, m_pParam, 0x230);
ASSERT_OFFSET(AcIsFdLeaf, m_IsBlocked, 0x259);
