#include "Ac/dAcPlayer_ActionPosition.h"
#include "Player/dPlayerAnnouncement.h"
#include "field/dFdInfo.h"
#include "Other/dActor.h"
#include "stage/stage_Extern.h"
#include "Human/human_Extern.h"
#include "Other/dToolBankExtern.h"
#include "ssys/ma/ma_Math.h"
#include "nn/math/math_Api.h"
#include "sead/seadMathCalcCommon.h"
#include "Bs/dBsNpcMgrExtern.h"

// 0x0075AA70 (name is ours)
void PlayerAction::CompactXZ::GetPosition(nn::math::VEC3* out, const CompactXZ* xz)
{
    out->x = static_cast<f32>(xz->x) * 0.25f;
    out->y = 0.0f;
    out->z = static_cast<f32>(xz->z) * 0.25f;
    out->y = FdInfo::GetHeight(*out, FIELD_NAME_CURRENT);
}

// 0x0075AACC (name is ours)
void PlayerAction::CompactXZ::GetPositionOnUnit(nn::math::VEC3* out, const CompactXZ* xz)
{
    out->x = static_cast<f32>(xz->x) * 0.25f;
    out->y = 0.0f;
    out->z = static_cast<f32>(xz->z) * 0.25f;
    out->y = FdInfo::GetUnitOrBgHeight(*out, FIELD_NAME_CURRENT);
}

// 0x005D4FD4 (name is ours)
void CalcThrowSpeed(nn::math::VEC3* out, const nn::math::VEC3* from, const nn::math::VEC3* to, u32 frames, f32 gravity)
{
    CalcMoveSpeed(out, from, to, frames);
    f32 speed = 0.0f;
    f32 fall = 0.0f;
    for (u32 i = 0; i < frames; i++) {
        speed += gravity;
        fall += speed;
    }
    out->y = (to->y - fall - from->y) / static_cast<f32>(frames);
}

// 0x005D4E20 (name is ours)
void AddRotatedOffset(nn::math::VEC3* out, const nn::math::VEC3* from, math::Angle16 rotateY,
                      const nn::math::VEC3* offset)
{
    nn::math::MTX34 mtx(1.0f, 0.0f, 0.0f, from->x, 0.0f, 1.0f, 0.0f, from->y, 0.0f, 0.0f, 1.0f, from->z);
    ssys::ma::RotateY(&mtx, rotateY);
    nn::math::VEC3 result;
    sead::Vector3CalcCtr<f32>::mul(result, mtx, *offset);
    if (out != NULL) {
        *out = result;
    }
}

// 0x005D4EC4 (name is ours)
void CalcPositionAtAngle(nn::math::VEC3_* out, const nn::math::VEC3_* from, math::Angle16 angle, f32 distance)
{
    if (out == NULL) {
        return;
    }
    out->x = from->x + distance * nn::math::SinIdx(angle.value);
    out->y = from->y;
    out->z = from->z + distance * nn::math::CosIdx(angle.value);
}

// 0x005D4F1C (name is ours)
void CalcPositionTowards(nn::math::VEC3_* out, const nn::math::VEC3_* from, const nn::math::VEC3_* to, f32 distance)
{
    nn::math::VEC3 direction;
    direction.x = to->x - from->x;
    direction.y = 0.0f;
    direction.z = to->z - from->z;
    if (ssys::ma::Normalize(&direction)) {
        direction.x *= distance;
        direction.y *= distance;
        direction.z *= distance;
    }
    out->x = from->x + direction.x;
    out->y = from->y + direction.y;
    out->z = from->z + direction.z;
    out->y = to->y;
}

// 0x005D505C (name is ours)
f32 CalcClampedRatio(f32 value, f32 from, f32 to)
{
    if (from == to) {
        return 1.0f;
    }
    if (to > from) {
        if (value <= from) {
            return 0.0f;
        }
        if (value >= to) {
            return 1.0f;
        }
    } else {
        if (value >= from) {
            return 0.0f;
        }
        if (value <= to) {
            return 1.0f;
        }
    }
    return (value - from) / (to - from);
}

// 0x005D50D8 (name is ours)
f32 CalcThrowSpeedY(f32 from, f32 to, f32 gravity, u32 frames)
{
    f32 speed = 0.0f;
    f32 fall = 0.0f;
    for (u32 i = 0; i < frames; i++) {
        speed += gravity;
        fall += speed;
    }
    return (to - fall - from) / static_cast<f32>(frames);
}

// 0x005D5138 (name is ours)
void CalcMoveSpeed(nn::math::VEC3* out, const nn::math::VEC3* from, const nn::math::VEC3* to, u32 frames)
{
    if (frames == 0) {
        *out = VEC3_ZERO;
        return;
    }
    const f32 count = static_cast<f32>(frames);
    out->x = (to->x - from->x) / count;
    out->y = 0.0f;
    out->z = (to->z - from->z) / count;
}

// 0x005D4C50 (name is ours)
void AcPlayer::ActionFixed::Set(f32 value)
{
    m_Value = static_cast<s32>(value > 0.0f ? value * 4096.0f + 0.5f : value * 4096.0f - 0.5f);
}

// 0x005D4C88 | libgarden [tier A]
// 0x005D4CCC (copy)
void AcPlayer::ActionPosition::Set(const nn::math::VEC3& position)
{
    x = static_cast<s16>(position.x * 4.0f);
    z = static_cast<s16>(position.z * 4.0f);
}

// 0x005D4D10 (name is ours)
PlayerAnnouncement::PlayerAnnouncement(u8 file, u8 message1, u16 anim1, u8 isLoop1, const SvFgName* item, u8 message2,
                                       u16 anim2, u8 isLoop2, u8 extraFrames, u8 isTurnToCamera, u8 cameraState,
                                       u8 waitFrames)
    : file(0), isSecondStarted(0), waitFrames(0), extraFrames(0)
{
    // (first as the default constructor)
    memcpy(&this->item, &SvFgName::s_Empty, sizeof(this->item));
    this->isTurnToCamera = 0;
    this->cameraState = 0;
    isAnimDone = 0;

    this->file = file;
    lines[0].message = message1;
    lines[0].anim = anim1;
    lines[0].isLoop = isLoop1;
    lines[1].message = message2;
    lines[1].anim = anim2;
    lines[1].isLoop = isLoop2;
    isSecondStarted = 0;
    memcpy(&this->item, item, sizeof(this->item));
    this->isTurnToCamera = isTurnToCamera;
    this->cameraState = cameraState;
    isAnimDone = 0;
    this->extraFrames = extraFrames;
    this->waitFrames = waitFrames;
}

// 0x005D4C4C
void Func5D4C4C()
{
    // empty (in the original too)
}
