#include "Ac/dAcNpc.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcPlayer.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "Camera/camera_Api.h"
#include "demo/demo_Extern.h"
#include "Npc/dNpcModelBase.h"
#include "Npc/dNpcTalkRecept.h"
#include "Npc/npc_Extern.h"
#include "script/dFlowSystem.h"
#include "script/dTalkSystem.h"

namespace {
// the priority and the divisors of the head for the look of a talk
const u8 LOOK_PRIORITY = 1;
const s16 LOOK_DIVISOR = 4;
// the states of NpcAction the talk waits for
const u8 ACTION_TURN = 4;
const u8 ACTION_EMOTICON = 12;
} // namespace

// 0x009548AC
NpcTalkRecept::TalkCtrl::StateFuncs NpcTalkRecept::TalkCtrl::s_States[STATE_NUM] = {
    {&TalkCtrl::BeginPrepareTurn, &TalkCtrl::UpdatePrepareTurn},
    {&TalkCtrl::BeginPrepare, &TalkCtrl::UpdatePrepare},
    {&TalkCtrl::BeginTalkTurn, &TalkCtrl::UpdateTalkTurn},
    {&TalkCtrl::BeginTalk, &TalkCtrl::UpdateTalk},
};

// 0x009548EC
NpcTalkRecept::TalkCtrl::StateFuncs NpcTalkRecept::TalkCtrl::s_Looks[LOOK_KIND_NUM] = {
    {&TalkCtrl::BeginLookHead, &TalkCtrl::UpdateLookHead},
    {&TalkCtrl::BeginLookBody, &TalkCtrl::UpdateLookBody},
};

// the camera looks at the NPC, the music gets quieter
DECOMP_ALWAYS_INLINE void NpcTalkRecept::TalkCtrl::BeginCamera()
{
    if (m_IsCameraKept) {
        return;
    }
    NpcTalkRecept* owner = m_pOwner;
    const nn::math::VEC3* position = static_cast<const nn::math::VEC3*>(owner->m_pNpc->vf_0x5C());
    if (position != NULL) {
        camera::FocusOn(position);
    }
    if (owner->m_Flags.Test(FLAG_USE_BGM_MIX) && !owner->m_Flags.Test(FLAG_BGM_MIX)) {
        audio::bgm::GetTrackMixer()->AddMix(audio::bgm::TrackMixer::MIX_UNKNOWN_34);
        owner->m_Flags.Set(FLAG_BGM_MIX, true);
    }
}

// a NPC of the talk still plays an emotion
DECOMP_ALWAYS_INLINE bool NpcTalkRecept::TalkCtrl::IsEmoticonRunning() const
{
    NpcTalkRecept* owner = m_pOwner;
    bool isRunning = false;
    for (s32 i = 0; i < owner->GetMemberNum(); i++) {
        NpcTalkRecept* member = owner->GetMember(i);
        if (member != NULL && member->m_pNpc->m_Action.m_State == ACTION_EMOTICON &&
            !member->m_pNpc->m_Action.m_IsInterruptible) {
            isRunning = true;
        }
    }
    return isRunning;
}

// the talk ends when the check agrees
DECOMP_ALWAYS_INLINE void NpcTalkRecept::TalkCtrl::WaitEndCheck()
{
    if (m_pEndCheck != NULL && !m_pEndCheck->invoke()) {
        return;
    }
    m_pEndCheck = NULL;
    End();
}

// whom the NPC looks at (npc: NULL for the player; false: nobody)
DECOMP_ALWAYS_INLINE bool NpcTalkRecept::TalkCtrl::FindLookTarget(AcNpc** npc, DemoActor** actor) const
{
    *npc = NULL;
    *actor = NULL;
    switch (m_LookTarget) {
    case 0:
    case 1:
    case 2: {
        NpcTalkRecept* leader = m_pOwner->m_pLeader;
        if (leader == NULL) {
            return false;
        }
        if (static_cast<u32>(leader->m_Partners.GetNum()) > m_LookTarget) {
            NpcTalkRecept* partner = leader->m_Partners.m_pBegin[m_LookTarget];
            if (partner == NULL) {
                return false;
            }
            *npc = partner->m_pNpc;
        }
        *actor = *npc;
        break;
    }
    case LOOK_TARGET_LEADER: {
        NpcTalkRecept* leader = m_pOwner->m_pLeader;
        if (leader == NULL) {
            return false;
        }
        *npc = leader->m_pNpc;
        *actor = *npc;
        break;
    }
    case LOOK_TARGET_PLAYER:
        *actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
        break;
    }
    return *actor != NULL;
}

// the head looks at npc (NULL: the own player)
DECOMP_ALWAYS_INLINE void NpcTalkRecept::TalkCtrl::LookHead(AcNpc* npc)
{
    if (npc != NULL) {
        m_pOwner->m_pNpc->m_HeadCtrl.LookAtActor(LOOK_PRIORITY, npc, LOOK_DIVISOR, LOOK_DIVISOR);
    } else {
        m_pOwner->m_pNpc->m_HeadCtrl.LookAtPlayerNo(LOOK_PRIORITY, netgame::PLAYER_NO_MY_NO, LOOK_DIVISOR, LOOK_DIVISOR);
    }
}

DECOMP_ALWAYS_INLINE bool NpcTalkRecept::TalkCtrl::PrepareInline(bool isWait)
{
    ApplyNextState();
    if (m_NextState != STATE_NONE) {
        return false;
    }
    m_NextState = STATE_PREPARE;
    m_TurnStep = g_Unknown9547E2;
    m_Angle = m_pOwner->m_pNpc->m_Rotation.y.value;
    m_IsWait = isWait;
    return true;
}

DECOMP_ALWAYS_INLINE bool NpcTalkRecept::TalkCtrl::PrepareTurnInline(const DemoActor* player, s16 step)
{
    ApplyNextState();
    if (m_NextState != STATE_NONE) {
        return false;
    }
    m_NextState = STATE_PREPARE_TURN;
    m_TurnStep = step;
    m_Angle = m_pOwner->m_pNpc->GetAngleTo(player).value;
    m_IsWait = true;
    return true;
}

DECOMP_ALWAYS_INLINE void NpcTalkRecept::Release()
{
    m_Unknown20D = false;
    m_Flags.Set(FLAG_UNKNOWN_1, true);
    m_Flags.Set(FLAG_UNKNOWN_3, false);
    m_pNpc->vf_0x128();
    m_pNpc->m_Audio.Func20B2C4(false);
    m_pHook = NULL;
    m_pHookRecept = NULL;
}

// 0x00239EEC (name is ours)
void NpcTalkRecept::TalkCtrl::BeginTalk()
{
    if (m_IsWait) {
        m_pOwner->m_pNpc->m_Action.RequestState0(0, m_MorphFrames);
    }
    BeginCamera();
    m_pOwner->StartMessages();
    m_Phase = 0;
}

// 0x00239F90 (name is ours)
void NpcTalkRecept::TalkCtrl::BeginTalkTurn()
{
    m_pOwner->m_pNpc->m_Action.RequestState4(0, &m_Angle, &m_TurnStep, 0, g_Unknown8816A4);
    BeginCamera();
    m_Phase = 0;
}

// 0x0023A030 (name is ours)
void NpcTalkRecept::TalkCtrl::UpdateTalk()
{
    switch (m_Phase) {
    case 0:
        UpdateMessages(1, 2);
        break;
    case 1:
        if (IsEmoticonRunning()) {
            break;
        }
        m_Phase = 2;
        // fall through
    case 2:
        WaitEndCheck();
        break;
    }
}

// 0x0023A130 (name is ours)
void NpcTalkRecept::TalkCtrl::UpdateTalkTurn()
{
    switch (m_Phase) {
    case 0: {
        AcNpc* npc = m_pOwner->m_pNpc;
        if (m_Angle == static_cast<s16>(npc->m_Rotation.y.value) && npc->m_Action.m_State == ACTION_TURN &&
            npc->m_Action.m_IsInterruptible) {
            npc->m_Action.RequestState0(0, m_MorphFrames);
            m_pOwner->StartMessages();
            m_Phase = 1;
        }
        break;
    }
    case 1:
        UpdateMessages(2, 3);
        break;
    case 2:
        if (IsEmoticonRunning()) {
            break;
        }
        m_Phase = 3;
        // fall through
    case 3:
        WaitEndCheck();
        break;
    }
}

// 0x0023A28C (name is ours)
bool NpcTalkRecept::TalkCtrl::StartTalk(bool isWait)
{
    ApplyNextState();
    if (m_NextState != STATE_NONE) {
        return false;
    }
    m_NextState = STATE_TALK;
    m_TurnStep = g_Unknown9547E2;
    m_Angle = m_pOwner->m_pNpc->m_Rotation.y.value;
    m_IsWait = isWait;
    return true;
}

// 0x0023A2E0 (name is ours)
bool NpcTalkRecept::TalkCtrl::StartTalkTurn(const DemoActor* player, s16 step)
{
    ApplyNextState();
    if (m_NextState != STATE_NONE) {
        return false;
    }
    m_NextState = STATE_TALK_TURN;
    m_TurnStep = step;
    m_Angle = m_pOwner->m_pNpc->GetAngleTo(player).value;
    m_IsWait = true;
    return true;
}

// 0x0023A338 (name is ours)
void NpcTalkRecept::TalkCtrl::BeginLookBody()
{
    m_IsLooking = false;
    UpdateLookBody();
}

// 0x0023A344 (name is ours)
void NpcTalkRecept::TalkCtrl::UpdateLookBody()
{
    if (m_IsLooking ||
        (m_pOwner->m_pNpc->m_Action.m_State == ACTION_TURN && !m_pOwner->m_pNpc->m_Action.m_IsInterruptible)) {
        return;
    }
    AcNpc* npc;
    DemoActor* actor;
    if (!FindLookTarget(&npc, &actor)) {
        return;
    }
    m_IsLooking = true;
    LookHead(npc);
    const math::Angle16 angle = m_pOwner->m_pNpc->GetAngleTo(actor);
    const s16 target = angle.value;
    m_pOwner->m_pNpc->m_Action.RequestState4(0, &target, &g_Unknown9548A6, 0, g_Unknown8816A4);
}

// 0x0023A4B8 (name is ours)
void NpcTalkRecept::TalkCtrl::BeginPrepare()
{
    m_pOwner->m_pNpc->m_Action.RequestState0(0, m_MorphFrames);
    m_State = STATE_READY;
}

// 0x0023A4E4 (name is ours)
void NpcTalkRecept::TalkCtrl::BeginPrepareTurn()
{
    m_pOwner->m_pNpc->m_Action.RequestState4(0, &m_Angle, &m_TurnStep, 0, g_Unknown8816A4);
    m_Phase = 0;
}

// 0x0023A524 (name is ours)
void NpcTalkRecept::TalkCtrl::UpdatePrepare()
{
    m_IsLookEnabled = true;
}

// 0x0023A530 (name is ours)
void NpcTalkRecept::TalkCtrl::UpdatePrepareTurn()
{
    AcNpc* npc = m_pOwner->m_pNpc;
    if (npc->m_Action.m_State == ACTION_TURN && npc->m_Action.m_IsInterruptible) {
        npc->m_Action.RequestState0(0, m_MorphFrames);
        m_Phase = 0;
        m_State = STATE_READY;
        m_IsLookEnabled = true;
    } else if (m_State == STATE_READY) {
        m_IsLookEnabled = true;
    }
}

// 0x0023A594 (name is ours)
void NpcTalkRecept::TalkCtrl::BeginLookHead()
{
    m_IsLooking = false;
    UpdateLookHead();
}

// 0x0023A5A0 (name is ours)
void NpcTalkRecept::TalkCtrl::UpdateLookHead()
{
    if (m_IsLooking ||
        (m_pOwner->m_pNpc->m_Action.m_State == ACTION_TURN && !m_pOwner->m_pNpc->m_Action.m_IsInterruptible)) {
        return;
    }
    AcNpc* npc;
    DemoActor* actor;
    if (!FindLookTarget(&npc, &actor)) {
        return;
    }
    m_IsLooking = true;
    LookHead(npc);
    // a NPC that sits does not turn
    NpcModelBase* model = m_pOwner->m_pNpc->vf_0xF4();
    if (model != NULL && (model->m_Flags & NpcModelBase::FLAG_UPPER_BODY) &&
        IsChairWaitAnim(model->m_AnimIds[HumanModel::ANIM_SLOT_BODY])) {
        return;
    }
    const s16 angle = m_pOwner->m_pNpc->GetAngleTo(actor).value;
    AcNpc* self = m_pOwner->m_pNpc;
    const s16 diff = angle - self->m_Rotation.y.value;
    if (diff > g_Unknown869488) {
        const s16 target = angle - g_Unknown869488;
        self->m_Action.RequestState4(0, &target, &g_Unknown9548A6, 0, g_Unknown8816A4);
    } else if (diff < -g_Unknown869488) {
        const s16 target = angle + g_Unknown869488;
        self->m_Action.RequestState4(0, &target, &g_Unknown9548A6, 0, g_Unknown8816A4);
    }
}

// 0x0023A7BC (name is ours)
bool NpcTalkRecept::TalkCtrl::Prepare(bool isWait)
{
    return PrepareInline(isWait);
}

// 0x0023A810 (name is ours)
bool NpcTalkRecept::TalkCtrl::PrepareTurn(const DemoActor* player, s16 step)
{
    return PrepareTurnInline(player, step);
}

// 0x0023A864 (name is ours)
void NpcTalkRecept::TalkCtrl::Update()
{
    if (m_pStartCheck != NULL) {
        if (!m_pStartCheck->invoke()) {
            return;
        }
        if (m_pOwner->m_pNpc->IsFlag(AcNpc::FLAG_UNKNOWN_5)) {
            m_pOwner->m_TalkCtrl.PrepareInline(true);
        } else {
            DemoActor* player = PlayerGetActorEntry(m_pOwner->m_TalkPlayer, false);
            m_pOwner->m_TalkCtrl.PrepareTurnInline(player, g_Unknown9547E2);
        }
        m_pOwner->vf_0xFC();
        m_pStartCheck = NULL;
        m_IsStartWaiting = false;
    }
    ApplyNextState();
    if (m_State < STATE_NUM) {
        (this->*s_States[m_State].update)();
    }
    if (m_IsLookEnabled && m_LookKind < LOOK_KIND_NUM) {
        (this->*s_Looks[m_LookKind].update)();
    }
}

// 0x0023A9FC (name is ours)
bool NpcTalkRecept::TalkCtrl::EndEmoticons()
{
    bool isRunning = false;
    AcNpc* npc = m_pOwner->m_pNpc;
    if (npc->m_Action.m_State == ACTION_EMOTICON && !npc->m_Action.m_IsInterruptible) {
        npc->m_Action.RequestState12(0, 0, g_Unknown8816A4);
        isRunning = true;
    }
    NpcTalkRecept** end = m_pOwner->m_Partners.m_pEnd;
    for (NpcTalkRecept** it = m_pOwner->m_Partners.m_pBegin; it != end; ++it) {
        if (*it == NULL) {
            continue;
        }
        AcNpc* partner = (*it)->m_pNpc;
        if (partner->m_Action.m_State == ACTION_EMOTICON && !partner->m_Action.m_IsInterruptible) {
            partner->m_Action.RequestState12(0, 0, g_Unknown8816A4);
            isRunning = true;
        }
    }
    return isRunning;
}

// 0x0023AAAC (name is ours)
void NpcTalkRecept::TalkCtrl::End()
{
    if (!m_IsCameraKeptAtEnd) {
        camera::EndState();
    }
    NpcTalkRecept* owner = m_pOwner;
    if (owner->m_Flags.Test(FLAG_BGM_MIX)) {
        audio::bgm::GetTrackMixer()->RemoveMix(audio::bgm::TrackMixer::MIX_UNKNOWN_34);
        owner->m_Flags.Set(FLAG_BGM_MIX, false);
    }
    m_IsCameraKept = false;
    m_IsCameraKeptAtEnd = false;
    m_Unknown16 = false;
    m_pOwner->m_Flags.Set(FLAG_USE_BGM_MIX, true);
    m_pOwner->Release();
    m_pOwner->m_pLeader = NULL;
    NpcTalkRecept** end = m_pOwner->m_Partners.m_pEnd;
    for (NpcTalkRecept** it = m_pOwner->m_Partners.m_pBegin; it != end; ++it) {
        (*it)->Release();
        TalkCtrl* ctrl = &(*it)->m_TalkCtrl;
        ctrl->m_NextState = STATE_RESET;
        ctrl->ApplyNextState();
        (*it)->m_pLeader = NULL;
    }
    m_pOwner->m_Partners.Clear();
    m_pOwner->m_pSpeaker = NULL;
    m_pOwner->m_pLookRecept = NULL;
    m_pStartCheck = NULL;
    m_IsStartWaiting = false;
    m_pOwner->vf_0x110();
    m_Phase = 0;
    m_State = STATE_NONE;
}

// 0x0023AC3C (name is ours)
void NpcTalkRecept::TalkCtrl::ApplyNextState()
{
    if (m_NextState < STATE_NUM && m_State >= STATE_NUM) {
        m_State = m_NextState;
        m_Phase = 0;
        (this->*s_States[m_NextState].begin)();
        m_NextState = STATE_NONE;
    } else if (m_NextState == STATE_RESET && m_State >= STATE_NUM) {
        m_NextState = STATE_NONE;
        m_Phase = 0;
        m_State = STATE_NONE;
    }
}

// 0x0023ACCC (name is ours)
void NpcTalkRecept::TalkCtrl::UpdateMessages(u8 emoticonPhase, u8 checkPhase)
{
    if (m_pOwner->ITalkRecept::m_pOwner == NULL) {
        return;
    }
    NpcTalkRecept* owner = m_pOwner;
    if ((owner->IFlowRecept::m_pOwner != NULL && !owner->IFlowRecept::m_pOwner->IsFinished()) || owner->m_IsStarted ||
        owner->m_pHook != NULL ||
        (owner->ITalkRecept::m_pOwner != NULL && !owner->ITalkRecept::m_pOwner->IsFinished())) {
        m_IsLookEnabled = true;
        m_pOwner->m_IsStarted = false;
        return;
    }
    m_pOwner->vf_0x130();
    if (EndEmoticons()) {
        m_Phase = emoticonPhase;
        return;
    }
    if (m_pEndCheck != NULL) {
        m_Phase = checkPhase;
        return;
    }
    End();
}

// 0x00714620 (name is ours)
bool NpcTalkRecept::TalkCtrl::IsActive() const
{
    return (m_pStartCheck != NULL && m_IsStartWaiting) || m_NextState < STATE_NUM || m_State != STATE_NONE;
}
