#pragma once

#include "decomp.h"
#include "Other/dICameraUpdater.h"
#include "Sv/dSvCommon.h"
#include "time/time_Extern.h"
#include "nn/math/math_Vector3.h"

extern const nn::math::VEC3 VEC3_ZERO;

// A camera of AcNpcSpRollan (a member at +0x2528): it shows setting 9 above the player and shakes after a series of
// pushes (s_Impulses) on a spring. AcNpcSpRollan sets m_pUpdate to Shake; the camera does nothing without it. All names
// except the class are ours.
// RTTI 16RollanDemoCamera @ 0x008CC398
// vtable 0x008F2D14 (vptr 0x008F2D1C), offset_to_top 0, 1 entries
class RollanDemoCamera : public ::ICameraUpdater
{
public:
    // a push of the shake: the velocity in x and y and the frames until the next one
    struct Impulse
    {
        f32 x;
        f32 y;
        s32 frames;
    };

    // (inline in the constructor of AcNpcSpRollan)
    RollanDemoCamera()
        : m_pUpdate(NULL), m_Offset(VEC3_ZERO), m_Velocity(VEC3_ZERO), m_Timer(0), m_Index(0), m_IsShaking(false),
          m_IsDone(false)
    {
        time::SvTimeClear(&m_Time);
    }

    void Update(CameraGame::Placement* placement) override; // 0x002BC864 slot 0x00

    // (m_pUpdate) the placement above the player, moved by the spring of the shake
    void Shake(CameraGame::Placement* placement); // 0x002BC6B8

    static const Impulse s_Impulses[6];

    void (RollanDemoCamera::*m_pUpdate)(CameraGame::Placement* placement); // 0x04
    nn::math::VEC3 m_Offset;        // 0x0C
    nn::math::VEC3 m_Velocity;      // 0x18
    s16 m_Timer;                    // 0x24
    s16 m_Index;                    // 0x26 the next push
    bool m_IsShaking;               // 0x28
    bool m_IsDone;                  // 0x29 all pushes are done
    u8 _pad2A[2];
    SvTime m_Time;                  // 0x2C
};
ASSERT_OFFSET(RollanDemoCamera, m_Timer, 0x24);
ASSERT_OFFSET(RollanDemoCamera, m_Time, 0x2C);
ASSERT_SIZE(RollanDemoCamera, 0x34);
