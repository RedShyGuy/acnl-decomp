#pragma once

#include "decomp.h"
#include "Other/dICameraUpdater.h"
#include "nn/math/math_Vector3.h"

class Actor;

// The camera of the boat demos (Kapp'n's boat, SeaDemoCtrl; also ModuleEventDemo). It follows an actor (m_pTarget, the
// boat) by easing its position towards the actor (m_Rate), keeps its own height (m_Y) and gives the placement of a
// setting of the camera table (m_SettingIndex) at its position plus a shake offset that dies away. It works in six
// states (s_States, begin/update; 6: none). All member and function names are ours.
// RTTI 13SeaDemoCamera @ 0x008CBAA4
// vtable 0x008EF774 (vptr 0x008EF77C), offset_to_top 0, 1 entries
class SeaDemoCamera : public ::ICameraUpdater
{
public:
    // the states (names after what they do)
    enum State
    {
        STATE_FOLLOW_AHEAD = 0,    // follows a point 80 in front of the actor
        STATE_FOLLOW = 1,          // follows the actor
        STATE_FOLLOW_AHEAD_SLOW = 2, // STATE_FOLLOW_AHEAD, slowing down after m_Counter frames
        STATE_FIXED = 3,           // stays at m_FixedPosition (setting 62)
        STATE_FOLLOW_LIMITED = 4,  // follows the actor, z at most 2900
        STATE_FOLLOW_LIMITED_SLOW = 5, // STATE_FOLLOW_LIMITED, slowing down
        STATE_NUM = 6,
    };

    struct StateFuncs
    {
        void (SeaDemoCamera::*begin)();
        void (SeaDemoCamera::*update)(CameraGame::Placement* placement);
    };

    // (inline in the constructor of the owner)
    SeaDemoCamera()
        : m_Y(0.0f), m_State(STATE_NUM), m_Unknown30(0), m_Counter(0), m_Rate(0.0f), m_IsLowered(false),
          m_pTarget(NULL), m_SettingIndex(56)
    {
    }

    // (a nop that falls into the body 0x002445CC, which ModuleEventDemo calls)
    void Update(CameraGame::Placement* placement) override; // 0x002445C8 slot 0x00

    void ChangeState(s32 state); // 0x00244584
    // the actor, the setting, the shake offset and the first state
    void Initialize(Actor* target, u8 setting, const nn::math::VEC3* offset, s32 state); // 0x00244B5C
    // the actor, setting 56 or 57 and an offset in z of g_Unknown9535E4 or g_Unknown9535E8; STATE_FOLLOW_AHEAD
    void InitializeSide(Actor* target, bool isSecond); // 0x00244BCC

    void BeginStateFollowAhead(); // 0x00244610
    void BeginStateFollow(); // 0x002446C8
    void BeginStateFollowAheadSlow(); // 0x002446CC
    void BeginStateFixed(); // 0x00244968
    void BeginStateFollowLimited(); // 0x00244908
    void BeginStateFollowLimitedSlow(); // 0x00244B40
    void UpdateStateFollowAhead(CameraGame::Placement* placement); // 0x002446D0
    void UpdateStateFollow(CameraGame::Placement* placement); // 0x0024480C
    void UpdateStateFollowAheadSlow(CameraGame::Placement* placement); // 0x00244938
    void UpdateStateFixed(CameraGame::Placement* placement); // 0x00244A90
    void UpdateStateFollowLimited(CameraGame::Placement* placement); // 0x00244974
    void UpdateStateFollowLimitedSlow(CameraGame::Placement* placement); // 0x00244B44

    static StateFuncs s_States[STATE_NUM];

    nn::math::VEC3 m_Position;      // 0x04
    nn::math::VEC3 m_Offset;        // 0x10 the shake (dies away every frame)
    nn::math::VEC3 m_FixedPosition; // 0x1C (STATE_FIXED; y is m_Y)
    f32 m_Y;                        // 0x28 the height of the camera
    s32 m_State;                    // 0x2C
    s32 m_Unknown30;                // 0x30 (only cleared)
    s32 m_Counter;                  // 0x34 (STATE_FOLLOW_AHEAD_SLOW)
    f32 m_Rate;                     // 0x38 the part of the way to the target per frame
    bool m_IsLowered;               // 0x3C 16 lower (random matching or NetGameMgr::m_IsConnectRandomMatch)
    Actor* m_pTarget;               // 0x40
    u8 m_SettingIndex;              // 0x44
};
ASSERT_OFFSET(SeaDemoCamera, m_Y, 0x28);
ASSERT_OFFSET(SeaDemoCamera, m_pTarget, 0x40);
ASSERT_SIZE(SeaDemoCamera, 0x48);

// (game globals, meaning unknown) the offsets in z of SeaDemoCamera::InitializeSide
extern f32 g_Unknown9535E4;
extern f32 g_Unknown9535E8;
