#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetSklVis.h"

// The virtual base ObjectResource is at 0x25C (class name after the RTTI, the rest is ours). Same layout as AcIsFdLeaf.
// vtable +0x95CFC in ModuleOutdoor.cro, offset_to_top 0, 57 entries
// vtable +0x95DEC in ModuleOutdoor.cro, offset_to_top -476, 9 entries
// vtable +0x95E18 in ModuleOutdoor.cro, offset_to_top -548, 2 entries
// vtable +0x95E50 in ModuleOutdoor.cro, offset_to_top -604, 11 entries
class AcIsFdHermitCrab : public ::AcInsectFieldRestless, public ::ResourceGetSklVis, public ::ObjectState<AcIsFdHermitCrab>
{
public:
    // the parameters: an entry (20 bytes) of the table at 0x874 of Insect/InsectFieldParameter.bin
    // (BsShowMgr::GetInsectFieldParam), chosen by the word at +4 of the insect's entry in the table 0x869890
    struct Param
    {
        s32 unknown0;     // 0x00 (as a float: the divisor of the start speed and of m_FallSpeed / m_FallAcceleration)
        f32 acceleration; // 0x04 copied to m_Acceleration
        f32 unknown8;     // 0x08 (the start speed: unknown8 / unknown0 - acceleration * unknown0 * 0.5)
        f32 speed;        // 0x0C the speed while it walks (0 when m_IsBlocked)
        f32 unknown10;    // 0x10 * 30: the end of m_Unknown23C (OnSetup)
    };

    // a count of frames up to an end
    struct Timer
    {
        Timer() : count(0), end(0) {}

        s32 count; // 0x00 counts up to end
        s32 end;   // 0x04
    };

    AcIsFdHermitCrab(); // ModuleOutdoor.cro +0x03605C (import thunk 0x00150988)
    virtual ~AcIsFdHermitCrab(); // ModuleOutdoor.cro +0x036124 slot 0x00
    // the place of a new insect (g_InsectPlaceFuncs); false: none
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleOutdoor +0x03578C, the table gets it from the import table of static.crs)
    // the place of an insect from the net states (g_InsectNetPlaceFuncs; in the main program)
    static void PlaceFromNet(ssys::ma::Vec3*, math::Angle16Vec3*, u8) // 0x002A8A38
    {
        // empty (in the original too)
    }
    // the unit test (m_UnitTest): inside the field; on NAME_LOBBY_ISLAND not IsAttribute02_03_04_A2_A5_F8 and no grown tree,
    // bush, SvFgName::Func769DE0 or NAME_HOLE there; elsewhere the unit height not above height, one of
    // FdInfo::HasPartIn89166C, HasPart95E93E, IsFlat or HasAttributeFlag08At, and no grown tree, Func769DE0 or NAME_HOLE
    // (byte-identical with AcIsFdSeaSlater::TestUnit)
    static bool TestUnit(s32 x, s32 z, f32 height); // ModuleOutdoor.cro +0x035564

    const Param* m_pParam; // 0x230 (OnSetup, slot 0xD0)
    Timer m_Unknown234;    // 0x234 (end 120)
    // (end m_pParam->unknown10 * 30) when it ends: IsBaseUnitBlocked sets m_IsBlocked, else IsBaseUnitSurrounded is tested
    Timer m_Unknown23C;    // 0x23C
    Timer m_Unknown244;    // 0x244 (end 60)
    Timer m_Unknown24C;    // 0x24C (end 2)
    s16 m_TurnStep;        // 0x254 the step of ChaseAngle on the rotation y; brought to 0x500 by 0x100 a frame
    u8 m_Unknown256[2];    // 0x256 (not used)
    bool m_Unknown258;     // 0x258 (as in AcIsFdLeaf)
    bool m_IsBlocked;      // 0x259 set when IsBaseUnitBlocked; the speed is then 0 instead of m_pParam->speed
    virtual u32 vf_0x8C(); // ModuleOutdoor.cro +0x07E0A0 slot 0x8C
    virtual const char* vf_0x48(); // ModuleOutdoor.cro +0x07E07C slot 0x48
    virtual void SetupModel(); // ModuleOutdoor.cro +0x035C30 slot 0x70
};
ASSERT_SIZE(AcIsFdHermitCrab::Param, 0x14);
ASSERT_OFFSET(AcIsFdHermitCrab, m_pParam, 0x230);
ASSERT_OFFSET(AcIsFdHermitCrab, m_IsBlocked, 0x259);
