// Katie (AcNpcSpMaiko): the steps of the initialization are Thumb code (at the end of the file).
#include "Ac/dAcPlayer.h"
#include "Ac/dAcNpcSpMaiko.h"
#include "Player/dPlayerApi.h"
#include <math.h>
#include "Ac/dAcNpcSpMaikoExtern.h"
#include "Ac/dAcRobjTrain.h"
#include "Bs/dBsGeneralObj.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsWeatherExtern.h"
#include "demo/demo_Extern.h"
#include "field/dFdInfo.h"
#include "Human/dHumanAnimName.h"
#include "maiko/dAcNpcSpMaikoHioNode.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_Api.h"
#include "Npc/dNpcAction.h"
#include "Npc/npc_Extern.h"
#include "Other/dDemoActor.h"
#include "Other/dProcMgr.h"
#include "script/dScriptExtern.h"
#include "sead/seadMathCalcCommon.h"
#include "Sound/dSoundLabel.h"
#include "Sound/sound_Extern.h"
#include "stage/stage_Api.h"
#include "stage/stage_Data.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvPlayer.h"
#include "field/dStrcMap.h"
#include "Other/dHeapInit.h"
#include "Sv/dSvProcExtern.h"

// 0x0094EB2C
AcNpcSpMaiko* AcNpcSpMaiko::s_pInstance;

// 0x0094EB30
AcNpcSpMaiko::StateFuncs AcNpcSpMaiko::s_States[STATE_NUM] = {
    {&AcNpcSpMaiko::BeginStateIdle, &AcNpcSpMaiko::UpdateStateIdle},
    {&AcNpcSpMaiko::BeginStateWander, &AcNpcSpMaiko::UpdateStateWander},
    {&AcNpcSpMaiko::BeginStateFollow, &AcNpcSpMaiko::UpdateStateFollow},
    {&AcNpcSpMaiko::BeginStateTalkAfterFollow, &AcNpcSpMaiko::UpdateStateTalkAfterFollow},
    {&AcNpcSpMaiko::BeginStateStopFollow, &AcNpcSpMaiko::UpdateStateStopFollow},
    {&AcNpcSpMaiko::BeginStateUnknown5, &AcNpcSpMaiko::UpdateStateUnknown5},
    {&AcNpcSpMaiko::BeginStateTalk, &AcNpcSpMaiko::UpdateStateTalk},
    {&AcNpcSpMaiko::BeginStateStationWalk, &AcNpcSpMaiko::UpdateStateStationWalk},
    {&AcNpcSpMaiko::BeginStateStationWait, &AcNpcSpMaiko::UpdateStateStationWait},
    {&AcNpcSpMaiko::BeginStateStationUnknown9, &AcNpcSpMaiko::UpdateStateStationUnknown9},
    {&AcNpcSpMaiko::BeginStateUnknown10, &AcNpcSpMaiko::UpdateStateUnknown10},
    {&AcNpcSpMaiko::BeginStateUnknown11, &AcNpcSpMaiko::UpdateStateUnknown11},
    {&AcNpcSpMaiko::BeginStateTrainTicket, &AcNpcSpMaiko::UpdateStateTrainTicket},
    {&AcNpcSpMaiko::BeginStateTrainDoor, &AcNpcSpMaiko::UpdateStateTrainDoor},
    {&AcNpcSpMaiko::BeginStateTrainTurn, &AcNpcSpMaiko::UpdateStateTrainTurn},
    {&AcNpcSpMaiko::BeginStateTrainUnknown15, &AcNpcSpMaiko::UpdateStateTrainUnknown15},
    {&AcNpcSpMaiko::BeginStateTrainUnknown16, &AcNpcSpMaiko::UpdateStateTrainUnknown16},
    {&AcNpcSpMaiko::BeginStateTicketWalk, &AcNpcSpMaiko::UpdateStateTicketWalk},
    {&AcNpcSpMaiko::BeginStateTicketPickUp, &AcNpcSpMaiko::UpdateStateTicketPickUp},
    {&AcNpcSpMaiko::BeginStateTicketTurn, &AcNpcSpMaiko::UpdateStateTicketTurn},
    {&AcNpcSpMaiko::BeginStateUnknown20, &AcNpcSpMaiko::UpdateStateUnknown20},
    {&AcNpcSpMaiko::BeginStateUnknown21, &AcNpcSpMaiko::UpdateStateUnknown21},
};

// (owners unknown, see dAcNpcSpMaikoExtern.h: this file does not define them, s_pInstance starts its data)
// 0x00951304
extern u8 g_Unknown951304;
// 0x00951305
extern u8 g_Unknown951305;

bool RequestState26WithExtra(NpcAction* action, u8 priority, u16 animId, u8 extra) asm("_ZN9NpcAction14RequestState26Eht");
__attribute__((notailcall)) void BitFlag40SetNoTail(BitFlag40* flags, u32 bit, bool on) asm("_ZN9BitFlag403SetEjb");

namespace {
// 0x00986460
maiko::AcNpcSpMaikoHioNode s_MaikoHioNode;

// the height of the ground of the station: the falling ticket stops there
const f32 TICKET_GROUND_Y = 32.0f;
// the height above the train that Katie looks at
const f32 TRAIN_LOOK_Y = 40.0f;
// the units walked to the next state
const f32 ARRIVE_DISTANCE = 1.0f;

// the distance in x and z between a and b
inline f32 GetDistanceXZ(const nn::math::VEC3_* a, const nn::math::VEC3_* b)
{
    return std::sqrt(GetDistanceSquaredXZ(a, b));
}
} // namespace

// counts a timer down: true while it still runs
static inline bool CountDown(u32& timer)
{
    return timer != 0 && --timer != 0;
}

// marks the letter of Katie (9: it comes the next day)
static inline void SetKatieLetter(SvPlayerSpecialMail& mail, u8 flags)
{
    mail.katieLetter |= flags;
}

// the node of the host I/O
// 0x00796DC4 (static initializer)

// 0x001F3B60
AcNpcSpMaiko::AcNpcSpMaiko()
    : AcNpcSp(&m_Recept, &m_Model), m_Recept(this), m_Unknown2520(false), m_IsFollowing(false), m_Unknown2522(false),
      m_Timer2524(0), m_Timer(0), m_State(STATE_IDLE), m_TicketAngle(0), m_IsTicketFalling(false), m_Unknown254B(false),
      m_SequenceStep(0), m_SequenceDelegate(this, &AcNpcSpMaiko::SequenceAfterTalk), m_pTicket(NULL)
{
}

// 0x001F3D58
// 0x001F3C64 (deleting dtor)
AcNpcSpMaiko::~AcNpcSpMaiko()
{
    // (only the members are destroyed)
}

// 0x001F3870
oml::framework::Result AcNpcSpMaiko::Calc()
{
    if (stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, stage::GetCurrent())) {
        m_Model.SetAmbientAndDiffuse(Func1AC174(static_cast<const nn::math::VEC3*>(&m_Position)));
    }
    return AcNpcSp::Calc();
}

// 0x007126D8
bool AcNpcSpMaiko::vf_0x4C(DemoActor* actor)
{
    BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
    if (mgr != NULL && (mgr->IsPlayerInUnknownRects() || BsNpcMgr::Func69BA70())) {
        return false;
    }
    return AcNpcSp::vf_0x4C(actor);
}

// 0x001F38B0
bool AcNpcSpMaiko::vf_0x64(u32 id)
{
    if (BsNpcMgr::s_pInstance->m_GuardOwner != this) {
        return false;
    }
    DemoActor* actor = FindDemoActor(id);
    if (actor == NULL) {
        return false;
    }
    if (actor->GetIndex() == PROC_AC_STRC_POST) {
        return false;
    }
    const u8 structure = GetStructureOfActorId(actor->GetId(), STRC_UNIT_MAP_STAGE);
    switch (structure) {
    case 84:
    case 85:
    case 86:
    case 87:
    case 252:
        return false;
    }
    if (GetInsideStageOfStructure(structure) == 165) {
        return false;
    }
    m_Recept.m_Unknown275 = 1;
    return true;
}

// 0x001F250C
void AcNpcSpMaiko::vf_0x90(u8 message)
{
    if (message != 3 && message != 5) {
        return;
    }
    ClearState();
    if (m_State == STATE_TALK) {
        m_Flags.Set(13, true);
        m_pTalkCheck = &m_SequenceDelegate;
    }
}

// 0x001F2C28
s32 AcNpcSpMaiko::SetFollowGoal(const nn::math::VEC3* goal, u32 /* doorKind */)
{
    if (m_State != STATE_FOLLOW) {
        ChangeState(STATE_FOLLOW);
    }
    m_Follower.SetGoal(goal);
    return 1;
}

// 0x001F3830
void AcNpcSpMaiko::vf_0x114()
{
    m_Recept.m_Unknown275 = 1;
    ChangeState(STATE_TALK_AFTER_FOLLOW);
}

// 0x001F28C8
void AcNpcSpMaiko::vf_0x11C()
{
    AcNpcSp::vf_0x11C();
    if (m_Recept.m_Unknown275 == 2) {
        ChangeState(STATE_STOP_FOLLOW);
    } else if (stage::GetCurrent() != stage::NAME_STATION) {
        if (m_Unknown2520) {
            ChangeState(STATE_FOLLOW);
        } else {
            ChangeState(STATE_WANDER);
        }
    } else {
        ChangeState(STATE_STATION_WAIT);
    }
    m_Recept.m_Unknown275 = 0;
}

// 0x00578488
void AcNpcSpMaiko::vf_0x120()
{
    // (a nop that falls into the slot of AcNpc)
    AcNpcSp::vf_0x120();
}

// 0x001F255C
bool AcNpcSpMaiko::vf_0x144()
{
    (this->*s_States[m_State].update)();
    if (m_pTicket != NULL && m_IsTicketFalling) {
        if (m_TicketPosition.y > TICKET_GROUND_Y) {
            // the ticket swings to the ground
            m_TicketAngle += 0x888;
            m_TicketPosition.y -= 0.98f;
            if (m_TicketPosition.y <= TICKET_GROUND_Y) {
                m_TicketPosition.y = TICKET_GROUND_Y;
            }
            m_TicketPosition.x += nn::math::SinIdx(m_TicketAngle) * 0.5f;
        }
        m_pTicket->m_Position = m_TicketPosition;
        m_pTicket->m_IsMatrixFromPosition = true;
        math::Angle16Vec3 rotation = {{0}, {m_TicketAngle}, {0}};
        m_pTicket->m_Rotation = rotation;
        m_pTicket->m_IsMatrixFromPosition = true;
    }
    return true;
}

// 0x001F2504
void AcNpcSpMaiko::BeginStateTalk()
{
    // empty (in the original too)
}

// 0x001F2508
void AcNpcSpMaiko::UpdateStateTalk()
{
    OrderTalk();
}

// 0x001F26AC
void AcNpcSpMaiko::BeginStateWander()
{
    StartWander();
}

// 0x001F26B0
void AcNpcSpMaiko::BeginStateTrainDoor()
{
    m_HeadCtrl.LookAtNothing(1);
    if (g_pTrain != NULL) {
        nn::math::VEC3 target = nn::math::VEC3(g_pTrain->m_Position) + stage::detail::s_NpcPosition5;
        m_Action.RequestState2(0, &target, &g_Unknown9547DE, 0, NpcAction::ARRIVE_DISTANCES[1]);
    }
}

// 0x001F2754
void AcNpcSpMaiko::UpdateStateWander()
{
    UpdateWander();
}

// 0x001F2758
void AcNpcSpMaiko::UpdateStateTrainDoor()
{
    m_IsFollowing = false;
    if (g_pTrain != NULL) {
        nn::math::VEC3 target = nn::math::VEC3(g_pTrain->m_Position) + stage::detail::s_NpcPosition5;
        if (GetDistanceXZ(&target, &m_Position) < ARRIVE_DISTANCE) {
            ChangeState(STATE_TRAIN_TURN);
        }
    }
}

// 0x001F27FC
void AcNpcSpMaiko::BeginStateFollow()
{
    m_IsFollowing = true;
    g_Byte0x951155 = 1;
    if (BsNpcMgr::s_pInstance->m_GuardOwner == NULL) {
        BsNpcMgr::s_pInstance->SetGuardOwner(this);
    }
    m_Follower.Stop();
}

// 0x001F2850
void AcNpcSpMaiko::UpdateStateFollow()
{
    m_Follower.Update();
    if (GetDistanceToPlayer(netgame::PLAYER_NO_MY_NO, NULL, true) >= 140.0f &&
        stage::GetCurrent() == stage::NAME_VILLAGE && stage::GetNext() != stage::NAME_STATION) {
        // the player left her behind in the town
        m_Recept.m_Unknown275 = 2;
        ChangeState(STATE_TALK_AFTER_FOLLOW);
    }
}

// 0x001F2960
void AcNpcSpMaiko::BeginStateTalkAfterFollow()
{
    m_Unknown2522 = true;
    m_IsFollowing = false;
}

// 0x001F2984
void AcNpcSpMaiko::BeginStateStationWalk()
{
    m_Flags.Set(10, true);
    m_BodyUnknown = 4;
    nn::math::VEC3 target = stage::detail::s_NpcPosition7;
    target.z -= 180.0f;
    m_Action.RequestState2(0, &target, &g_Unknown9547DE, 0, NpcAction::ARRIVE_DISTANCES[1]);
    m_Flags.Set(30, false);
}

// 0x001F2A18
void AcNpcSpMaiko::BeginStateUnknown11()
{
    s16 angle = -0x8000;
    m_Action.RequestState4(0, &angle, &g_Unknown9547E2, 0, g_Unknown8816A4);
}

// 0x001F2A60
void AcNpcSpMaiko::BeginStateTicketTurn()
{
    s16 angle = 0x71C7;
    m_Action.RequestState4(0, &angle, &g_Unknown9547E2, 0, g_Unknown8816A4);
    m_Unknown254B = true;
    if (g_pTrain != NULL) {
        nn::math::VEC3 target(g_pTrain->m_Position.x, g_pTrain->m_Position.y, g_pTrain->m_Position.z);
        target.y += TRAIN_LOOK_Y;
        m_HeadCtrl.LookAtPosition(1, &target, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[0]);
    }
}

// 0x001F2B18
void AcNpcSpMaiko::UpdateStateTalkAfterFollow()
{
    OrderTalk();
}

// 0x001F2B1C
void AcNpcSpMaiko::UpdateStateStationWalk()
{
    nn::math::VEC3 target = stage::detail::s_NpcPosition7;
    target.z -= 180.0f;
    if (GetDistanceXZ(&target, &m_Position) < ARRIVE_DISTANCE) {
        ChangeState(STATE_STATION_WAIT);
    }
    if (PlayerIsEnterConnectionWalk(netgame::PLAYER_NO_MY_NO)) {
        ChangeState(STATE_STATION_UNKNOWN_9);
    }
}

// 0x001F2B9C
void AcNpcSpMaiko::UpdateStateUnknown11()
{
    // empty (in the original too)
}

// 0x001F2BA0
void AcNpcSpMaiko::UpdateStateTicketTurn()
{
    if (g_pTrain != NULL) {
        nn::math::VEC3 target(g_pTrain->m_Position.x, g_pTrain->m_Position.y, g_pTrain->m_Position.z);
        target.y += TRAIN_LOOK_Y;
        m_HeadCtrl.LookAtPosition(1, &target, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[0]);
    }
    if (m_Action.m_IsInterruptible) {
        ChangeState(STATE_UNKNOWN_20);
    }
}

// 0x001F2C68
void AcNpcSpMaiko::BeginStateTrainUnknown15()
{
    GetCensus()->AddHelpedKatieTravel(1);
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        SetKatieLetter(player->specialMail, 9);
    }
}

// 0x001F2C9C
void AcNpcSpMaiko::BeginStateTicketWalk()
{
    if (g_pTrain != NULL) {
        nn::math::VEC3 target = nn::math::VEC3(g_pTrain->m_Position) + stage::detail::s_NpcPosition3;
        target = target + s_MaikoHioNode.m_TicketOffset;
        m_Action.RequestState9(0, &target, &g_Unknown9547DE, 0, NpcAction::ARRIVE_DISTANCES[1]);
    }
}

// 0x001F2D5C
void AcNpcSpMaiko::BeginStateUnknown21()
{
    m_Action.RequestState12(0, 16, g_Unknown8816A4);
}

// 0x001F2D78
void AcNpcSpMaiko::BeginStateTrainTurn()
{
    s16 angle = -0x38E;
    m_Action.RequestState4(0, &angle, &g_Unknown9547E2, 0, g_Unknown8816A4);
}

// 0x001F2DC0
void AcNpcSpMaiko::BeginStateStationUnknown9()
{
    nn::math::VEC3 target = stage::detail::s_NpcPosition7;
    m_Flags.Set(2, false);
    m_Flags.Set(1, false);
    m_Action.RequestState2(0, &target, &g_Unknown9547DE, 0, NpcAction::ARRIVE_DISTANCES[1]);
}

// 0x001F2E3C
void AcNpcSpMaiko::UpdateStateTrainUnknown15()
{
    if (g_pTrain != NULL) {
        nn::math::VEC3 target = nn::math::VEC3(g_pTrain->m_Position) + stage::detail::s_NpcPosition5;
        const math::Angle16 angle = {0};
        vf_0xB8(9, &target, angle);
    }
}

// 0x001F2EC4
void AcNpcSpMaiko::UpdateStateTicketWalk()
{
    if (g_pTrain == NULL) {
        return;
    }
    nn::math::VEC3 target = nn::math::VEC3(g_pTrain->m_Position) + stage::detail::s_NpcPosition3;
    if (GetDistanceXZ(&target, &m_Position) > 50.0f) {
        m_Unknown254B = true;
    }
    target = target + s_MaikoHioNode.m_TicketOffset;
    if (GetDistanceXZ(&target, &m_Position) < ARRIVE_DISTANCE) {
        ChangeState(STATE_TICKET_PICK_UP);
    }
}

// 0x001F2FC4
void AcNpcSpMaiko::UpdateStateUnknown21()
{
    if (g_pTrain != NULL) {
        nn::math::VEC3 target(g_pTrain->m_Position.x, g_pTrain->m_Position.y, g_pTrain->m_Position.z);
        target.y += TRAIN_LOOK_Y;
        m_HeadCtrl.LookAtPosition(1, &target, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[0]);
    }
}

// 0x001F3030
void AcNpcSpMaiko::UpdateStateTrainTurn()
{
    g_Unknown951305 = 1;
    if (!m_Action.m_IsInterruptible) {
        return;
    }
    if (g_Unknown951304) {
        ChangeState(STATE_TRAIN_UNKNOWN_16);
    } else {
        m_Action.RequestState0(0, g_Unknown8816A4);
        m_Unknown254B = true;
        ChangeState(STATE_TRAIN_UNKNOWN_15);
    }
}

// 0x001F30AC
void AcNpcSpMaiko::UpdateStateStationUnknown9()
{
    // empty (in the original too)
}

// 0x001F30B0
bool AcNpcSpMaiko::SequenceAfterTalk()
{
    switch (m_SequenceStep) {
    case 0: {
        const nn::math::VEC3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
        if (player != NULL) {
            nn::math::VEC3 position(player->x, player->y, player->z);
            position.z += 32.0f;
            PlayerStartApproachDoorEx(&position, NULL, false, AcPlayer::WALK_KIND_DEFAULT, netgame::PLAYER_NO_MY_NO);
            m_SequenceStep++;
        }
        break;
    }
    case 1:
        RequestState26WithExtra(&m_Action, 0, HumanAnimName::NODOOR_OUT_1, 0);
        m_SequenceStep++;
        return false;
    case 2:
        if (m_Action.m_IsInterruptible) {
            ChangeState(STATE_FOLLOW);
            m_SequenceStep = 0;
            return true;
        }
        break;
    }
    return false;
}

// 0x001F31A4
void AcNpcSpMaiko::BeginStateUnknown5()
{
    m_Timer = 30;
}

// 0x001F31B8
void AcNpcSpMaiko::BeginStateTrainTicket()
{
    if (g_pTrain != NULL) {
        nn::math::VEC3 target = g_pTrain->m_Position;
        m_Action.RequestState2(0, &target, &g_Unknown9547DE, 0, NpcAction::ARRIVE_DISTANCES[1]);
    }
}

// 0x001F321C
void AcNpcSpMaiko::BeginStateStationWait()
{
    m_Flags.Set(10, false);
    m_Action.RequestState0(0, g_Unknown8816A4);
    BitFlag40SetNoTail(&m_Flags, 30, true);
}

// 0x001F3268
void AcNpcSpMaiko::UpdateStateUnknown5()
{
    if (CountDown(m_Timer)) {
        return;
    }
    ChangeState(STATE_TALK);
}

// 0x001F3298
void AcNpcSpMaiko::UpdateStateTrainTicket()
{
    if (g_pTrain == NULL) {
        return;
    }
    nn::math::VEC3 position = nn::math::VEC3(g_pTrain->m_Position) + stage::detail::s_NpcPosition3;
    if (g_Unknown951304) {
        nn::math::VEC3 base = position + s_MaikoHioNode.m_TicketOffset;
        if (GetDistanceXZ(&base, &m_Position) < 10.0f && !m_IsTicketFalling) {
            // the ticket falls out of the train next to her
            m_IsTicketFalling = true;
            m_TicketBase = base;
            m_TicketAngle = 0;
            m_TicketPosition = m_TicketBase;
            m_TicketPosition.y += 16.0f;
            m_pTicket->m_Position = m_TicketPosition;
            m_pTicket->m_IsMatrixFromPosition = true;
            m_pTicket->m_IsVisible = true;
            m_Audio.StartSound(SE_OBJ_STATION_TICKET_FALL);
        }
    }
    if (GetDistanceXZ(&position, &m_Position) < FdInfo::UNIT_WORLD_SIZE_XF * 1.2f) {
        ChangeState(STATE_TRAIN_DOOR);
    }
}

// 0x001F3480
void AcNpcSpMaiko::UpdateStateStationWait()
{
    if (FindNearestPlayer(0, true, false, 128.0f, netgame::PLAYER_NO_INVALID, true, NULL) == netgame::PLAYER_NO_INVALID) {
        u32 angle = *reinterpret_cast<const u32*>(&GetAngleToPlayer(netgame::PLAYER_NO_MY_NO));
        m_Action.RequestState4(0, reinterpret_cast<const s16*>(&angle), &g_Unknown9547E2, 0, g_Unknown8816A4);
    }
    if (PlayerIsEnterConnectionWalk(netgame::PLAYER_NO_MY_NO)) {
        if (netgame::IsMultiPlayer()) {
            m_Action.RequestState0(0, g_Unknown8816A4);
        } else {
            ChangeState(STATE_STATION_UNKNOWN_9);
        }
    }
}

// 0x001F3550
void AcNpcSpMaiko::BeginStateTrainUnknown16()
{
    g_Unknown951305 = 0;
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        SetKatieLetter(player->specialMail, 0x19);
    }
    m_Action.RequestState12(0, 15, g_Unknown8816A4);
    m_Timer2524 = 20;
}

// 0x001F35B8
void AcNpcSpMaiko::BeginStateTicketPickUp()
{
    m_Action.RequestState13(0, HumanAnimName::PICKUP_1, 2, 0.0f, g_Unknown8816A4, 0);
    m_Audio.StartSound(SE_ACT_ITEM_CMN_PICK_UP);
}

// 0x001F3608
void AcNpcSpMaiko::UpdateStateTrainUnknown16()
{
    if (CountDown(m_Timer2524)) {
        return;
    }
    ChangeState(STATE_TICKET_WALK);
}

// 0x001F3638
void AcNpcSpMaiko::UpdateStateTicketPickUp()
{
    if (m_Model.IsAnimFramePassed(10.0f, 0)) {
        // the ticket goes to her left hand
        nn::math::MTX34 matrix;
        m_pModel->GetBoneMatrix(&matrix, m_pModel->m_BoneIndices[HumanModel::BONE_L_HAND], false);
        sead::Matrix34CalcCtr<f32>::copy(m_pTicket->m_Matrix, matrix);
        m_pTicket->m_pFollowed = this;
        m_pTicket->m_FollowedBone = m_pModel->m_BoneIndices[HumanModel::BONE_L_HAND];
        m_IsTicketFalling = false;
    }
    const f32 frame = m_Model.GetAnimFrame(0);
    if (frame >= 11.0f && frame <= 23.0f) {
        // she puts it away
        m_pTicket->m_Scale = 1.0f - (frame - 11.0f) * (1.0f / 12.0f);
    }
    if (m_Model.IsAnimFramePassed(16.0f, 0)) {
        m_Audio.StartSound(SE_ACT_ITEM_CMN_PUT_IN);
    }
    if (m_Action.m_IsInterruptible) {
        m_pTicket->m_IsVisible = false;
        ChangeState(STATE_TICKET_TURN);
    }
}

// 0x001F3760
// (-Ospace: the original saves lr first and calls conditionally)
#pragma push
#pragma Ospace
void AcNpcSpMaiko::StartTrainTicket()
{
    if (s_pInstance != NULL) {
        s_pInstance->ChangeState(STATE_TRAIN_TICKET);
    }
}
#pragma pop

// 0x001F3780
void AcNpcSpMaiko::BeginStateUnknown20()
{
    m_Timer = 15;
}

// 0x001F3794
void AcNpcSpMaiko::UpdateStateUnknown20()
{
    if (g_pTrain != NULL) {
        nn::math::VEC3 target(g_pTrain->m_Position.x, g_pTrain->m_Position.y, g_pTrain->m_Position.z);
        target.y += TRAIN_LOOK_Y;
        m_HeadCtrl.LookAtPosition(1, &target, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[0]);
    }
    if (CountDown(m_Timer)) {
        return;
    }
    ChangeState(STATE_UNKNOWN_21);
}

// 0x001F3850
// (-Ospace: the original saves lr first and calls conditionally)
#pragma push
#pragma Ospace
void AcNpcSpMaiko::StartUnknown10()
{
    if (s_pInstance != NULL) {
        s_pInstance->ChangeState(STATE_UNKNOWN_10);
    }
}
#pragma pop

// 0x001F3960
void AcNpcSpMaiko::WalkToDemoStructure()
{
    const u8 structure = GetStructureOfActorId(GetEntranceStructureActorId(), STRC_UNIT_MAP_STAGE);
    if (structure != 252) {
        nn::math::VEC3 position;
        GetStructureUnitPosition(&position, structure);
        math::Angle16 angle = {0};
        const math::Angle16& ref = angle;
        vf_0xB8(11, &position, ref);
    }
}

// 0x001F39B8
void AcNpcSpMaiko::BeginStateStopFollow()
{
    if (BsNpcMgr::s_pInstance->m_GuardOwner == this) {
        BsNpcMgr::s_pInstance->ReleaseGuardOwner(this);
        g_Byte0x951155 = 0;
    }
    m_Unknown2520 = false;
    m_Action.RequestState0(0, g_Unknown8816A4);
}

// 0x001F3A20
void AcNpcSpMaiko::BeginStateUnknown10()
{
    nn::math::VEC3 target = stage::detail::s_NpcPosition0;
    target.z += 48.0f;
    m_Flags.Set(2, false);
    m_Flags.Set(1, false);
    m_Flags.Set(3, false);
    m_Action.RequestState9(0, &target, &g_Unknown9547DE, 0, NpcAction::ARRIVE_DISTANCES[1]);
}

// 0x001F3ABC
void AcNpcSpMaiko::BeginStateIdle()
{
    m_Action.RequestState0(0, g_Unknown8816A4);
    m_Recept.m_Unknown275 = 0;
}

// 0x001F3AF0
void AcNpcSpMaiko::UpdateStateStopFollow()
{
    // empty (in the original too)
}

// 0x001F3AF4
void AcNpcSpMaiko::UpdateStateUnknown10()
{
    nn::math::VEC3 target = stage::detail::s_NpcPosition0;
    target.z += 48.0f;
    if (GetDistanceXZ(&target, &m_Position) < 5.0f) {
        ChangeState(STATE_UNKNOWN_11);
    }
}

// 0x001F3B5C
void AcNpcSpMaiko::UpdateStateIdle()
{
    // empty (in the original too)
}

// 0x0030427C
// (notailcall: the original calls it and returns, also where the call is the last thing a function does)
__attribute__((notailcall)) void AcNpcSpMaiko::ChangeState(u32 state)
{
    m_State = state;
    (this->*s_States[state].begin)();
}

// The Thumb part of AcNpcSpMaiko (Katie): the steps of the initialization and the finalization.
#pragma thumb

// 0x001098AD
bool AcNpcSpMaiko::StartInitialize()
{
    if (!AcNpcSp::StartInitialize()) {
        return false;
    }
    return true;
}

// 0x00109825
oml::framework::Result AcNpcSpMaiko::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    const oml::framework::Result result = AcNpc::UpdateInitialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (m_pTicket == NULL) {
        const BsGeneralObj::Param param(HeapInit::s_pStageHeap, "Other/ticket.bcres", NULL, 0);
        m_pTicket = static_cast<BsGeneralObj*>(BsGeneralObj::Create(this, &param, NULL, NULL));
        if (m_pTicket != NULL) {
            m_pTicket->m_IsVisible = false;
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00109791
bool AcNpcSpMaiko::EndInitialize()
{
    if (!AcNpcSp::EndInitialize()) {
        return false;
    }
    if (stage::GetCurrent() == stage::NAME_STATION) {
        m_Unknown2520 = true;
        m_IsFollowing = true;
        ChangeState(STATE_STATION_WALK);
    } else if (Func2FC0D0()->isMaikoFollowing) {
        // she followed the player through the change of the stage
        if (stage::GetPrevious() == stage::NAME_STATION) {
            m_Unknown2520 = true;
            WalkToDemoStructure();
            m_Action.RequestState27(0);
            ChangeState(STATE_UNKNOWN_5);
        }
    } else {
        ChangeState(STATE_WANDER);
    }
    s_pInstance = this;
    Func3040C0(true);
    m_Flags.Set(28, true);
    m_Flags.Set(30, true);
    return true;
}

// 0x001098BD
oml::framework::Result AcNpcSpMaiko::UpdateFinalize()
{
    const oml::framework::Result result = AcNpc::UpdateFinalize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (!m_Model.vf_0x2C()) {
        return oml::framework::RESULT_RETRY;
    }
    if (netgame::IsMultiPlayer()) {
        Func2FC0D0()->isMaikoFollowing = false;
    } else {
        Func2FC0D0()->isMaikoFollowing = m_IsFollowing;
    }
    if (BsNpcMgr::s_pInstance->m_GuardOwner == this) {
        BsNpcMgr::s_pInstance->ReleaseGuardOwner(this);
        g_Byte0x951155 = 0;
    }
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

#pragma arm
