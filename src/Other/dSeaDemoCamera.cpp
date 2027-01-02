#include "Other/dSeaDemoCamera.h"
#include "Camera/camera_Api.h"
#include "math/dAngle16.h"
#include "Other/dActor.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_Api.h"
#include "sead/seadMathCalcCommon.h"

// (game globals, defined here until their owner is written)
// 0x009535E4
f32 g_Unknown9535E4;
// 0x009535E8
f32 g_Unknown9535E8;
// (read by SeaDemoCtrl; a constant of another file, defined here so that it is not folded there)
// 0x008816A4
extern const f32 g_Unknown8816A4 = 6.0f;

// 0x00958264
SeaDemoCamera::StateFuncs SeaDemoCamera::s_States[STATE_NUM] = {
    {&SeaDemoCamera::BeginStateFollowAhead, &SeaDemoCamera::UpdateStateFollowAhead},
    {&SeaDemoCamera::BeginStateFollow, &SeaDemoCamera::UpdateStateFollow},
    {&SeaDemoCamera::BeginStateFollowAheadSlow, &SeaDemoCamera::UpdateStateFollowAheadSlow},
    {&SeaDemoCamera::BeginStateFixed, &SeaDemoCamera::UpdateStateFixed},
    {&SeaDemoCamera::BeginStateFollowLimited, &SeaDemoCamera::UpdateStateFollowLimited},
    {&SeaDemoCamera::BeginStateFollowLimitedSlow, &SeaDemoCamera::UpdateStateFollowLimitedSlow},
};

namespace {
// the distance of the point in front of the actor (STATE_FOLLOW_AHEAD) and how much lower the lowered camera is
// 0x0085FBF0
const f32 s_AheadDistance = 80.0f;
// 0x0085FBF4
const f32 s_LoweredY = -16.0f;

// the placement: the position plus the shake offset, the rest from the setting of the table
inline void OutputPlacement(const SeaDemoCamera* camera, CameraGame::Placement* placement)
{
    const CameraBase::Setting* setting = camera::GetSetting(camera->m_SettingIndex);
    placement->position = camera->m_Position;
    sead::Vector3CalcCtr<f32>::add(placement->position, placement->position, camera->m_Offset);
    placement->offset = setting->offset;
    placement->rotation[0] = setting->rotation[0];
    placement->rotation[1] = setting->rotation[1];
    placement->distance = setting->distance;
}

inline void ScaleOffset(SeaDemoCamera* camera, f32 scale)
{
    camera->m_Offset.x *= scale;
    camera->m_Offset.y *= scale;
    camera->m_Offset.z *= scale;
}

// m_Position moves by m_Rate of the way to target
inline void MoveTowards(SeaDemoCamera* camera, const nn::math::VEC3_& target)
{
    f32 rate = camera->m_Rate;
    f32 keep = 1.0f - rate;
    camera->m_Position.x = camera->m_Position.x * keep + target.x * rate;
    camera->m_Position.y = camera->m_Position.y * keep + target.y * rate;
    camera->m_Position.z = camera->m_Position.z * keep + target.z * rate;
}
} // namespace

// 0x00244584 (name is ours)
void SeaDemoCamera::ChangeState(s32 state)
{
    (this->*s_States[state].begin)();
    m_State = state;
}

// 0x002445C8 slot 0x00 (name is ours)
void SeaDemoCamera::Update(CameraGame::Placement* placement)
{
    if (m_State < STATE_NUM) {
        (this->*s_States[m_State].update)(placement);
    }
}

// 0x00244610 (name is ours)
void SeaDemoCamera::BeginStateFollowAhead()
{
    m_IsLowered = netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH ||
                  netgame::NetGameMgr::s_pInstance->m_IsConnectRandomMatch;
    m_Position = m_pTarget->m_Position;
    m_Position.x += math::SinIdx(m_pTarget->m_Rotation.y.value) * s_AheadDistance;
    m_Y = m_Position.y;
    if (m_IsLowered) {
        m_Position.y += s_LoweredY;
    }
    m_Rate = 0.05f;
}

// 0x002446C8 (name is ours)
void SeaDemoCamera::BeginStateFollow()
{
    // empty (in the original too)
}

// 0x002446CC (name is ours)
void SeaDemoCamera::BeginStateFollowAheadSlow()
{
    // empty (in the original too)
}

// 0x002446D0 (name is ours)
void SeaDemoCamera::UpdateStateFollowAhead(CameraGame::Placement* placement)
{
    bool isLowered = m_IsLowered;
    ScaleOffset(this, 0.995f);
    nn::math::VEC3_ target = m_pTarget->m_Position;
    target.x += math::SinIdx(m_pTarget->m_Rotation.y.value) * s_AheadDistance;
    MoveTowards(this, target);
    m_Position.y = m_Y;
    if (isLowered) {
        m_Position.y += s_LoweredY;
    }
    OutputPlacement(this, placement);
}

// 0x0024480C (name is ours)
void SeaDemoCamera::UpdateStateFollow(CameraGame::Placement* placement)
{
    ScaleOffset(this, 0.95f);
    MoveTowards(this, m_pTarget->m_Position);
    m_Position.y = m_Y;
    OutputPlacement(this, placement);
}

// 0x00244908 (name is ours)
void SeaDemoCamera::BeginStateFollowLimited()
{
    m_Position = m_pTarget->m_Position;
    m_Y = m_Position.y;
    m_Rate = 0.05f;
}

// 0x00244938 (name is ours)
void SeaDemoCamera::UpdateStateFollowAheadSlow(CameraGame::Placement* placement)
{
    if (m_Counter > 0) {
        m_Counter--;
    } else {
        m_Rate *= 0.95f;
    }
    UpdateStateFollowAhead(placement);
}

// 0x00244968 (name is ours)
void SeaDemoCamera::BeginStateFixed()
{
    m_SettingIndex = 62;
}

// 0x00244974 (name is ours)
void SeaDemoCamera::UpdateStateFollowLimited(CameraGame::Placement* placement)
{
    ScaleOffset(this, 0.995f);
    MoveTowards(this, m_pTarget->m_Position);
    m_Position.y = m_Y;
    if (m_Position.z > 2900.0f) {
        m_Position.z = 2900.0f;
    }
    OutputPlacement(this, placement);
}

// 0x00244A90 (name is ours)
void SeaDemoCamera::UpdateStateFixed(CameraGame::Placement* placement)
{
    ScaleOffset(this, 0.95f);
    m_Position.x = m_FixedPosition.x;
    m_Position.z = m_FixedPosition.z;
    m_Position.y = m_Y;
    OutputPlacement(this, placement);
}

// 0x00244B40 (name is ours)
void SeaDemoCamera::BeginStateFollowLimitedSlow()
{
    // empty (in the original too)
}

// 0x00244B44 (name is ours)
void SeaDemoCamera::UpdateStateFollowLimitedSlow(CameraGame::Placement* placement)
{
    m_Rate *= 0.985f;
    UpdateStateFollowLimited(placement);
}

// 0x00244B5C (name is ours)
void SeaDemoCamera::Initialize(Actor* target, u8 setting, const nn::math::VEC3* offset, s32 state)
{
    m_pTarget = target;
    m_Unknown30 = 0;
    m_Offset = *offset;
    m_SettingIndex = setting;
    (this->*s_States[state].begin)();
    m_State = state;
}

// 0x00244BCC (name is ours)
void SeaDemoCamera::InitializeSide(Actor* target, bool isSecond)
{
    m_pTarget = target;
    m_Unknown30 = 0;
    if (isSecond) {
        m_Offset.x = 0.0f;
        m_Offset.y = 0.0f;
        m_Offset.z = g_Unknown9535E8;
        m_SettingIndex = 57;
    } else {
        m_Offset.x = 0.0f;
        m_Offset.y = 0.0f;
        m_Offset.z = g_Unknown9535E4;
        m_SettingIndex = 56;
    }
    (this->*s_States[STATE_FOLLOW_AHEAD].begin)();
    m_State = STATE_FOLLOW_AHEAD;
}
