#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"
#include "math/dAngle16.h"

// RTTI 16AcInsectFieldFly @ 0x008CC184
// vtable 0x00840518 (vptr 0x00840520), offset_to_top 0, 56 entries
// vtable 0x008F1FBC (vptr 0x008F1FC4), offset_to_top 0, 56 entries
// vtable 0x008F20CC (vptr 0x008F20D4), offset_to_top -468, 11 entries
// vtable 0x0084096C (vptr 0x00840974), offset_to_top -484, 11 entries
// A flying insect of the field (class name after the RTTI, all other names are ours): Move keeps whether it reached the
// ground.
class AcInsectFieldFly : public ::AcInsectFieldBase
{
public:
    AcInsectFieldFly(); // 0x002A89D8
    // (both entries call the body of AcInsectFieldBase with the VTT argument; inline: the derived classes call that
    // body directly)
    // 0x002A8A0C slot 0x04 (deleting dtor)
    virtual ~AcInsectFieldFly() {} // 0x002A8A24 slot 0x00
    // AcInsectFieldBase::Move, keeping the result of UpdateGround
    void Move(); // 0x002A8860 slot 0x64

    // no player and no NPC stands at the unit and it can be flown over at height (the derived classes of the modules
    // call these)
    bool IsUnitFree(s32 x, s32 z, f32 height) const; // 0x002A83E0
    // SetTargetNeighbor away from the threat
    bool SetEscapeTarget(); // 0x002A85C0
    // flies to one of the eight neighbours of its unit whose next two units are free, near the direction of angle
    // (false: none is free)
    bool SetTargetNeighbor(math::Angle16 angle); // 0x002A85E0

    // the neighbours of SetTargetNeighbor and the units behind them, turning from +z over +x
    static const s8 s_NeighborX[8];
    static const s8 s_NeighborZ[8];
    static const s8 s_NeighborX2[8];
    static const s8 s_NeighborZ2[8];

    // (in the tail padding of AcInsectFieldBase)
    bool m_IsDirectionBlocked;     // 0x1CF the neighbour in the wanted direction was not free (SetTargetNeighbor)
    bool m_IsGroundReached;        // 0x1D0 UpdateGround of the last Move
};
ASSERT_OFFSET(AcInsectFieldFly, m_IsDirectionBlocked, 0x1CF);
ASSERT_OFFSET(AcInsectFieldFly, m_IsGroundReached, 0x1D0);
