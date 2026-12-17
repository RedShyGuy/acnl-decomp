// the interpolation helpers of the cameras (names are ours)
#include "Camera/camera_Extern.h"

namespace {
DECOMP_ALWAYS_INLINE f32 ClampRatio(f32 ratio)
{
    if (ratio > 1.0f) {
        return 1.0f;
    }
    return ratio;
}

DECOMP_ALWAYS_INLINE u16 LerpRotation(u16 a, u16 b, f32 t)
{
    const s16 from = static_cast<s16>(a);
    const s16 difference = static_cast<s16>(b - from);
    return static_cast<s16>(from + static_cast<s16>(static_cast<s32>(static_cast<f32>(difference) * t)));
}
} // namespace

// 0x00166C0C (name is ours)
void LerpCameraSetting(const CameraBase::Setting* a, const CameraBase::Setting* b, CameraBase::Setting* out, f32 t)
{
    if (t == 1.0f) {
        *out = *b;
        return;
    }
    if (t == 0.0f) {
        *out = *a;
        return;
    }
    out->offset.x = a->offset.x + (b->offset.x - a->offset.x) * t;
    out->offset.y = a->offset.y + (b->offset.y - a->offset.y) * t;
    out->offset.z = a->offset.z + (b->offset.z - a->offset.z) * t;
    out->distance = a->distance + (b->distance - a->distance) * t;
    out->rotation[0] = LerpRotation(a->rotation[0], b->rotation[0], t);
    out->rotation[1] = LerpRotation(a->rotation[1], b->rotation[1], t);
}

// 0x00176364 (name is ours)
f32 GetEasedRatio(f32 time, f32 start, f32 end, f32 accel, f32 decel)
{
    if (time <= start) {
        return 0.0f;
    }
    if (time >= end) {
        return 1.0f;
    }
    const f32 length = end - start;
    const f32 elapsed = time - start;
    if (accel + decel > length) {
        return 1.0f;
    }
    // the speed of the constant part (the ramps cover half of their length)
    const f32 speed = 1.0f / (length * 2.0f - accel - decel);
    f32 ratio = 0.0f;
    if (accel != 0.0f) {
        if (elapsed <= accel) {
            return ClampRatio(speed * elapsed * elapsed / accel);
        }
        ratio = speed * accel;
    }
    if (elapsed <= length - decel) {
        return ClampRatio(ratio + speed * 2.0f * (elapsed - accel));
    }
    ratio += speed * 2.0f * (length - accel - decel);
    if (decel != 0.0f) {
        ratio += speed * decel;
        if (length > elapsed) {
            const f32 rest = length - elapsed;
            ratio -= speed * rest * rest / decel;
        }
    }
    return ClampRatio(ratio);
}
