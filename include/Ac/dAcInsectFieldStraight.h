#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"
#include "field/dNeighborUnits.h"
#include "math/dAngle16.h"

// RTTI 21AcInsectFieldStraight @ 0x008CCC30
// vtable 0x008F5CC0 (vptr 0x008F5CC8), offset_to_top 0, 57 entries
// vtable 0x008F5DD4 (vptr 0x008F5DDC), offset_to_top -496, 11 entries
// An insect of the field that runs straight lines on the ground (the dragonflies, locusts and other insects of the
// modules derive from it; class name after the RTTI, all other names are ours): away from the players near it, else in
// its own direction; a blocked line turns it more each frame until it gives up.
class AcInsectFieldStraight : public ::AcInsectFieldBase
{
public:
    // unitTest: the units it may run over, scaredUnitTest: those while it is scared
    AcInsectFieldStraight(NeighborUnitTest unitTest, NeighborUnitTest scaredUnitTest); // 0x00324E24
    // (both entries call the body of AcInsectFieldBase with the VTT argument)
    virtual ~AcInsectFieldStraight(); // 0x00324E94 slot 0x00
    // 0x00324E7C slot 0x04 (deleting dtor)
    // the direction without a player near: its rotation turned by m_HeadingOffset and the blocked frames, or with
    // a random wobble when not blocked
    virtual s16 GetWanderAngle(); // 0x0032496C slot 0xE0

    // the direction away from the players within radius, turned by the blocked frames (false: none is near)
    bool GetAwayAngle(math::Angle16* angle, f32 radius); // 0x003246D0
    // SetStraightTarget away from the threat
    bool SetEscapeTarget(f32 minDistance, f32 distance); // 0x003249FC
    // the target becomes the point distance ahead (GetAwayAngle or GetWanderAngle) as far as the line is free, at
    // least minDistance (else it counts as blocked); true: it was blocked for m_BlockedFrameLimit frames (the angle
    // argument is not used)
    bool SetStraightTarget(s16 angle, f32 minDistance, f32 distance); // 0x00324A30

    NeighborUnitTest m_UnitTest;        // 0x1D0
    NeighborUnitTest m_ScaredUnitTest;  // 0x1D4
    f32 m_TurnTime;                     // 0x1D8 in seconds: the blocked frames turn it by six full turns in this time
    s32 m_BlockedFrames;                // 0x1DC
    s32 m_BlockedFrameLimit;            // 0x1E0
    math::Angle16 m_Heading;            // 0x1E4 the direction of the last target
    s16 m_HeadingOffset;                // 0x1E6 0, a quarter, half or three quarters of a turn (random per target)
    f32 m_Distance;                     // 0x1E8 to the target
    u16 m_Wobble;                       // 0x1EC the random turn of GetWanderAngle (grows by a degree per blocked frame)
    u8 m_IsTargetSet;                   // 0x1EE SetStraightTarget does nothing while it is set (the modules clear it)

private:
    // a blocked frame (true: m_BlockedFrameLimit is reached)
    DECOMP_ALWAYS_INLINE bool CountBlockedFrame();
};
ASSERT_OFFSET(AcInsectFieldStraight, m_UnitTest, 0x1D0);
ASSERT_OFFSET(AcInsectFieldStraight, m_Heading, 0x1E4);
ASSERT_OFFSET(AcInsectFieldStraight, m_Wobble, 0x1EC);
ASSERT_OFFSET(AcInsectFieldStraight, m_IsTargetSet, 0x1EE);
