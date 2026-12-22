#include "Ac/dAcObjectBase.h"
#include "Ac/dAcFishCommon.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "g3d/dSkeletalModel.h"
#include "math/dAngle16.h"
#include "nn/math/math_ARMv6.h"
#include "nn/math/math_MTX34.h"
#include "nw/gfx/gfx_CalculatedTransform.h"
#include "nw/gfx/gfx_SkeletalModel.h"
#include "nw/gfx/gfx_Skeleton.h"
#include "Object/dObjectResource.h"
#include "ssys/ma/ma_Math.h"
#include <math.h>

// 0x001E922C (name is ours)
// value turned towards target by step (or less, reaching the target); returns the turn made
s16 TurnAngleStep(s16* value, s16 target, s16 step)
{
    if (*value == target) {
        step = 0;
    }
    if (step != 0) {
        const s16 current = *value;
        if (static_cast<s16>(current - target) > 0) {
            step = -step;
        }
        *value = current + step;
        if (static_cast<s16>(current + step - target) * step >= 0) {
            *value = target;
            step = target - current;
        }
    }
    return step;
}

namespace {

inline s16 Abs(s16 value)
{
    return value < 0 ? -value : value;
}

// the bend at most this far round from the target is straightened (Angle16, 45 degrees)
const s32 BEND_ANGLE_DISTANCE = 0x2000;
const f32 BEND_SCALE_MIN = 0.35f;

} // namespace

// 0x001E96A0 (name is ours)
AcFishCommon::AcFishCommon()
{
    m_FishId = 0;
    m_IsTurnDone = false;
    m_TurnBend = 0;
    m_TurnBend2 = 0;
}

// 0x0057C650 slot 0x00
// 0x001E96DC slot 0x04 (deleting dtor)
AcFishCommon::~AcFishCommon()
{
    // (only the bases are destroyed)
}

// 0x00712548 slot 0x44 (name is ours)
SvFgName AcFishCommon::GetItem() const
{
    return Func616DB8(m_FishId, m_ItemUnique);
}

// 0x001E928C slot 0x58
void AcFishCommon::Setup()
{
    m_FishId = static_cast<u8>(GetArg());
    SetupFish();
}

// 0x001E92B0 slot 0x5C
void AcFishCommon::Cleanup()
{
    CleanupFish();
}

// 0x00712554 slot 0x68
const char* AcFishCommon::GetModelPath() const
{
    return g_FishParams[m_FishId].modelPath;
}

// 0x001E92BC (name is ours)
bool AcFishCommon::PlaceNone2(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8)
{
    position->x = 0.0f;
    position->y = 0.0f;
    position->z = 0.0f;
    rotation->x.value = 0;
    rotation->y.value = 0;
    rotation->z.value = 0;
    return true;
}

// 0x001E92E8 (name is ours)
bool AcFishCommon::PlaceNone(nn::math::VEC3* position, math::Angle16Vec3* rotation, u8, bool)
{
    position->x = 0.0f;
    position->y = 0.0f;
    position->z = 0.0f;
    rotation->x.value = 0;
    rotation->y.value = 0;
    rotation->z.value = 0;
    return true;
}

// 0x001E9314 (name is ours)
s16 AcFishCommon::CalcTurnAngle(f32 radius, f32 distance)
{
    // half of the turn: the angle of the half chord
    const f32 halfDistance = distance * 0.5f;
    const math::Angle16 half = math::Angle16::Atan2(halfDistance, sqrtf(radius * radius - halfDistance * halfDistance));
    return static_cast<s16>(half.value << 1);
}

// 0x00712744 (name is ours)
s16 AcFishCommon::GetTargetAngle() const
{
    return math::Angle16::Atan2(m_TargetPosition.x - m_Position.x, m_TargetPosition.z - m_Position.z).value;
}

// 0x001E9340 slot 0x8C (name is ours)
void AcFishCommon::TurnToTarget(f32 radius, s16 maxBend)
{
    const s16 turn = CalcTurnAngle(radius, m_Speed);
    const s16 target = GetTargetAngle();
    const s16 turned = TurnAngleStep(reinterpret_cast<s16*>(&m_PrevRotation.y.value), target, turn);
    if (Abs(turned) != turn) {
        // the target is reached: straighten with what is left of the step
        ssys::ma::ChaseAngle(&m_TurnBend, 0, turn - Abs(turned));
        m_IsTurnDone = true;
        return;
    }
    const s32 distance = ssys::ma::GetAngleDistance(target, m_PrevRotation.y.value);
    if (distance > BEND_ANGLE_DISTANCE) {
        f32 scale = 1.0f - distance * (1.0f / BEND_ANGLE_DISTANCE);
        if (scale < BEND_SCALE_MIN) {
            scale = BEND_SCALE_MIN;
        } else if (scale > 1.0f) {
            scale = 1.0f;
        }
        m_TurnBend = static_cast<s16>(static_cast<f32>(m_TurnBend) - static_cast<f32>(turned) * scale);
    } else {
        ssys::ma::ChaseAngle(&m_TurnBend, 0, turn - Abs(turned));
    }
    if (!ClampAngle(&m_TurnBend, maxBend)) {
        ClampAngle(&m_TurnBend2, maxBend);
    }
}

// 0x001E94F8 (name is ours)
void AcFishCommon::GetBoneMatrix(nn::math::MTX34* matrix, s32 bone)
{
    g3d::SkeletalModel* model = static_cast<g3d::SkeletalModel*>(static_cast<ObjectResource*>(this)->GetModel());
    *matrix = model->GetSkeletalModel()->GetSkeleton()->GetLocalTransforms()->begin()[bone].m_TransformMatrix;
}

// 0x001E9580 (name is ours)
void AcFishCommon::SetBoneMatrix(const nn::math::MTX34* matrix, s32 bone)
{
    g3d::SkeletalModel* model = static_cast<g3d::SkeletalModel*>(static_cast<ObjectResource*>(this)->GetModel());
    nw::gfx::CalculatedTransform* transform = model->GetSkeletalModel()->GetSkeleton()->GetLocalTransforms()->begin() + bone;
    nn::math::ARMv6::MTX34CopyAsm(&transform->m_TransformMatrix, matrix);
    transform->m_Flags = nw::gfx::CalculatedTransform::FLAG_DEFAULT;
}

// 0x001E95DC slot 0x90 (name is ours)
void AcFishCommon::StraightenBend(f32 radius)
{
    const s16 turn = CalcTurnAngle(radius, m_Speed);
    const s16 turned = TurnAngleStep(&m_TurnBend, 0, turn);
    ssys::ma::ChaseAngle(&m_TurnBend2, 0, turn - Abs(turned));
}

// 0x001E9678 (name is ours)
u8 AcFishCommon::GetShadowSize(u8 id)
{
    if (id >= item::FISH_ID_NUM) {
        return FISH_SHADOW_MEDIUM;
    }
    return g_FishParams[id].shadowSize;
}
