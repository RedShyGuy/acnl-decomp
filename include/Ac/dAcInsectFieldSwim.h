#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"

// RTTI 17AcInsectFieldSwim @ ModuleOutdoor.cro +0x90588 (VTT +0x96110)
// vtable +0x96130 in ModuleOutdoor.cro (vptr +0x9613C), offset_to_top 0, 56 entries
// vtable +0x9623C in ModuleOutdoor.cro (vptr +0x9624C), offset_to_top -480, 11 entries (the virtual base ObjectResource)
// (construction vtables of the derived classes: +0x8D35C/+0x8D7B0 in AcIsFdWaterBeetle (ObjectResource at 0x24C),
// +0x8D900/+0x8DD54 in AcIsFdWaterStrider (ObjectResource at 0x240))
// An insect of the field that swims on the water: the base of AcIsFdWaterBeetle (INSECT_ID_DIVING_BEETLE) and
// AcIsFdWaterStrider (INSECT_ID_PONDSKATER) of ModuleOutdoor (class name after the RTTI of the module, all other names
// are ours). The class is in the module, which has its vtables and destructors; it overrides only the destructor (the
// other slots of its vtable are the module's copies of functions of AcInsectFieldBase, AcInsectCommon, AcObjectBase and
// Actor, with the same code as in the main program). Its constructor and the swimming helpers are in the main
// program: the derived classes call the constructor (ModuleOutdoor +0x528F0/+0x577E4), SetSpeedToTarget, SetNextTarget,
// TurnAround and CanSwim through the import table of static.crs (TrySwimTarget and SetSwimTarget are only called here).
// The insect swims along units that pass IsInsectSwimUnit and heads back to m_HomePosition when it got far from it.
class AcInsectFieldSwim : public ::AcInsectFieldBase
{
public:
    // the parameters of a swimming insect: an entry (20 bytes) of the table at 0x734 of Insect/InsectFieldParameter.bin
    // (BsShowMgr::GetInsectFieldParam), chosen by the word at +4 of the insect's entry in the table 0x869890; the
    // derived classes keep a pointer to it (set in OnSetup)
    struct Param
    {
        f32 minDistance;     // 0x00 the distances of SetNextTarget and TurnAround
        f32 maxDistance;     // 0x04
        f32 deceleration;    // 0x08 of SetSpeedToTarget
        f32 height;          // 0x0C above the water surface
        s16 collisionHeight; // 0x10 (slot 0xBC of the derived classes)
        s16 turnSpeed;       // 0x12 the step of the angle towards the target (AcIsFdWaterBeetle speeds up to it)
    };

    AcInsectFieldSwim(); // 0x002C4A5C (the base object constructor with the VTT argument)
    virtual ~AcInsectFieldSwim(); // ModuleOutdoor.cro +0x04E230 slot 0x00
    // ModuleOutdoor.cro +0x04E1F0 slot 0x04 (deleting dtor)
    // (virtual thunks of the destructor for ObjectResource: ModuleOutdoor.cro +0x081338/+0x0812EC)

    // m_Speed becomes the speed that stops at the target with the deceleration (v = sqrt(2 * deceleration * distance),
    // the distance on x / z)
    void SetSpeedToTarget(f32 deceleration); // 0x002C4204
    // the next target at a distance in [minDistance, maxDistance]: ahead (in m_PrevRotation.y) when the water goes on
    // for lookAhead there (back towards m_HomePosition when farther than five units from it, else a random turn of up to
    // 60 degrees), else turned around (TurnAround); false when no target was found (m_TurnCount counts these)
    bool SetNextTarget(f32 minDistance, f32 maxDistance, f32 lookAhead); // 0x002C4274
    // a target in the direction behind the insect (turned by 10 degrees more for each failed try, m_TurnCount), else to
    // its left or right; true (and the counters cleared) when one was found
    bool TurnAround(f32 minDistance, f32 maxDistance); // 0x002C45C0
    // a target in the direction angle turned by -range..range degrees in steps of 10 at a random distance in
    // [minDistance, maxDistance]: true for the first one that is at least minDistance away
    DECOMP_NOINLINE bool TrySwimTarget(s16 angle, f32 range, f32 minDistance, f32 maxDistance); // 0x002C4680
    // the target becomes the point at distance in the direction angle, shortened to where the water goes on; with no
    // field on the way it is the position, and it is moved towards the position (20% at a time, at most ten times)
    // until the water goes on for 16 around it
    DECOMP_NOINLINE void SetSwimTarget(s16 angle, f32 distance); // 0x002C4744
    // the water goes on from from for distance in the direction angle and, unless sideDistance is 0, for sideDistance
    // to both sides (false near a waterfall)
    DECOMP_NOINLINE bool CanSwim(const nn::math::VEC3* from, s16 angle, f32 distance, f32 sideDistance) const; // 0x002C48BC

    nn::math::VEC3 m_HomePosition; // 0x1D0 the position at the setup (the derived classes, slot 0xD0)
    u8 m_TurnCount;                // 0x1DC the tries of SetNextTarget that found no target
};
ASSERT_SIZE(AcInsectFieldSwim::Param, 0x14);
ASSERT_OFFSET(AcInsectFieldSwim, m_HomePosition, 0x1D0);
ASSERT_OFFSET(AcInsectFieldSwim, m_TurnCount, 0x1DC);
