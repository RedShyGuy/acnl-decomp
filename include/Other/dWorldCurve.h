#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"

// The curve of the world of the stages that roll away from the camera (functions of the game; names are ours, only
// the declarations g3d uses): the position on the curve and the angle the ground tilts there.
math::Angle16 GetWorldCurvePosition(nn::math::VEC3* curvedPosition, const nn::math::VEC3& position); // 0x0052E4A4
// the same relative to the current camera
// the matrix of position on the curve of the world (GetWorldCurvePosition, not from the camera), turned by rotateY
// (name is ours)
void MakeWorldCurveMatrixNoCamera(nn::math::MTX34* out, const nn::math::VEC3* position,
                                  math::Angle16 rotateY); // 0x0052E4FC
// the same turned by rotate (the tilt of the ground about x, then y and x of rotate; z is not used; name is ours)
void MakeWorldCurveMatrixNoCamera(nn::math::MTX34* out, const nn::math::VEC3* position,
                                  const math::Angle16Vec3* rotate); // 0x0052E594
// the matrix of position on the curve of the world from the camera, turned by rotateY (name is ours)
void MakeWorldCurveMatrix(nn::math::MTX34* out, const nn::math::VEC3* position, math::Angle16 rotateY); // 0x0052E940
// the matrix of position on the curve of the world from the camera, turned by rotate (y, x, z; name is ours)
void MakeWorldCurveMatrix(nn::math::MTX34* out, const nn::math::VEC3* position,
                          const math::Angle16Vec3* rotate); // 0x0052E228
math::Angle16 GetWorldCurvePositionFromCamera(nn::math::VEC3* curvedPosition, const nn::math::VEC3& position); // 0x0052E898
// the position on the curve of the world on stages that have it (stage::HasWorldCurve), else the position itself
void Func52EA98(nn::math::VEC3* out, const nn::math::VEC3* position); // 0x0052EA98

// the parameters of the curve: a function-local static of GetInstance, set elsewhere (class and member names are ours,
// after their use in BsWeatherSnow: a point at depth z lies turned by z * m_DegreesPerUnit degrees on a circle of
// radius m_Radius + y)
class WorldCurve
{
public:
    static WorldCurve* GetInstance(); // 0x0060D09C
    static f32 GetRadius(); // 0x0075E2FC
    static f32 GetDegreesPerUnit(); // 0x0075E504

    f32 m_Radius;          // 0x00
    f32 m_DegreesPerUnit;  // 0x04
    u8 m_Unknown8[0x1C];   // 0x08
};
ASSERT_SIZE(WorldCurve, 0x24);
