#pragma once

#include "decomp.h"
#include "Camera/dCameraBase.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"

// Game functions that the game camera calls and that are not decompiled yet (names after the address where the
// meaning is unknown, else ours).

namespace math {
// the angle about y of the direction from from to to (Atan2 of the differences in x and z)
Angle16 GetAngleY(const nn::math::VEC3* from, const nn::math::VEC3* to); // 0x00566534
// moves value towards target by the distance * scale (at most maxStep, at least minStep per component); the distance
// that is left
f32 ChaseScale(nn::math::VEC3* value, const nn::math::VEC3* target, f32 scale, f32 maxStep, f32 minStep); // 0x00566150
} // namespace math

// the eased ratio of a transition at time: start delays it, it takes frames, accelerates over accel and decelerates
// over decel frames
f32 Func176364(f32 time, f32 start, f32 frames, f32 accel, f32 decel); // 0x00176364
// the ratio 0..1 of a fade over 10 frames (0 at frame 0, 1 from frame 10 on)
f32 GetFadeRatio(u8 frame); // 0x004DE1CC
// out = a + (b - a) * t (the rotations by the 16-bit difference)
void LerpCameraSetting(const CameraBase::Setting* a, const CameraBase::Setting* b, CameraBase::Setting* out, f32 t); // 0x00166C0C

// (player helpers of the game; meaning unknown)
bool Func5C2B6C(u32 player); // 0x005C2B6C the action of the player is 47
bool Func5C389C(); // 0x005C389C the action of the own player is 193
const nn::math::VEC3* Func5C2944(u32 player, bool flag); // 0x005C2944

// (game flags, meaning unknown; read by the constructor of the game camera on the stages Dream and Village: the camera
// starts with setting 74 or 76 above the player and moves to 73 or 75)
extern u8 g_Unknown94EDD0;
extern u8 g_Unknown94EDD1;

// the room of a field (the table 0x00953752)
u8 Func6FBC1C(u32 fieldName); // 0x006FBC1C
// (returns 0)
f32 Func6FB64C(); // 0x006FB64C
// the rectangle of the current field for the camera on stages that are neither houses nor galleries
void Func285114(f32* minX, f32* minZ, f32* maxX, f32* maxZ); // 0x00285114
// the NPC with the next id from *id on (the id of the NPC is written back)
AcNpc* Func7670B8(BsNpcMgr* mgr, u32* id); // 0x007670B8
