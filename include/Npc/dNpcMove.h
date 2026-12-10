#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"
#include "stage/stage_Extern.h"

class AcNpc;

// The movement of a NPC towards a target in the field: the speed and its change per frame, the angle to the target
// (class name after the RTTI; it is the base of NpcAction, all other names are ours).
// RTTI 7NpcMove @ 0x008CD3CC
class NpcMove
{
public:
    // the speed of a movement and its change per frame
    struct Param
    {
        f32 speed; // 0x0
        f32 accel; // 0x4
    };

    // (inline, in the constructor of NpcAction)
    NpcMove()
        : m_Target(VEC3_ZERO), m_TurnDirection(0), m_Param(PARAM_STOP), m_ArriveDistance(0.0f), m_TargetAngle(0),
          m_TurnStep(0), m_TurnDelta(0), m_IsKeepSpeed(false), m_IsNoSlowDown(false), m_pNpc(NULL), m_pUnknown2C(NULL)
    {
    }
    virtual ~NpcMove() {}

    // the angle chases target by at most step (direction 1/2: the long way round when the short one is the other way)
    static u16 ChaseAngle(math::Angle16* angle, s16 target, s16 step, u8 direction); // 0x0060F3EC
    // the angle from the NPC to the target (unchanged when the NPC is at the target)
    void UpdateTargetAngle(AcNpc* npc); // 0x0060F4D4
    // no movement
    void Reset(); // 0x0060F524
    // the NPC moves towards the target in this frame (isFalling: it also falls)
    void Update(bool isFalling); // 0x0060F574
    void Move(AcNpc* npc, bool isFalling); // 0x0060F580
    // the NPC is at the target (an inline function of the original; its copy lies in the shared code)
    DECOMP_NOINLINE bool IsArrived(AcNpc* npc) const; // 0x0075E8E4

    // the parameters of the movements (rodata of the file of NpcAction, read by the game)
    static const Param PARAM_STOP;
    // (meaning unknown until their users are written)
    static const Param PARAM_UNKNOWN_CC;
    static const Param PARAM_UNKNOWN_D4;
    static const Param PARAM_UNKNOWN_DC;
    static const Param PARAM_UNKNOWN_E4;

    nn::math::VEC3 m_Target;  // 0x04
    u8 m_TurnDirection;       // 0x10 ChaseAngle: 1/2 the long way round
    Param m_Param;            // 0x14
    f32 m_ArriveDistance;     // 0x1C the NPC has arrived when it is this close (plus its speed)
    s16 m_TargetAngle;        // 0x20
    s16 m_TurnStep;           // 0x22 the turn per frame (ChaseAngle)
    s16 m_TurnDelta;          // 0x24 the turn of the last frame
    bool m_IsKeepSpeed;       // 0x26 the speed does not drop when the NPC looks away from the target
    bool m_IsNoSlowDown;      // 0x27 (for one frame) no slowing down near the target
    AcNpc* m_pNpc;            // 0x28
    const u8* m_pUnknown2C;   // 0x2C (an object with five movement speeds at +0x122C, see NpcAction::UpdateMoveAnim2)
};
ASSERT_SIZE(NpcMove, 0x30);
