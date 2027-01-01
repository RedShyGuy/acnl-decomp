#include "nnmfolw/dFollower.h"
#include "ssys/ma/dVec3.h"
#include "Player/dPlayerApi.h"
#include "nnmfolw/dFollowerAStarForeachCB.h"
#include "nnmfolw/dFollowerRoadSearchAgent.h"
#include "Ac/dAcNpc.h"
#include "Ac/dAcPlayer.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsStrcMgr.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "demo/demo_Extern.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/dFieldRect.h"
#include "g3d/dModel.h"
#include "Human/dHumanAnimName.h"
#include "Human/dHumanModel.h"
#include "Npc/dNpcAction.h"
#include "Npc/dNpcModelBase.h"
#include "nw/gfx/res/gfx_ResModel.h"
#include "Other/dCheckEnterStrc.h"
#include "Other/dToolBankExtern.h"
#include "sound/sound_Extern.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "Sv/dSvFgName.h"
#include "Npc/npc_Extern.h"
#include <math.h>

namespace {
// the user data of a resource (the fields the follower reads; names are ours, as in dAcNpc.cpp)
struct FollowerUserData
{
    u32 _0[2];   // 0x00
    s32 type;    // 0x08 (0: floats, 1: integers)
    u32 _C;      // 0x0C
    s32 ints[1]; // 0x10
};

// the user data of name of a scene object (NULL: none)
inline const FollowerUserData* FindFollowerUserData(const nw::gfx::res::ResSceneObject& object, const char* name)
{
    const s32 index = object.GetUserDataIndex(name);
    if (index < 0 || object.GetUserDataCount() <= index) {
        return NULL;
    }
    return static_cast<const FollowerUserData*>(object.GetUserData(index));
}

// a unit on the way is blocked
inline bool IsWayUnitBlocked(Field* field, BsNpcMgr* mgr, s32 x, s32 z)
{
    const SvFgName* fg = field->GetFg(x, z, 0);
    if (fg != NULL && fg->Func2FE8D8()) {
        return true;
    }
    if (!Func51FDB8(x, z, true, true)) {
        return true;
    }
    {
        const Vector2i unit(x, z);
        if (mgr->m_UnknownF0F4[0].Contains(unit) || mgr->m_UnknownF0F4[1].Contains(unit)) {
            return true;
        }
    }
    return false;
}

// the step size of the way (the units beside it are half a unit away)
const f32 WAY_SIDE_RATE = 0.49f;

inline f32 Length(const ssys::ma::Vec3& v)
{
    return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

inline f32 LengthXZ(const ssys::ma::Vec3& v)
{
    return std::sqrt(v.x * v.x + v.z * v.z);
}

inline const ssys::ma::Vec3* AsVec3(const nn::math::VEC3_* v)
{
    return reinterpret_cast<const ssys::ma::Vec3*>(v);
}
} // namespace

// (the static initializer of the file: the arrive distance, the parameters and the animation of the door)
// 0x0078788C (static initializer)

namespace nnmfolw {

// 0x009538F4
f32 Follower::s_ArriveDistance = FdInfo::UNIT_WORLD_SIZE_HALF_XF * 0.9f;
// 0x009538F8
Follower::Param Follower::s_Params[KIND_NUM + 1] = {
    {AcPlayer::Func651E94Entry(), AcPlayer::Func6508A4Entry(), AcPlayer::GetStepSoundMaxSpeedEntry(), 1.25f, 0.8f, FdInfo::UNIT_WORLD_SIZE_XF * 1.6f,
     FdInfo::UNIT_WORLD_SIZE_XF * 2.5f, FdInfo::UNIT_WORLD_SIZE_XF * 4.0f, AcPlayer::GetStepSoundMaxSpeedEntry() * 1.1f},
    {AcPlayer::Func651E94Entry(), AcPlayer::Func6508A4Entry(), AcPlayer::GetStepSoundMaxSpeedEntry(), 1.25f, 0.8f, FdInfo::UNIT_WORLD_SIZE_XF * 1.6f,
     FdInfo::UNIT_WORLD_SIZE_XF * 2.5f, FdInfo::UNIT_WORLD_SIZE_XF * 4.0f, AcPlayer::GetStepSoundMaxSpeedEntry() * 1.1f},
    {AcPlayer::Func651E94Entry(), AcPlayer::Func6508A4Entry(), AcPlayer::GetStepSoundMaxSpeedEntry(), 1.25f, 0.8f, FdInfo::UNIT_WORLD_SIZE_XF * 1.6f,
     FdInfo::UNIT_WORLD_SIZE_XF * 2.5f, FdInfo::UNIT_WORLD_SIZE_XF * 4.0f, AcPlayer::GetStepSoundMaxSpeedEntry() * 1.1f},
    {AcPlayer::Func651E94Entry(), AcPlayer::Func6508A4Entry(), AcPlayer::GetStepSoundMaxSpeedEntry(), 1.25f, 0.8f, FdInfo::UNIT_WORLD_SIZE_XF * 1.6f,
     FdInfo::UNIT_WORLD_SIZE_XF * 2.5f, FdInfo::UNIT_WORLD_SIZE_XF * 4.0f, AcPlayer::GetStepSoundMaxSpeedEntry() * 1.1f},
    {AcPlayer::Func651E94Entry(), AcPlayer::Func6508A4Entry(), AcPlayer::GetStepSoundMaxSpeedEntry(), 1.25f, 0.8f, FdInfo::UNIT_WORLD_SIZE_XF * 1.6f,
     FdInfo::UNIT_WORLD_SIZE_XF * 2.5f, FdInfo::UNIT_WORLD_SIZE_XF * 4.0f, AcPlayer::GetStepSoundMaxSpeedEntry() * 1.1f},
};
// 0x00866374
const f32 Follower::ENTER_STEP_FRAMES[4] = {5.0f, 12.0f, 18.0f, 26.0f};
// 0x009C8984
AcNpc::AnimData Follower::s_EnterAnim(HumanAnimName::NODOOR_IN_1, ENTER_STEP_FRAMES, 4, true);
// 0x009539AC
void (Follower::*Follower::s_StateFuncs[STATE_NUM])() = {
    &Follower::UpdateWait,
    &Follower::UpdateTurn,
    &Follower::UpdateFollow,
    &Follower::UpdateGoToGoal,
};

// 0x006A7F64
bool IsStraightWayFree(const ssys::ma::Vec3* from, const ssys::ma::Vec3* to)
{
    BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
    ssys::ma::Vec3 position = *from;
    ssys::ma::Vec3 step = *to - *from;
    if (!ssys::ma::Normalize(&step)) {
        return false;
    }
    const f32 distance = Length(*to - *from);
    sead::Vector3CalcCtr<f32>::multScalar(step, step, FdInfo::UNIT_WORLD_SIZE_XF);
    s32 x = 0;
    s32 z = 0;
    s32 sideX = 0;
    s32 sideZ = 0;
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    while (true) {
        const ssys::ma::Vec3 walked(position.x - from->x, position.y - from->y, position.z - from->z);
        if (Length(walked) >= distance) {
            return true;
        }
        position.x += step.x;
        position.y += step.y;
        position.z += step.z;
        ssys::ma::Vec3 point = position;
        FdInfo::ToUnit(x, z, point);
        if (IsWayUnitBlocked(field, mgr, x, z) || mgr->IsActorUnit(x, z)) {
            return false;
        }
        ssys::ma::Vec3 side = step;
        sead::Vector3CalcCtr<f32>::multScalar(side, side, WAY_SIDE_RATE);
        ssys::ma::RotateY(&side, math::Angle16::Make(static_cast<u16>(0x4000)));
        point = position + side;
        FdInfo::ToUnit(sideX, sideZ, point);
        if ((x != sideX || z != sideZ) && IsWayUnitBlocked(field, mgr, sideX, sideZ)) {
            return false;
        }
        ssys::ma::RotateY(&side, math::Angle16::Make(static_cast<u16>(0x8000)));
        point = position + side;
        FdInfo::ToUnit(sideX, sideZ, point);
        if ((x != sideX || z != sideZ) && IsWayUnitBlocked(field, mgr, sideX, sideZ)) {
            return false;
        }
    }
}

// 0x006A839C
bool FindStraightWayEnd(ssys::ma::Vec3* out, const ssys::ma::Vec3* from, const ssys::ma::Vec3* to)
{
    BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
    if (out == NULL) {
        return false;
    }
    ssys::ma::Vec3 position = *from;
    ssys::ma::Vec3 step = *to - *from;
    if (!ssys::ma::Normalize(&step)) {
        return false;
    }
    const f32 distance = Length(*to - *from);
    sead::Vector3CalcCtr<f32>::multScalar(step, step, FdInfo::UNIT_WORLD_SIZE_XF);
    s32 x = 0;
    s32 z = 0;
    s32 sideX = 0;
    s32 sideZ = 0;
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    bool isFound = false;
    while (true) {
        const ssys::ma::Vec3 walked(position.x - from->x, position.y - from->y, position.z - from->z);
        if (Length(walked) >= distance) {
            return isFound;
        }
        position.x += step.x;
        position.y += step.y;
        position.z += step.z;
        ssys::ma::Vec3 point = position;
        FdInfo::ToUnit(x, z, point);
        if (IsWayUnitBlocked(field, mgr, x, z) || mgr->IsActorUnit(x, z)) {
            return isFound;
        }
        ssys::ma::Vec3 side = step;
        sead::Vector3CalcCtr<f32>::multScalar(side, side, WAY_SIDE_RATE);
        ssys::ma::RotateY(&side, math::Angle16::Make(static_cast<u16>(0x4000)));
        point = position + side;
        FdInfo::ToUnit(sideX, sideZ, point);
        if ((x != sideX || z != sideZ) && IsWayUnitBlocked(field, mgr, sideX, sideZ)) {
            return isFound;
        }
        ssys::ma::RotateY(&side, math::Angle16::Make(static_cast<u16>(0x8000)));
        point = position + side;
        FdInfo::ToUnit(sideX, sideZ, point);
        if ((x != sideX || z != sideZ) && IsWayUnitBlocked(field, mgr, sideX, sideZ)) {
            return isFound;
        }
        *out = point;
        isFound = true;
    }
}

// 0x006A8D58
FollowerSearch::FollowerSearch() : m_HasTarget(false), m_IsDirect(false), m_Frames(0)
{
    if (stage::GetCurrent() == stage::NAME_DOWNTOWN) {
        SetBounds(0, 0, IRootLocateRelative::BOUND_END - 15, IRootLocateRelative::BOUND_END - 15);
    }
}

// 0x006A87EC
bool FollowerSearch::UpdateTarget(ssys::ma::Vec3* out, const ssys::ma::Vec3* position, const ssys::ma::Vec3* goal)
{
    if (++m_Frames >= MAX_FRAMES) {
        return false;
    }
    if (m_IsDirect) {
        if (!(LengthXZ(m_Target - *position) > Follower::s_ArriveDistance)) {
            return false;
        }
        if (m_Frames >= DIRECT_CHECK_FRAMES && !IsStraightWayFree(position, goal)) {
            return false;
        }
        m_Target = *goal;
    } else {
        if (!m_HasTarget) {
            return false;
        }
        if (!(LengthXZ(m_Target - *position) > Follower::s_ArriveDistance)) {
            m_HasTarget = false;
            return false;
        }
    }
    *out = m_Target;
    return true;
}

// 0x006A8924
bool FollowerSearch::SearchTarget(const ssys::ma::Vec3* position, const ssys::ma::Vec3* goal)
{
    BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
    m_Frames = 0;
    m_HasTarget = false;
    m_IsDirect = false;
    m_Target = *position;
    if (IsStraightWayFree(position, goal)) {
        m_Target = *goal;
        m_IsDirect = true;
        return true;
    }
    s32 startX = 0;
    s32 startZ = 0;
    s32 goalX = 0;
    s32 goalZ = 0;
    FdInfo::ToUnit(startX, startZ, *position);
    FdInfo::ToUnit(goalX, goalZ, *goal);
    RoadSearchPos start;
    start.x = startX;
    start.z = startZ;
    RoadSearchPos goalPos;
    goalPos.x = goalX;
    goalPos.z = goalZ;
    SetRoot(start.x - ROOT_OFFSET, start.z - ROOT_OFFSET);
    ClampInside(goalPos.x, goalPos.z, m_Width, m_Height);
    if (start.x == goalPos.x && start.z == goalPos.z) {
        return false;
    }
    Initialize();
    FollowerAStarForeachCB callback(this, start);
    ForEachNode(&callback);
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        for (s32 i = 0; i < 2; i++) {
            const FieldRect& rect = mgr->m_UnknownF0F4[i];
            const FieldRect::iterator end = rect.end();
            for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
                const Vector2i& unit = *it;
                if (IsInside(unit.x, unit.y, m_Width, m_Height)) {
                    Block(unit.x, unit.y);
                }
            }
        }
        for (const BsNpcMgr::ActorUnit* unit = mgr->m_ActorUnits.first; unit != mgr->m_ActorUnits.last; unit++) {
            if (IsInside(unit->x, unit->z, m_Width, m_Height)) {
                Block(unit->x, unit->z);
            }
        }
    }
    FollowerRoadSearchAgent agent;
    switch (Search<8>(start, goalPos, &agent)) {
    case RESULT_FOUND:
        break;
    default:
        return false;
    }
    PopPathNode();
    RoadSearchNode* node = PopPathNode();
    if (node == NULL) {
        return false;
    }
    FdInfo::ToCenterWorld(&m_Target, node->pos.x, node->pos.z);
    m_Target.y = FdInfo::GetHeight(m_Target, FIELD_NAME_CURRENT);
    m_HasTarget = true;
    return true;
}

// 0x0026B89C
Follower::Follower(AcNpc* npc) : m_pNpc(npc), m_Speed(1.0f), m_Param(s_Params[0])
{
}

// 0x0026AC74
s32 Follower::Setup(HumanModel* model)
{
    m_Speed = model->Func70B860();
    m_Kind = KIND_DEFAULT;
    const nw::gfx::res::ResModel res = model->m_Model.GetModel()->GetResModel();
    const FollowerUserData* data = FindFollowerUserData(res, "move");
    if (data != NULL && data->type == 1) {
        const u8 kind = data->ints[0];
        if (kind < KIND_NUM) {
            m_Kind = kind;
        }
    }
    m_Param = s_Params[m_Kind + 1];
    return 0;
}

// 0x0026AD90
void Follower::UpdateFollow()
{
    if (!m_pNpc->m_Action.m_IsInterruptible && Follow(true)) {
        return;
    }
    m_pNpc->m_Action.RequestState0(0, g_Unknown8816A4);
    m_State = STATE_WAIT;
}

// 0x0026ADE0
void Follower::StartGoToGoal()
{
    NpcAction* action = &m_pNpc->m_Action;
    ssys::ma::Vec3 goal = m_Goal;
    goal.z += FdInfo::UNIT_WORLD_SIZE_XF;
    s32 startX = 0;
    s32 startZ = 0;
    s32 goalX = 0;
    s32 goalZ = 0;
    FdInfo::ToUnit(startX, startZ, m_pNpc->m_Position);
    FdInfo::ToUnit(goalX, goalZ, goal);
    RoadSearchPos start;
    start.x = startX;
    start.z = startZ;
    RoadSearchPos goalPos;
    goalPos.x = goalX;
    goalPos.z = goalZ;
    SetRoot(start.x - ROOT_OFFSET, start.z - ROOT_OFFSET);
    ClampInside(goalPos.x, goalPos.z, m_Width, m_Height);
    Initialize();
    FollowerAStarForeachCB callback(this, start);
    ForEachNode(&callback);
    FollowerRoadSearchAgent agent;
    const s32 result = Search<8>(start, goalPos, &agent);
    if (result == RESULT_NOT_FOUND || result == RESULT_OUT_OF_RANGE) {
        m_Step = STEP_NO_PATH;
    } else if (result == RESULT_FOUND) {
        PopPathNode();
        RoadSearchNode* node = PopPathNode();
        if (node != NULL) {
            ssys::ma::Vec3 target;
            FdInfo::ToCenterWorld(&target, node->pos.x, node->pos.z);
            action->RequestState2(0, &target, &g_Unknown9547DE, 0, NpcAction::ARRIVE_DISTANCES[1]);
            m_Step = STEP_WALK;
        } else {
            m_Step = STEP_WAIT;
            action->RequestState0(0, g_Unknown8816A4);
        }
        m_pNpc->m_BodyUnknown = 3;
    }
    m_Timer = 0;
    m_State = STATE_GO_TO_GOAL;
}

// 0x0026B080
void Follower::UpdateGoToGoal()
{
    m_Timer++;
    AcNpc* npc = m_pNpc;
    NpcAction* action = &npc->m_Action;
    switch (m_Step) {
    case STEP_WALK: {
        if (!action->IsArrived(npc)) {
            break;
        }
        RoadSearchNode* node = PopPathNode();
        if (node != NULL) {
            ssys::ma::Vec3 target;
            FdInfo::ToCenterWorld(&target, node->pos.x, node->pos.z);
            action->RequestState2(0, &target, &g_Unknown9547DE, 0, NpcAction::ARRIVE_DISTANCES[1]);
            break;
        }
        if (m_Timer < WAIT_FRAMES) {
            m_Step = STEP_WAIT;
            action->RequestState0(0, g_Unknown8816A4);
            break;
        }
        goto approach;
    }
    case STEP_WAIT:
        if (m_Timer < WAIT_FRAMES) {
            break;
        }
    approach:
        m_Step = STEP_APPROACH;
        action->RequestState1(0, &m_Goal, &g_Unknown9547DC, 0, NpcAction::ARRIVE_DISTANCES[0]);
        break;
    case STEP_APPROACH: {
        if (!action->IsArrived(npc)) {
            break;
        }
        if (!CanEnterStrc()) {
            action->RequestState0(0, g_Unknown8816A4);
            m_Step = STEP_BLOCKED;
            break;
        }
        const s16 angle = m_pNpc->m_Rotation.y.value;
        s32 distance = static_cast<s16>(angle + 0x8000);
        if (distance < 0) {
            distance = -distance;
        }
        if (distance < 0x100) {
            goto enter;
        }
        const s16 door = static_cast<s16>(0x8000);
        action->RequestState4(0, &door, &g_Unknown9547E2, 0, g_Unknown8816A4);
        m_Step = STEP_TURN;
        break;
    }
    case STEP_TURN:
        if (!action->m_IsInterruptible) {
            break;
        }
    enter:
        action->RequestState16(0, HumanAnimName::NODOOR_IN_1, &m_Goal, 0.1f, 0.0f, g_Unknown8816A4,
                               &NpcMove::PARAM_UNKNOWN_CC, 2);
        m_pNpc->m_Anims.steps[3] = s_EnterAnim;
        m_Step = STEP_ENTER;
        break;
    case STEP_ENTER: {
        if (action->m_IsInterruptible) {
            action->RequestState27(0);
            break;
        }
        NpcModelBase* model = npc->vf_0xF4();
        if (model == NULL) {
            break;
        }
        const f32 frame = model->GetAnimFrame(HumanModel::ANIM_SLOT_BODY);
        const f32 start = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_1[0]);
        const f32 end = static_cast<f32>(PLAYER_DOOR_ENTER_FRAMES_1[1]);
        f32 brightness = 0.0f;
        if (frame < start) {
            brightness = 1.0f;
        } else if (end > frame) {
            brightness = (end - frame) / (end - start);
        }
        model->SetAmbientAndDiffuse(brightness);
        break;
    }
    default:
        break;
    }
}

// 0x0026B3B4
void Follower::SetGoal(const ssys::ma::Vec3* goal)
{
    m_Goal = *goal;
    if (BsStrcMgr::s_InitState == 255 && BsStrcMgr::s_pInstance != NULL) {
        BsStrcMgr::s_pInstance->m_Unknown6ACE = 1;
    }
    StartGoToGoal();
}

// 0x0026B414
void Follower::Stop()
{
    m_pNpc->m_Action.RequestState0(0, g_Unknown8816A4);
    m_State = STATE_WAIT;
}

// 0x0026B444
bool Follower::Update()
{
    if (m_State >= STATE_NUM) {
        return false;
    }
    (this->*s_StateFuncs[m_State])();
    return m_State != STATE_WAIT;
}

// 0x0026B4A0
bool Follower::Follow(bool canSearch)
{
    const ssys::ma::Vec3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
    if (player == NULL) {
        return false;
    }
    NpcAction* action = &m_pNpc->m_Action;
    const f32 distance = m_pNpc->GetDistanceToPlayer(netgame::PLAYER_NO_MY_NO, NULL, true);
    if (!(distance > m_Param.nearDistance)) {
        return false;
    }
    ssys::ma::Vec3 target;
    const ssys::ma::Vec3* position = AsVec3(&m_pNpc->m_Position);
    if (!canSearch || !UpdateTarget(&target, position, player)) {
        const f32 limit = canSearch ? m_Param.nearDistance : m_Param.startDistance;
        if (limit > distance) {
            return false;
        }
        if (!SearchTarget(position, player)) {
            return false;
        }
        if (!UpdateTarget(&target, position, player)) {
            return false;
        }
    }
    const f32 maxSpeed = m_Param.maxSpeed;
    const f32 farDistance = m_Param.farDistance;
    AcPlayer::GetStepSoundMaxSpeedEntry();
    AcPlayer::Func6508A4Entry();
    const f32 slowSpeed = AcPlayer::Func651E94Entry();
    f32 rate = (distance - m_Param.nearDistance) / (farDistance - m_Param.nearDistance);
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    NpcMove::Param param;
    const f32 minSpeed = slowSpeed * 0.5f;
    param.speed = minSpeed + (maxSpeed - minSpeed) * rate;
    param.accel = g_Unknown881B3C * 0.8f;
    if (action->m_State == 11) {
        action->SetStartTarget(&target);
        action->SetStartParam(&param);
        return true;
    }
    // 0x009538EC (guard 0x009538F0)
    static s16 s_TurnStep = g_Unknown9547DE * 2;
    return action->RequestState11(0, reinterpret_cast<const u8*>(this), &target, NpcAction::ARRIVE_DISTANCES[1], &s_TurnStep, &param);
}

// 0x0026B6E8
void Follower::UpdateTurn()
{
    NpcAction* action = &m_pNpc->m_Action;
    if (!m_pNpc->m_Action.m_IsInterruptible) {
        return;
    }
    if (Follow(false)) {
        m_State = STATE_FOLLOW;
        return;
    }
    if (action->m_State == 4 && action->m_IsInterruptible) {
        m_pNpc->m_Action.RequestState0(0, g_Unknown8816A4);
        m_State = STATE_WAIT;
        return;
    }
    const s16 angle = m_pNpc->GetAngleTo(PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false)).value;
    action->SetStartAngle(&angle);
}

// 0x0026B790
void Follower::UpdateWait()
{
    NpcAction* action = &m_pNpc->m_Action;
    if (!m_pNpc->m_Action.m_IsInterruptible) {
        return;
    }
    if (Follow(false)) {
        m_State = STATE_FOLLOW;
        return;
    }
    const math::Angle16 angle = m_pNpc->GetAngleTo(PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false));
    if (ssys::ma::GetAngleDistance(m_pNpc->m_Rotation.y.value, angle.value) > 0x4000) {
        NpcAction* turnAction = &m_pNpc->m_Action;
        const s16 turnStep = g_Unknown9547E2 * 2;
        const s16 target = m_pNpc->GetAngleTo(PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false)).value;
        turnAction->RequestState4(0, &target, &turnStep, 0, g_Unknown8816A4);
        m_State = STATE_TURN;
        return;
    }
    if (action->m_State != 0) {
        action->RequestState0(0, g_Unknown8816A4);
    }
}

// 0x007196A0
bool Follower::CanEnterStrc()
{
    ssys::ma::Vec3 behind = m_Goal;
    behind.z -= FdInfo::UNIT_WORLD_SIZE_XF;
    CheckEnterStrc check(behind);
    BsNpcMgr::s_pInstance->ForeachImpl(check);
    return check.m_IsFree;
}

} // namespace nnmfolw
