#include "Npc/dNpcHeadCtrl.h"
#include "math/dAngle16.h"
#include "ssys/ma/dVec3.h"
#include "Ac/dAcNpc.h"
#include "field/dFdInfo.h"
#include "Human/dHumanModel.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_Api.h"
#include "Other/dDemoActor.h"
#include "Player/dPlayerApi.h"
#include "Sound/sound_Extern.h"
#include "stage/stage_Extern.h"
#include <float.h>
#include <math.h>
#include <new>

namespace {
// the frames the head needs to turn to a target of a kind
const u16 FRAMES_ACTOR = 12;
const u16 FRAMES_POSITION = 1;
const u16 FRAMES_ACTOR_REF = 8;
const u16 FRAMES_PLAYER = 20;
const s16 PLAYER_VIEW_ANGLE = 0x6000;
// the head looks a bit below the head of a player
const f32 PLAYER_HEAD_OFFSET_Y = 2.0f;
// KIND_SWING: the widest angle and the divisor of the chase
const f32 SWING_ANGLE = 6372.0f;
const s16 SWING_DIVISOR = 4;
} // namespace

// 0x00882128
const s16 NpcHeadCtrl::MY_PLAYER_VIEW_ANGLE = 0x4000;
// 0x0088212C
const f32 NpcHeadCtrl::MY_PLAYER_DISTANCE = 96.0f;
// 0x00882130
const NpcHeadCtrl::UpdateFunc NpcHeadCtrl::s_UpdateFuncs[KIND_NUM] = {
    &NpcHeadCtrl::UpdateNone,   &NpcHeadCtrl::UpdateMyPlayer, &NpcHeadCtrl::UpdatePosition, &NpcHeadCtrl::UpdatePlayer,
    &NpcHeadCtrl::UpdateSwing,  &NpcHeadCtrl::UpdateActor,    &NpcHeadCtrl::UpdateActorRef, &NpcHeadCtrl::UpdateActorRef2,
};

inline NpcHeadCtrl::Target::Target()
    : kind(KIND_NONE), priority(0), player(netgame::PLAYER_NO_MY_NO), pActor(NULL), pActorRef(NULL), pActorRef2(NULL),
      position(0.0f, 0.0f, 0.0f), phase(0), speed(512), count(0), divisor(HumanModel::s_HeadDivisors[0]),
      returnDivisor(HumanModel::s_HeadDivisors[1])
{
}

// 0x001CD214 (name is ours)
bool NpcHeadCtrl::Set(u8 kind, u8 priority, s16 divisor, s16 returnDivisor)
{
    if (GetTop()->priority > priority) {
        return false;
    }
    GetTop()->kind = kind;
    GetTop()->divisor = divisor;
    GetTop()->returnDivisor = returnDivisor;
    return true;
}

// 0x001CD2B8 (name is ours)
void NpcHeadCtrl::UpdateActor()
{
    DemoActor* actor = GetTop()->pActor;
    if (actor == NULL) {
        return;
    }
    const ssys::ma::Vec3* position = static_cast<const ssys::ma::Vec3*>(actor->vf_0x5C());
    m_pNpc->m_pModel->m_HeadCtrl.SetTarget(position, FRAMES_ACTOR, GetTop()->divisor, GetTop()->returnDivisor);
}

// 0x001CD354 (name is ours)
void NpcHeadCtrl::UpdatePosition()
{
    HumanModel::HeadCtrl* head = &m_pNpc->m_pModel->m_HeadCtrl;
    Target* top = GetTop();
    const s16 returnDivisor = top->returnDivisor;
    head->SetTarget(&top->position, FRAMES_POSITION, top->divisor, returnDivisor);
}

// 0x001CD3B4 (name is ours)
void NpcHeadCtrl::UpdateActorRef2()
{
    Actor** actor = GetTop()->pActorRef2;
    if (actor == NULL || *actor == NULL) {
        return;
    }
    m_pNpc->m_pModel->m_HeadCtrl.SetTarget(reinterpret_cast<const ssys::ma::Vec3*>(&(*actor)->m_Position),
                                           FRAMES_ACTOR_REF, HumanModel::s_HeadDivisors[0],
                                           HumanModel::s_HeadDivisors[1]);
}

// 0x001CD434 (name is ours)
bool NpcHeadCtrl::LookAtActor(u8 priority, DemoActor* actor, s16 divisor, s16 returnDivisor)
{
    if (!Set(KIND_ACTOR, priority, divisor, returnDivisor)) {
        return false;
    }
    GetTop()->pActor = actor;
    return true;
}

// 0x001CD49C (name is ours)
bool NpcHeadCtrl::LookAtPosition(u8 priority, const ssys::ma::Vec3* position, s16 divisor, s16 returnDivisor)
{
    if (!Set(KIND_POSITION, priority, divisor, returnDivisor)) {
        return false;
    }
    GetTop()->position = *position;
    return true;
}

// 0x001CD518 (name is ours)
bool NpcHeadCtrl::LookAtPlayer(u8 priority)
{
    u8 player = netgame::PLAYER_NO_MY_NO;
    if (netgame::IsMultiPlayer()) {
        AcNpc* npc = m_pNpc;
        if (npc->m_Flags.Test(AcNpc::FLAG_NET) && npc->m_pNetRecord != NULL) {
            player = npc->m_pNetRecord->player;
        }
    }
    if (!Set(KIND_PLAYER, priority, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[0])) {
        return false;
    }
    GetTop()->player = player;
    GetTop()->phase = 0;
    return true;
}

// 0x001CD5F0 (name is ours)
void NpcHeadCtrl::UpdateSwing()
{
    Target* top = GetTop();
    if (top->kind == KIND_SWING && top->count == 0) {
        return;
    }
    const s16 phase = top->phase;
    const s16 next = static_cast<s16>(phase + static_cast<s32>(top->speed * (std::fabs(math::CosIdx(phase)) + 0.5f)));
    if (next >= 0 && phase < 0) {
        // a swing is over
        if (top->count <= 0) {
            top->phase = 0;
            return;
        }
        top->count--;
        if (top->count == 0) {
            top->phase = 0;
            return;
        }
    }
    top->phase = next;
    AcNpc* npc = m_pNpc;
    math::Angle16 angle;
    angle.value = static_cast<u16>(npc->m_Rotation.y.value +
                                   static_cast<s16>(math::SinIdx(static_cast<u16>(next)) * SWING_ANGLE));
    HumanModel::HeadCtrl* head = &m_pNpc->m_pModel->m_HeadCtrl;
    ssys::ma::Vec3 target(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_XF);
    RotateY(&target, angle);
    target.x += m_pNpc->m_Position.x;
    target.y += head->m_HeadPosition.y;
    target.z += m_pNpc->m_Position.z;
    head->SetTarget(&target, FRAMES_ACTOR, SWING_DIVISOR, HumanModel::s_HeadDivisors[1]);
}

// 0x001CD78C (name is ours)
void NpcHeadCtrl::UpdateActorRef()
{
    Actor** actor = GetTop()->pActorRef;
    if (actor == NULL || *actor == NULL) {
        return;
    }
    m_pNpc->m_pModel->m_HeadCtrl.SetTarget(reinterpret_cast<const ssys::ma::Vec3*>(&(*actor)->m_Position),
                                           FRAMES_ACTOR_REF, HumanModel::s_HeadDivisors[0],
                                           HumanModel::s_HeadDivisors[1]);
}

// 0x001CD80C (name is ours)
void NpcHeadCtrl::UpdateNone()
{
    m_pNpc->m_pModel->m_HeadCtrl.m_Timer = 0;
}

// 0x001CD820 (name is ours)
void NpcHeadCtrl::UpdateMyPlayer()
{
    const ssys::ma::Vec3* position = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
    const ssys::ma::Vec3* headPosition = Func5C22E4(netgame::PLAYER_NO_MY_NO, false);
    if (position == NULL || headPosition == NULL) {
        return;
    }
    ssys::ma::Vec3 target = *headPosition;
    const ssys::ma::Vec3 base(position->x, headPosition->y, position->z);
    AcNpc* npc = m_pNpc;
    HumanModel::HeadCtrl* head = &npc->m_pModel->m_HeadCtrl;
    if (head->IsInView(reinterpret_cast<const ssys::ma::Vec3*>(&npc->m_Position), &npc->m_Rotation, &base,
                       MY_PLAYER_DISTANCE, HumanModel::s_HeadViewHeight[0], HumanModel::s_HeadViewHeight[1],
                       MY_PLAYER_VIEW_ANGLE)) {
        target.y -= PLAYER_HEAD_OFFSET_Y;
        head->SetTarget(&target, FRAMES_PLAYER, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[1]);
        return;
    }
    Actor** actor = GetTop()->pActorRef;
    if (actor == NULL || *actor == NULL) {
        return;
    }
    head->SetTarget(reinterpret_cast<const ssys::ma::Vec3*>(&(*actor)->m_Position), FRAMES_ACTOR,
                    HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[1]);
}

// 0x001CD974 (name is ours)
void NpcHeadCtrl::UpdatePlayer()
{
    const u8 player = GetTop()->player;
    const ssys::ma::Vec3* position = PlayerGetActorPosition(player, true);
    const ssys::ma::Vec3* headPosition = Func5C22E4(static_cast<netgame::PlayerNo>(player), false);
    if (position == NULL || headPosition == NULL) {
        return;
    }
    ssys::ma::Vec3 target = *headPosition;
    AcNpc* npc = m_pNpc;
    HumanModel::HeadCtrl* head = &npc->m_pModel->m_HeadCtrl;
    if (!head->IsInView(reinterpret_cast<const ssys::ma::Vec3*>(&npc->m_Position), &npc->m_Rotation, &target, FLT_MAX,
                        HumanModel::s_HeadViewHeight[0], HumanModel::s_HeadViewHeight[1], PLAYER_VIEW_ANGLE) &&
        GetTop()->phase != 0) {
        head->m_Timer = FRAMES_PLAYER;
        return;
    }
    target.y -= PLAYER_HEAD_OFFSET_Y;
    head->SetTarget(&target, FRAMES_PLAYER, GetTop()->divisor, GetTop()->returnDivisor);
    GetTop()->phase = 1;
}

// 0x001CDAF4 (name is ours)
bool NpcHeadCtrl::Swing(u8 priority, s16 count, s16 speed)
{
    if (!Set(KIND_SWING, priority, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[0])) {
        return false;
    }
    GetTop()->count = count;
    GetTop()->speed = speed;
    GetTop()->phase = 0;
    return true;
}

// 0x001CDBB4 (name is ours)
bool NpcHeadCtrl::LookAtActorRef(u8 priority, Actor** actor)
{
    if (!Set(KIND_ACTOR_REF, priority, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[0])) {
        return false;
    }
    GetTop()->pActorRef = actor;
    return true;
}

// 0x001CDC24 (name is ours)
bool NpcHeadCtrl::LookAtNothing(u8 priority)
{
    return Set(KIND_NONE, priority, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[0]);
}

// 0x001CDC4C (name is ours)
bool NpcHeadCtrl::LookAtMyPlayer(u8 priority)
{
    return Set(KIND_MY_PLAYER, priority, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[0]);
}

// 0x001CDC74 (name is ours)
bool NpcHeadCtrl::LookAtPlayerNo(u8 priority, u8 player, s16 divisor, s16 returnDivisor)
{
    if (!Set(KIND_PLAYER, priority, divisor, returnDivisor)) {
        return false;
    }
    GetTop()->player = player;
    GetTop()->phase = 0;
    return true;
}

// 0x001CDD00 (name is ours)
void NpcHeadCtrl::Push()
{
    if (static_cast<u32>(m_pEnd - m_pBegin) == m_Capacity) {
        return;
    }
    new (m_pEnd) Target(*GetTop());
    m_pEnd++;
}

// 0x001CDDCC (name is ours)
bool NpcHeadCtrl::Initialize(AcNpc* npc)
{
    m_pNpc = npc;
    return true;
}

// 0x001CDDD8 (name is ours)
void NpcHeadCtrl::Update()
{
    m_pNpc->m_pModel->m_HeadCtrl.m_TargetOffsetY = m_pNpc->m_HeadOffsetY;
    (this->*s_UpdateFuncs[GetTop()->kind])();
}

// 0x001CDE44 (name is ours)
NpcHeadCtrl::NpcHeadCtrl() : m_pNpc(NULL), m_Capacity(TARGET_NUM), m_Unknown8C(0)
{
    m_pBegin = reinterpret_cast<Target*>(m_Targets);
    m_pEnd = m_pBegin;
    new (m_pEnd) Target();
    m_pEnd++;
}

// 0x001CDEEC slot 0x00
// 0x001CDEE8 (deleting dtor)
NpcHeadCtrl::~NpcHeadCtrl()
{
    // empty (in the original too)
}
