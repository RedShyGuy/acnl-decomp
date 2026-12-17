#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"
#include "field/dNeighborUnits.h"

// RTTI 21AcInsectFieldRestless @ 0x008CCC24
// vtable 0x008F5B54 (vptr 0x008F5B5C), offset_to_top 0, 57 entries
// vtable 0x008F5C68 (vptr 0x008F5C70), offset_to_top -476, 11 entries
// An insect of the field that walks from unit to unit on the ground (the hermit crabs, pill bugs, scorpions and other
// walkers of the modules derive from it; class name after the RTTI, all other names are ours). The units it may walk on
// pass m_UnitTest; on the units of FdInfo::HasPartIn891697 it walks with IsPartUnitFree instead.
class AcInsectFieldRestless : public ::AcInsectFieldBase
{
public:
    // what is at a unit (GetUnitKind)
    enum UnitKind : u8
    {
        UNIT_KIND_FREE = 1,
        UNIT_KIND_BLOCKED_FAR = 2,
        UNIT_KIND_BLOCKED = 4,
    };

    explicit AcInsectFieldRestless(NeighborUnitTest unitTest); // 0x00324654
    // (both entries call the body of AcInsectFieldBase with the VTT argument)
    virtual ~AcInsectFieldRestless(); // 0x003246BC slot 0x00
    // 0x003246A4 slot 0x04 (deleting dtor)
    // AcInsectFieldBase::UpdateGround; a blocked insect may stay on the part units, else it goes back on x / z
    bool UpdateGround() override; // 0x00323C00 slot 0xC8
    // the base position falls with the ground distance behind it (in m_PrevRotation.y + half a turn); always: also
    // when the ground there is more than a unit lower
    virtual void UpdateFall(f32 distance, bool always); // 0x00323AB4 slot 0xE0

    // the base unit is one of FdInfo::HasPartIn891697
    bool IsOnPartUnit(); // 0x00323BD4
    // the height of the target: of the field on the part units and where m_UnitTest passes, else that of the base
    void UpdateTargetHeight(); // 0x00323F44
    // the target becomes a free one of the eight neighbours (away: the one farthest from threat, else a random one),
    // with even chance moved by up to distance in its direction along the line; false: all four sides are blocked
    bool SetNextTarget(const nn::math::VEC3* threat, f32 distance, bool away); // 0x00323FB4
    // the test of the part units: no part 95E93E, HasAttributeFlag02At, no hole
    static bool IsPartUnitFree(s32 x, s32 z, f32 height); // 0x00324348
    // what is at the unit: 1 nothing that blocks, 2 something that blocks at m_BlockRadius or farther, 4 something
    // nearer (or no field)
    UnitKind GetUnitKind(s32 x, s32 z); // 0x003243C0
    // the base unit: something blocks near, or m_UnitTest fails there
    bool IsBaseUnitBlocked(); // 0x003244BC
    // m_UnitTest fails on all four sides of the base unit
    bool IsBaseUnitSurrounded(); // 0x0032452C
    // not on the part units and not in water, and IsBaseUnitBlocked or IsBaseUnitSurrounded
    bool IsStuck(); // 0x00324570


    NeighborUnitTest m_UnitTest;   // 0x1D0
    f32 m_BlockRadius;             // 0x1D4 (GetUnitKind)
    f32 m_FallAcceleration;        // 0x1D8 added to m_FallSpeed (UpdateFall)
};
ASSERT_OFFSET(AcInsectFieldRestless, m_UnitTest, 0x1D0);
ASSERT_OFFSET(AcInsectFieldRestless, m_FallAcceleration, 0x1D8);
