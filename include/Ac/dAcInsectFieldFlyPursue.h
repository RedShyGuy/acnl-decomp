#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldFly.h"
#include "math/dAngle16.h"

// RTTI 22AcInsectFieldFlyPursue @ 0x008CCD58
// vtable 0x008F65E4 (vptr 0x008F65EC), offset_to_top 0, 56 entries
// vtable 0x008F66F4 (vptr 0x008F66FC), offset_to_top -484, 11 entries
// A flying insect that chases the player (the hornets and mosquitoes of the modules derive from it; class name after the
// RTTI, all other names are ours): it flies straight at the player, around a two-unit object that is in the way, and
// otherwise over the free side unit nearest to the player.
class AcInsectFieldFlyPursue : public ::AcInsectFieldFly
{
public:
    AcInsectFieldFlyPursue(); // 0x0032DBA8
    // (both entries call the body of AcInsectFieldBase with the VTT argument)
    virtual ~AcInsectFieldFlyPursue(); // 0x0032DC10 slot 0x00
    // 0x0032DBF8 slot 0x04 (deleting dtor)
    // AcInsectFieldBase::UpdateGround without the water and the special attributes; a blocked insect stays under a
    // player that is above it
    bool UpdateGround() override; // 0x0032D6A8 slot 0xC8
    // the height of the surface (water or ground) at the base position
    f32 GetFieldHeight() override; // 0x006C6A3C slot 0xCC

    // sets the target to the player (false: no player, or no side unit is free)
    bool UpdatePursueTarget(); // 0x0032D7D8

    // the object that the insect flies around (the kind of FieldItemInfo; meaning unknown)
    static const u8 DETOUR_ITEM_KIND = 217;
    static const s32 DETOUR_STEP_NUM = 3;

    // (in the tail padding of AcInsectFieldFly)
    math::Angle16 m_SideAngle;     // 0x1D2 the direction of the side unit it flies over
    bool m_IsOverSide;             // 0x1D4 it flies over a side unit (UpdatePursueTarget: 50 further in m_SideAngle)
    s32 m_DetourUnitX;             // 0x1D8 the origin unit of the object it flies around
    s32 m_DetourUnitZ;             // 0x1DC
    u8 m_DetourStep;               // 0x1E0 0..2: the units around the object
    u8 m_IsDetouring;              // 0x1E1
    bool m_IsDetourAtOrigin;       // 0x1E2 the insect started in the origin unit of the object (it goes around on that side)
};
ASSERT_OFFSET(AcInsectFieldFlyPursue, m_SideAngle, 0x1D2);
ASSERT_OFFSET(AcInsectFieldFlyPursue, m_IsOverSide, 0x1D4);
ASSERT_OFFSET(AcInsectFieldFlyPursue, m_DetourUnitX, 0x1D8);
ASSERT_OFFSET(AcInsectFieldFlyPursue, m_IsDetourAtOrigin, 0x1E2);
