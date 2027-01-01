#include "Npc/dNpcMove.h"
#include "ssys/ma/dVec3.h"
#include "Ac/dAcNpc.h"
#include "math/dAngle16.h"
#include "field/dFdInfo.h"
#include "nn/math/math_Api.h"
#include "ssys/ma/ma_Math.h"
#include <math.h>
#include <string.h>

namespace {
// |value| is at most FLT_EPSILON (the bits of the float compared)
inline bool IsNearZero(f32 value)
{
    const f32 a = std::fabs(value);
    s32 bits;
    std::memcpy(&bits, &a, sizeof(bits));
    return bits <= 0x34000000;
}
// the fastest fall per frame
const f32 MAX_FALL_SPEED = -4.0f;
// the fall speed grows by this per frame
const f32 GRAVITY = -0.5f;
} // namespace

// 0x0060F3EC (name is ours)
u16 NpcMove::ChaseAngle(math::Angle16* angle, s16 target, s16 step, u8 direction)
{
    const u16 old = angle->value;
    if (step != 0) {
        const s16 current = static_cast<s16>(angle->value);
        const s16 diff = static_cast<s16>(target - current);
        if (step < diff && direction == 2) {
            s32 value = current;
            ssys::ma::ChaseDivide(&value, target - 0x10000, 8, step * 4, step >> 1);
            angle->value = static_cast<u16>(value);
        } else if (step > diff && direction == 1) {
            s32 value = current;
            ssys::ma::ChaseDivide(&value, target + 0x10000, 8, step * 4, step >> 1);
            angle->value = static_cast<u16>(value);
        } else {
            s16 value = current;
            ssys::ma::ChaseDivide(&value, target, 8, static_cast<s16>(step * 4), static_cast<s16>(step >> 1));
            angle->value = static_cast<u16>(value);
        }
    }
    return static_cast<u16>(angle->value - old);
}

// 0x0060F4D4 (name is ours)
void NpcMove::UpdateTargetAngle(AcNpc* npc)
{
    const f32 dx = m_Target.x - npc->m_Position.x;
    const f32 dz = m_Target.z - npc->m_Position.z;
    if (!IsNearZero(dx) || !IsNearZero(dz)) {
        m_TargetAngle = static_cast<s16>(math::Angle16::Atan2(dx, dz).value);
    }
}

// 0x0060F524 (name is ours)
void NpcMove::Reset()
{
    m_Param = PARAM_STOP;
    m_Target = VEC3_ZERO;
    m_TurnDirection = 0;
    m_ArriveDistance = 0.0f;
    m_IsKeepSpeed = false;
}

// 0x0060F574 (name is ours)
void NpcMove::Update(bool isFalling)
{
    Move(m_pNpc, isFalling);
}

// 0x0060F580 (name is ours)
void NpcMove::Move(AcNpc* npc, bool isFalling)
{
    f32 fall = 0.0f;
    if (isFalling) {
        fall = npc->m_Velocity.y + GRAVITY;
        if (!(fall >= MAX_FALL_SPEED)) {
            fall = MAX_FALL_SPEED;
        }
    }
    ssys::ma::Vec3* velocity = &npc->m_Velocity;
    if (m_Param.speed == 0.0f) {
        npc->m_Speed = 0.0f;
        velocity->x = 0.0f;
        velocity->y = fall;
        velocity->z = 0.0f;
    } else {
        const f32 dx = m_Target.x - npc->m_Position.x;
        const f32 dz = m_Target.z - npc->m_Position.z;
        if (IsNearZero(dx) && IsNearZero(dz)) {
            ssys::ma::Chase(&npc->m_Speed, 0.0f, m_Param.accel);
            velocity->x = 0.0f;
            velocity->y = fall;
            velocity->z = 0.0f;
        } else {
            const u16 angle = math::Angle16::Atan2(dx, dz).value;
            f32 speed = m_Param.speed;
            if (!m_IsKeepSpeed) {
                // slower while the NPC looks away from the target
                speed *= 0.5f + nn::math::CosIdx(static_cast<u16>(angle - npc->m_Rotation.y.value)) * 0.5f;
            }
            f32 accel = m_Param.accel;
            if (speed < 0.0f) {
                speed = 0.0f;
            }
            const ssys::ma::Vec3 diff(npc->m_Position.x - m_Target.x, npc->m_Position.y - m_Target.y,
                                      npc->m_Position.z - m_Target.z);
            const f32 distance = std::sqrt(diff.x * diff.x + diff.z * diff.z);
            const f32 slowSpeed = m_Param.speed * 0.25f;
            if (!m_IsNoSlowDown && FdInfo::UNIT_WORLD_SIZE_XF * 0.25f > distance && speed > slowSpeed) {
                // slowing down near the target
                speed = slowSpeed;
                accel = (npc->m_Speed - slowSpeed) * 0.05f;
            }
            m_IsNoSlowDown = false;
            ssys::ma::Chase(&npc->m_Speed, speed, accel);
            const f32 current = npc->m_Speed;
            velocity->x = nn::math::SinIdx(angle) * current;
            velocity->y = fall;
            velocity->z = nn::math::CosIdx(angle) * current;
            if (distance < current) {
                // at the target
                npc->m_Position.x = m_Target.x;
                npc->m_Position.y += velocity->y;
                npc->m_Position.z = m_Target.z;
                return;
            }
        }
    }
    npc->m_Position.x += velocity->x;
    npc->m_Position.y += fall;
    npc->m_Position.z += velocity->z;
}

// 0x0075E8E4 (name is ours)
bool NpcMove::IsArrived(AcNpc* npc) const
{
    const ssys::ma::Vec3 diff(m_Target.x - npc->m_Position.x, m_Target.y - 0.0f, m_Target.z - npc->m_Position.z);
    const f32 distance = std::sqrt(diff.x * diff.x + diff.z * diff.z);
    f32 limit = m_ArriveDistance;
    if (npc->m_Speed > 0.0f) {
        limit = npc->m_Speed + limit;
    }
    return distance < limit;
}
