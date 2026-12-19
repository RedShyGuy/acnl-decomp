#include "Player/dPlayerApi.h"
#include "Ac/dAcNpc.h"
#include "Ac/dAcPlayer.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Bs/dBsHandItem.h"
#include "Bs/dBsStrcMgr.h"
#include "Camera/dCameraBase.h"
#include "demo/demo_Extern.h"
#include "field/dFdInfo.h"
#include "Human/dHumanAnimName.h"
#include "Item/item_Api.h"
#include "Npc/dNpcModelBase.h"
#include "Npc/dNpcTalkRecept.h"
#include "Npc/npc_Extern.h"
#include "Other/dProcMgr.h"
#include "Other/dSeadParticle.h"
#include "Particle/dParticleId.h"
#include "script/dTalkSystem.h"
#include "sead/seadMathCalcCommon.h"
#include "Sound/dSoundLabel.h"
#include "Sound/sound_Extern.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvMail.h"

#include <cmath>

namespace {
// the states of NpcAction the hand-over tests
const u8 ACTION_WAIT = 0;
const u8 ACTION_TURN = 4;
const u8 ACTION_WEAR = 17;
// the NPC turns when its angle differs more than this
const s32 TURN_ANGLE = 0x100;
// the frames after which a NPC that walks nearer gives up
const u16 WALK_FRAMES_MAX = 120;
// the distance of the two that hand the item over, in units
const f32 HAND_OVER_UNITS = 1.5f;

// the part of AcNpcSpSecretaryPlantTree (ModulePrologue) that the planting of the tree sets (meaning unknown)
struct SecretaryPlantTreeView
{
    u8 _0000[0x2671];
    bool m_Unknown2671;
};

// a request with NpcAction::m_Unknown554 set: the NPC plays the animation / plays it backwards / waits
DECOMP_ALWAYS_INLINE void PlayAnim(AcNpc* npc, u16 animId)
{
    npc->m_Action.m_Unknown554 = 1;
    npc->m_Action.RequestState13(0, animId, 2, 0.0f, g_Unknown8816A4, 0);
    npc->m_Action.m_Unknown554 = 0;
}

DECOMP_ALWAYS_INLINE void PlayAnimReverse(AcNpc* npc, u16 animId)
{
    npc->m_Action.m_Unknown554 = 1;
    npc->m_Action.RequestState14(0, animId, 2, 0.0f, g_Unknown8816A4, 0);
    npc->m_Action.m_Unknown554 = 0;
}

DECOMP_ALWAYS_INLINE void PlayWait(AcNpc* npc)
{
    npc->m_Action.m_Unknown554 = 1;
    npc->m_Action.RequestState0(0, g_Unknown8816A4);
    npc->m_Action.m_Unknown554 = 0;
}

// the NPC shows the item
DECOMP_ALWAYS_INLINE void PlayShow(AcNpc* npc, u16 animId, const SvFgName& item)
{
    npc->m_Action.m_Unknown554 = 1;
    npc->m_Action.RequestState13(0, animId, 2, 0.0f, g_Unknown8816A4, 0);
    u32 soundId = SE_ACT_ITEM_CMN_SHOW;
    if (item.GetModelID() == item::MODEL_ID_MONEYBAG) {
        soundId = SE_ACT_ITEM_CMN_SHOW_MONEY;
    }
    npc->m_Audio.StartSound(soundId);
    npc->m_Action.m_Unknown554 = 0;
}

DECOMP_ALWAYS_INLINE void SetHandState(AcNpc* npc, u8 state)
{
    BsHandItem::s_pInstance->SetState(netgame::GetMyPlayerNo(), npc, state);
}

DECOMP_ALWAYS_INLINE u8 GetHandState()
{
    return BsHandItem::s_pInstance->GetState(netgame::GetMyPlayerNo());
}

// the second NPC of the item in the hand
DECOMP_ALWAYS_INLINE AcNpc* GetHandNpc2()
{
    return BsHandItem::s_pInstance->GetNpc2(netgame::GetMyPlayerNo());
}

// the NPC of the partner of the event (NULL: none)
DECOMP_ALWAYS_INLINE AcNpc* GetPartner(const NpcTalkRecept* owner, const NpcTalkRecept::Event* event)
{
    const u32 index = event->GetPartner();
    if (static_cast<u32>(owner->m_Partners.GetNum()) > index) {
        NpcTalkRecept* partner = owner->m_Partners.m_pBegin[index];
        if (partner != NULL) {
            return partner->m_pNpc;
        }
    }
    return NULL;
}

// the NPC that gives the item to the player
DECOMP_ALWAYS_INLINE AcNpc* GetGiver(const NpcTalkRecept* owner, const NpcTalkRecept::Event* event)
{
    if (event->GetTarget() == NpcTalkRecept::Event::TARGET_FROM_PARTNER) {
        return GetPartner(owner, event);
    }
    return owner->m_pNpc;
}

DECOMP_ALWAYS_INLINE const nn::math::VEC3& GetPosition(const Actor* actor)
{
    return static_cast<const nn::math::VEC3&>(actor->m_Position);
}

// the part of the way from center to actor that lies within the distance of a hand-over (out: the way)
DECOMP_ALWAYS_INLINE f32 CalcNearRatio(nn::math::VEC3* out, const Actor* actor, const Actor* center)
{
    sead::Vector3CalcCtr<f32>::sub(*out, GetPosition(actor), GetPosition(center));
    return FdInfo::UNIT_WORLD_SIZE_XF * HAND_OVER_UNITS / std::sqrt(out->x * out->x + out->y * out->y + out->z * out->z);
}

// the way becomes the position within the distance
DECOMP_ALWAYS_INLINE void MakeNearPosition(nn::math::VEC3* out, const Actor* center, f32 ratio)
{
    sead::Vector3CalcCtr<f32>::multScalar(*out, *out, ratio);
    sead::Vector3CalcCtr<f32>::add(*out, *out, GetPosition(center));
}

// npc turns by angle to the other one (false: it already looks there)
DECOMP_ALWAYS_INLINE bool TurnBy(AcNpc* npc, s16 angle)
{
    if (angle >= -TURN_ANGLE && angle <= TURN_ANGLE) {
        return false;
    }
    npc->m_Action.m_Unknown554 = 1;
    const s16 target = npc->m_Rotation.y.value + angle;
    npc->m_Action.RequestState4(0, &target, &g_Unknown9547E2, 0, g_Unknown8816A4);
    npc->m_Action.m_Unknown554 = 0;
    return true;
}

// npc looks at the own player / at other; the angle it has to turn
DECOMP_ALWAYS_INLINE s16 LookAtPlayer(AcNpc* npc)
{
    s16 angle = 0;
    const AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player != NULL) {
        angle = npc->GetAngleTo(player).value - npc->m_Rotation.y.value;
        npc->m_HeadCtrl.LookAtPlayerNo(1, netgame::PLAYER_NO_MY_NO, HumanModel::s_HeadDivisors[0],
                                       HumanModel::s_HeadDivisors[0]);
    }
    return angle;
}

DECOMP_ALWAYS_INLINE s16 LookAtNpc(AcNpc* npc, AcNpc* other)
{
    s16 angle = 0;
    if (other != NULL) {
        angle = npc->GetAngleTo(other).value - npc->m_Rotation.y.value;
        npc->m_HeadCtrl.LookAtActor(1, other, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[0]);
    }
    return angle;
}
} // namespace

// 0x0095490C
NpcTalkRecept::ItemCtrl::StateFuncs NpcTalkRecept::ItemCtrl::s_States[STATE_NUM] = {
    {&ItemCtrl::BeginPlayerPass, &ItemCtrl::UpdatePlayerPass},
    {&ItemCtrl::BeginPlayerReceive, &ItemCtrl::UpdatePlayerReceive},
    {&ItemCtrl::BeginPlayerPutAway, &ItemCtrl::UpdatePlayerPutAway},
    {&ItemCtrl::BeginNpcPass, &ItemCtrl::UpdateNpcPass},
    {&ItemCtrl::BeginNpcReceive, &ItemCtrl::UpdateNpcReceive},
    {&ItemCtrl::BeginNpcReceiveFromPartner, &ItemCtrl::UpdateNpcReceiveFromPartner},
    {&ItemCtrl::BeginNpcPutAway, &ItemCtrl::UpdateNpcPutAway},
    {&ItemCtrl::BeginNpcEat, &ItemCtrl::UpdateNpcEat},
    {&ItemCtrl::BeginNpcGiveBack, &ItemCtrl::UpdateNpcGiveBack},
    {&ItemCtrl::BeginNpcWear, &ItemCtrl::UpdateNpcWear},
    {&ItemCtrl::BeginPartnerReceive, &ItemCtrl::UpdatePartnerReceive},
    {&ItemCtrl::BeginPartnerPutAway, &ItemCtrl::UpdatePartnerPutAway},
    {&ItemCtrl::BeginPartnerEat, &ItemCtrl::UpdatePartnerEat},
    {&ItemCtrl::BeginPlayerPassMail, &ItemCtrl::UpdatePlayerPassMail},
    {&ItemCtrl::BeginPlayerReceiveMail, &ItemCtrl::UpdatePlayerReceiveMail},
    {&ItemCtrl::BeginPlayerPutAwayMail, &ItemCtrl::UpdatePlayerPutAwayMail},
    {&ItemCtrl::BeginNpcPutDownMail, &ItemCtrl::UpdateNpcPutDownMail},
    {&ItemCtrl::BeginNpcReceiveMail, &ItemCtrl::UpdateNpcReceiveMail},
    {&ItemCtrl::BeginNpcPutAwayMail, &ItemCtrl::UpdateNpcPutAwayMail},
    {&ItemCtrl::BeginNpcTakeOutMail, &ItemCtrl::UpdateNpcTakeOutMail},
    {&ItemCtrl::BeginPartnerReceiveMail, &ItemCtrl::UpdatePartnerReceiveMail},
    {&ItemCtrl::BeginPartnerPutAwayMail, &ItemCtrl::UpdatePartnerPutAwayMail},
    {&ItemCtrl::BeginPartnerPass, &ItemCtrl::UpdatePartnerPass},
    {&ItemCtrl::BeginNpcTowel, &ItemCtrl::UpdateNpcTowel},
    {&ItemCtrl::BeginNpcCoffee, &ItemCtrl::UpdateNpcCoffee},
    {&ItemCtrl::BeginPlayerPlant, &ItemCtrl::UpdatePlayerPlant},
};

DECOMP_ALWAYS_INLINE void NpcTalkRecept::ItemCtrl::SetItemInline(const SvFgName& item, u8 wrap)
{
    m_Item = item;
    m_Wrap = wrap;
}

// the item that was kept for later
DECOMP_ALWAYS_INLINE void NpcTalkRecept::ItemCtrl::TakeNextItem()
{
    SetItemInline(m_NextItem, m_NextWrap);
    m_NextItem = SvFgName::s_Empty;
    m_NextWrap = BsHandItem::Item::WRAP_NONE;
}

DECOMP_ALWAYS_INLINE void NpcTalkRecept::ItemCtrl::SetDefaultItem(SvFgName::ID item)
{
    if (m_Item.IsEmpty()) {
        SetItemInline(SvFgName(item), BsHandItem::Item::WRAP_NONE);
    }
}

DECOMP_ALWAYS_INLINE void NpcTalkRecept::ItemCtrl::UpdateIsFish()
{
    m_IsFish = m_Item.GetKind() == item::KIND_FISH || m_Item.GetKind() == item::KIND_DIVE_FISH;
}

DECOMP_ALWAYS_INLINE void NpcTalkRecept::ItemCtrl::ResetStep()
{
    m_Timer = 0;
    m_Step = 0;
}

DECOMP_ALWAYS_INLINE void NpcTalkRecept::ItemCtrl::NextStep()
{
    m_Step++;
    m_Timer = 0;
}

// the item appears between npc and the player / between npc and npc2
DECOMP_ALWAYS_INLINE void NpcTalkRecept::ItemCtrl::StartHand(AcNpc* npc, u8 state, f32 scale, u8 holdKind)
{
    BsHandItem::s_pInstance->Start(netgame::GetMyPlayerNo(), &m_Item, npc, state, scale, holdKind, m_pDrawer);
    BsHandItem::s_pInstance->SetWrap(netgame::GetMyPlayerNo(), npc, m_Wrap);
}

DECOMP_ALWAYS_INLINE void NpcTalkRecept::ItemCtrl::StartHand2(AcNpc* npc, AcNpc* npc2, u8 state, u8 holdKind)
{
    BsHandItem::s_pInstance->StartNpcToNpc(netgame::GetMyPlayerNo(), &m_Item, npc, npc2, state, 1.0f, holdKind, m_pDrawer);
    BsHandItem::s_pInstance->SetWrap(netgame::GetMyPlayerNo(), npc, m_Wrap);
}

DECOMP_ALWAYS_INLINE u8 NpcTalkRecept::ItemCtrl::GetHoldKind() const
{
    return m_IsFish ? BsHandItem::Item::HOLD_KIND_FISH : BsHandItem::Item::HOLD_KIND_FRONT;
}

DECOMP_ALWAYS_INLINE u32 NpcTalkRecept::ItemCtrl::GetPlayerKind() const
{
    return m_IsFish ? PLAYER_TRANS_KIND_FISH : PLAYER_TRANS_KIND_ITEM;
}

// the player takes the item that the NPC has put down (true: done)
DECOMP_ALWAYS_INLINE bool NpcTalkRecept::ItemCtrl::UpdatePlayerPickUp(AcNpc* npc)
{
    m_Timer++;
    bool isDone = true;
    if (!PlayerIsTalk(netgame::PLAYER_NO_MY_NO)) {
        isDone = false;
        if (m_Timer == 13) {
            SetHandState(npc, BsHandItem::Item::STATE_TO_PLAYER);
        } else if (m_Timer == 21) {
            SetHandState(npc, BsHandItem::Item::STATE_PLAYER_VANISH);
        }
    }
    if (npc->m_Action.m_State != ACTION_WAIT) {
        if (!npc->m_pModel->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            return false;
        }
        PlayWait(npc);
    }
    return isDone;
}

// 0x00231F5C (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginNpcWear(NpcTalkRecept* owner, const Event*)
{
    ResetStep();
    AcNpc* npc = owner->m_pNpc;
    npc->m_Action.RequestState17(0, &m_Item);
    SetHandState(npc, BsHandItem::Item::STATE_NPC_VANISH);
    return true;
}

// 0x00231FA8 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdateNpcWear(NpcTalkRecept* owner, const Event*)
{
    AcNpc* npc = owner->m_pNpc;
    if (m_Step == 0 && npc->m_Action.m_State == ACTION_WEAR && npc->m_Action.m_IsInterruptible) {
        npc->m_Action.RequestState0(0, g_Unknown8816A4);
        m_IsItemDone = true;
        return true;
    }
    return false;
}

// 0x00232008 (name is ours)
void NpcTalkRecept::ItemCtrl::SetState(u32 state, NpcTalkRecept* owner, const Event* event)
{
    if ((this->*s_States[state].begin)(owner, event)) {
        m_State = state;
    }
}

// 0x0023205C (name is ours)
void NpcTalkRecept::ItemCtrl::SetWrap(NpcTalkRecept* owner, u8 wrap)
{
    AcNpc* npc = owner->m_pNpc;
    m_Wrap = wrap;
    BsHandItem::s_pInstance->SetWrap(netgame::GetMyPlayerNo(), npc, wrap);
}

// 0x00232090 (name is ours)
void NpcTalkRecept::ItemCtrl::SetItem(NpcTalkRecept* owner, const SvFgName* item, u8 wrap)
{
    AcNpc* npc = owner->m_pNpc;
    SetItemInline(*item, wrap);
    BsHandItem::s_pInstance->SetItem(netgame::GetMyPlayerNo(), npc, item, wrap);
}

// 0x002320DC (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginNpcReceive(NpcTalkRecept* owner, const Event*)
{
    ResetStep();
    AcNpc* npc = owner->m_pNpc;
    const AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player != NULL) {
        nn::math::VEC3 position;
        const f32 ratio = CalcNearRatio(&position, npc, player);
        if (ratio >= 1.0f || npc->m_Flags.Test(AcNpc::FLAG_UNKNOWN_18)) {
            m_Step = 1;
            m_Timer = 0;
            PlayAnim(npc, m_IsFish ? HumanAnimName::TRANS_RECEIVE1 : HumanAnimName::TRANS_RECEIVE_1);
        } else {
            MakeNearPosition(&position, player, ratio);
            npc->m_Action.m_Unknown554 = 1;
            npc->m_Action.RequestState1(0, &position, &g_Unknown9547DC, 0, NpcAction::ARRIVE_DISTANCES[0]);
            npc->m_Action.m_Unknown554 = 0;
        }
    }
    return true;
}

// 0x00232228 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdateNpcReceive(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    HumanModel* model = npc->m_pModel;
    switch (m_Step) {
    case 0:
        if (!npc->m_Action.m_IsInterruptible) {
            m_Timer++;
            if (m_Timer <= WALK_FRAMES_MAX) {
                break;
            }
        }
        m_Timer = 0;
        m_Step = 1;
        PlayAnim(npc, m_IsFish ? HumanAnimName::TRANS_RECEIVE1 : HumanAnimName::TRANS_RECEIVE_1);
        break;
    case 1:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            m_Step++;
            SetHandState(npc, BsHandItem::Item::STATE_TO_NPC);
        }
        break;
    case 2:
        if (GetHandState() == BsHandItem::Item::STATE_NPC_HOLD) {
            NextStep();
            PlayAnim(npc, m_IsFish ? HumanAnimName::TRANS_RECEIVE2 : HumanAnimName::TRANS_RECEIVE_2);
            if (event->GetTarget() == Event::TARGET_EXCHANGE) {
                PlayWait(GetPartner(owner, event));
            } else {
                PlayerStartTalkOrRest(true);
            }
        }
        break;
    case 3:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            if (event->IsHold()) {
                PlayAnim(npc, m_IsFish ? HumanAnimName::TRANS_RECEIVE_WAIT1 : HumanAnimName::TRANS_RECEIVE_WAIT_1);
                SetHandState(npc, BsHandItem::Item::STATE_NPC_HOLD_NEAR);
                return true;
            }
            SetState(STATE_NPC_PUT_AWAY, owner, event);
        }
        break;
    }
    return false;
}

// 0x002324D8 (name is ours)
s32 NpcTalkRecept::ItemCtrl::PutAwayPartner(NpcTalkRecept* owner, u32 partner, u32, BsHandItem::Drawer* drawer)
{
    Event event(Event::KIND_NPC_PUT_AWAY);
    event.SetTarget(Event::TARGET_PARTNER);
    event.SetPartner(partner);
    return Update(owner, &event, drawer);
}

// 0x00232510 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginNpcPass(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    switch (event->kind) {
    case Event::KIND_SELL:
        SetItemInline(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_1_000_BELLS)), BsHandItem::Item::WRAP_NONE);
        break;
    case Event::KIND_NPC_PASS_MAIL:
        SetDefaultItem(static_cast<SvFgName::ID>(SvFgName::NAME_MAIL_SPRITE));
        break;
    case Event::KIND_BUY:
    case Event::KIND_EXCHANGE:
        if (event->GetTarget() != Event::TARGET_EXCHANGE) {
            TakeNextItem();
        }
        break;
    }
    const u32 target = event->GetTarget();
    const s16 angle = target == Event::TARGET_PARTNER || target == Event::TARGET_EXCHANGE ? LookAtNpc(npc, GetHandNpc2())
                                                                                         : LookAtPlayer(npc);
    if (TurnBy(npc, angle)) {
        m_Step = 0;
    } else {
        UpdateIsFish();
        PlayAnim(npc, m_IsFish ? HumanAnimName::TRANS_PASS1 : HumanAnimName::TRANS_PASS_1);
        m_Step = 1;
    }
    return true;
}

// 0x002327C8 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginPlayerReceive(NpcTalkRecept* owner, const Event* event)
{
    ResetStep();
    const nn::math::VEC3* target = NULL;
    nn::math::VEC3 position;
    const AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (!owner->m_Flags.Test(FLAG_PLAYER_STAYS) && player != NULL) {
        const AcNpc* npc = GetGiver(owner, event);
        const f32 ratio = CalcNearRatio(&position, player, npc);
        if (ratio < 0.9f) {
            MakeNearPosition(&position, npc, ratio);
            target = &position;
        }
    }
    PlayerStartTransactionReceive(GetPlayerKind(), target);
    return true;
}

// 0x002328F4 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginPartnerReceive(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    AcNpc* partner = GetPartner(owner, event);
    if (partner == NULL) {
        return false;
    }
    m_Timer = 0;
    nn::math::VEC3 position;
    const f32 ratio = CalcNearRatio(&position, partner, npc);
    if (ratio >= 1.0f || npc->m_Flags.Test(AcNpc::FLAG_UNKNOWN_18)) {
        ResetStep();
        PlayAnim(partner, m_IsFish ? HumanAnimName::TRANS_RECEIVE1 : HumanAnimName::TRANS_RECEIVE_1);
    } else {
        ResetStep();
        MakeNearPosition(&position, npc, ratio);
        partner->m_Action.m_Unknown554 = 1;
        partner->m_Action.RequestState1(0, &position, &g_Unknown9547DC, 0, NpcAction::ARRIVE_DISTANCES[0]);
        partner->m_Action.m_Unknown554 = 0;
    }
    return true;
}

// 0x00232A78 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdateNpcPass(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    HumanModel* model = npc->m_pModel;
    switch (m_Step) {
    case 0:
        if (!npc->m_Action.HasRequest() && npc->m_Action.m_State == ACTION_TURN && npc->m_Action.m_IsInterruptible) {
            UpdateIsFish();
            PlayAnim(npc, m_IsFish ? HumanAnimName::TRANS_PASS1 : HumanAnimName::TRANS_PASS_1);
            m_Step++;
        }
        break;
    case 1:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            PlayAnim(npc, m_IsFish ? HumanAnimName::TRANS_PASS2 : HumanAnimName::TRANS_PASS_2);
            npc->m_Audio.StartSound(SE_ACT_ITEM_CMN_PUT_OUT);
            m_Step++;
        }
        break;
    case 2:
        if (model->IsAnimFramePassed(HumanModel::ANIM_SLOT_BODY, 0.0f)) {
            const u32 target = event->GetTarget();
            if (target == Event::TARGET_PARTNER || target == Event::TARGET_EXCHANGE) {
                AcNpc* partner = GetPartner(owner, event);
                if (partner == NULL) {
                    break;
                }
                StartHand2(npc, partner, BsHandItem::Item::STATE_NPC_APPEAR, GetHoldKind());
            } else {
                StartHand(npc, BsHandItem::Item::STATE_NPC_APPEAR, 1.0f, GetHoldKind());
            }
            PlayShow(npc, m_IsFish ? HumanAnimName::TRANS_PASS3 : HumanAnimName::TRANS_PASS_3, m_Item);
            m_Step++;
        }
        break;
    case 3:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            PlayAnim(npc, m_IsFish ? HumanAnimName::TRANS_PASS_WAIT1 : HumanAnimName::TRANS_PASS_WAIT_1);
            const u32 target = event->GetTarget();
            if (target == Event::TARGET_PARTNER || target == Event::TARGET_EXCHANGE) {
                if (GetHandNpc2() != NULL) {
                    SetState(STATE_PARTNER_RECEIVE, owner, event);
                    break;
                }
            } else if (target == Event::TARGET_NOBODY) {
                m_Step++;
                return true;
            } else if (PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false) != NULL) {
                SetState(STATE_PLAYER_RECEIVE, owner, event);
                break;
            }
            m_Step++;
        }
        break;
    }
    return false;
}

// 0x00232EA0 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdatePlayerReceive(NpcTalkRecept* owner, const Event* event)
{
    switch (m_Step) {
    case 0: {
        AcNpc* npc = owner->m_pNpc;
        const AcNpc* giver = GetGiver(owner, event);
        if (PlayerIsTransactionReceive1Done()) {
            NextStep();
            SetHandState(npc, BsHandItem::Item::STATE_TO_PLAYER);
        } else {
            const nn::math::VEC3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
            if (player != NULL) {
                BsHandItem::s_pInstance->SetPlane(netgame::GetMyPlayerNo(), npc, &GetPosition(giver), player);
            }
        }
        break;
    }
    case 1:
        if (GetHandState() == BsHandItem::Item::STATE_PLAYER_HOLD) {
            NextStep();
            PlayerStartTransactionReceive2(GetPlayerKind());
        }
        break;
    case 2:
        if (PlayerIsTransactionReceive2Done()) {
            PlayWait(GetGiver(owner, event));
            if ((event->kind == Event::KIND_NPC_PASS || event->kind == Event::KIND_NPC_GIVE_BACK) && event->IsHold()) {
                return true;
            }
            SetState(STATE_PLAYER_PUT_AWAY, owner, event);
        }
        break;
    }
    return false;
}

// 0x002330BC (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdatePartnerReceive(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    AcNpc* partner = GetPartner(owner, event);
    if (partner == NULL) {
        return false;
    }
    HumanModel* model = partner->m_pModel;
    switch (m_Step) {
    case 0:
        if (!partner->m_Action.m_IsInterruptible) {
            m_Timer++;
            if (m_Timer <= WALK_FRAMES_MAX) {
                BsHandItem::s_pInstance->SetPlane(netgame::GetMyPlayerNo(), npc, &GetPosition(npc), &GetPosition(partner));
                break;
            }
        }
        m_Timer = 0;
        m_Step = 1;
        PlayAnim(partner, m_IsFish ? HumanAnimName::TRANS_RECEIVE1 : HumanAnimName::TRANS_RECEIVE_1);
        break;
    case 1:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            m_Step++;
            SetHandState(npc, BsHandItem::Item::STATE_TO_NPC2);
        }
        break;
    case 2:
        if (GetHandState() == BsHandItem::Item::STATE_NPC2_HOLD) {
            NextStep();
            PlayAnim(partner, m_IsFish ? HumanAnimName::TRANS_RECEIVE2 : HumanAnimName::TRANS_RECEIVE_2);
            PlayWait(npc);
        }
        break;
    case 3:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            if (event->IsHold()) {
                PlayAnim(partner, m_IsFish ? HumanAnimName::TRANS_RECEIVE_WAIT1 : HumanAnimName::TRANS_RECEIVE_WAIT_1);
                SetHandState(npc, BsHandItem::Item::STATE_NPC2_HOLD_NEAR);
                return true;
            }
            SetState(STATE_PARTNER_PUT_AWAY, owner, event);
        }
        break;
    }
    return false;
}

// 0x00233394 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginNpcPutAway(NpcTalkRecept* owner, const Event*)
{
    AcNpc* npc = owner->m_pNpc;
    PlayAnim(npc, m_IsFish ? HumanAnimName::TRANS_PUTAWAY1 : HumanAnimName::TRANS_PUTAWAY_1);
    SetHandState(npc, BsHandItem::Item::STATE_NPC_VANISH);
    return true;
}

// 0x00233414 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginNpcReceiveMail(NpcTalkRecept* owner, const Event*)
{
    ResetStep();
    PlayAnim(owner->m_pNpc, HumanAnimName::MAIL_RECEIVE_1);
    return true;
}

// 0x00233468 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginNpcGiveBack(NpcTalkRecept* owner, const Event*)
{
    ResetStep();
    AcNpc* npc = owner->m_pNpc;
    PlayAnimReverse(npc, m_IsFish ? HumanAnimName::TRANS_RECEIVE2 : HumanAnimName::TRANS_RECEIVE_2);
    SetHandState(npc, BsHandItem::Item::STATE_NPC_HOLD);
    return true;
}

// 0x002334EC (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdateNpcPutAway(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    HumanModel* model = npc->m_pModel;
    if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
        m_Count++;
        if ((event->kind == Event::KIND_BUY || event->kind == Event::KIND_SELL || event->kind == Event::KIND_EXCHANGE) &&
            m_Count < 2) {
            SetState(STATE_NPC_PASS, owner, event);
            return false;
        }
        PlayWait(npc);
        m_IsItemDone = true;
        return true;
    }
    if (model->IsAnimFramePassed(HumanModel::ANIM_SLOT_BODY, 9.0f)) {
        npc->m_Audio.StartSound(SE_ACT_ITEM_CMN_PUT_IN);
    }
    return false;
}

// 0x002335D4 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdateNpcReceiveMail(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    HumanModel* model = npc->m_pModel;
    switch (m_Step) {
    case 0:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            m_Step++;
            SetHandState(npc, BsHandItem::Item::STATE_TO_NPC);
        }
        break;
    case 1:
        if (GetHandState() == BsHandItem::Item::STATE_NPC_HOLD) {
            NextStep();
            PlayAnim(npc, HumanAnimName::MAIL_RECEIVE_2);
        }
        break;
    case 2:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            SetState(STATE_NPC_PUT_AWAY_MAIL, owner, event);
        }
        break;
    }
    return false;
}

// 0x00233714 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdateNpcGiveBack(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    HumanModel* model = npc->m_pModel;
    if (m_Step == 0 && model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
        PlayAnim(npc, m_IsFish ? HumanAnimName::TRANS_PASS_WAIT1 : HumanAnimName::TRANS_PASS_WAIT_1);
        if (PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false) != NULL) {
            SetState(STATE_PLAYER_RECEIVE, owner, event);
        } else {
            m_Step++;
        }
    }
    return false;
}

// 0x002337D8 (name is ours)
s32 NpcTalkRecept::ItemCtrl::PassToPartner(NpcTalkRecept* owner, bool isHold, u32 partner, u32, BsHandItem::Drawer* drawer)
{
    Event event(Event::KIND_NPC_PASS);
    event.SetHold(isHold);
    event.SetTarget(Event::TARGET_PARTNER);
    event.SetPartner(partner);
    return Update(owner, &event, drawer);
}

// 0x00233838 (name is ours)
s32 NpcTalkRecept::ItemCtrl::ExchangeWithPartner(NpcTalkRecept* owner, u32 partner, u32, BsHandItem::Drawer* drawer)
{
    Event event(Event::KIND_EXCHANGE);
    event.SetTarget(Event::TARGET_EXCHANGE);
    event.SetPartner(partner);
    return Update(owner, &event, drawer);
}

// 0x00233870 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginPlayerPass(NpcTalkRecept* owner, const Event* event)
{
    switch (event->kind) {
    case Event::KIND_BUY:
        m_NextItem = m_Item;
        m_NextWrap = m_Wrap;
        SetItemInline(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_1_000_BELLS)), BsHandItem::Item::WRAP_NONE);
        break;
    case Event::KIND_PLAYER_PASS_MAIL:
        SetDefaultItem(static_cast<SvFgName::ID>(SvFgName::NAME_MAIL_SPRITE));
        break;
    }
    if (m_Item.IsEmpty() && !owner->IsSeveralSelected() && !owner->GetSelectedItem()->IsEmpty()) {
        const SvFgName* item = owner->GetSelectedItem();
        SetItemInline(*item, owner->GetSelectedAppearance());
    }
    UpdateIsFish();
    ResetStep();
    PlayerStartTransactionPass(GetPlayerKind(), &m_Item);
    return true;
}

// 0x002339E8 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginPartnerPass(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* partner = GetPartner(owner, event);
    switch (event->kind) {
    case Event::KIND_SELL:
        SetItemInline(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_1_000_BELLS)), BsHandItem::Item::WRAP_NONE);
        break;
    case Event::KIND_NPC_PASS_MAIL:
        SetDefaultItem(static_cast<SvFgName::ID>(SvFgName::NAME_MAIL_SPRITE));
        break;
    case Event::KIND_BUY:
    case Event::KIND_EXCHANGE:
        TakeNextItem();
        break;
    }
    const s16 angle = event->kind == Event::KIND_EXCHANGE && event->GetTarget() == Event::TARGET_EXCHANGE
                          ? LookAtNpc(partner, owner->m_pNpc)
                          : LookAtPlayer(partner);
    if (TurnBy(partner, angle)) {
        m_Step = 0;
    } else {
        UpdateIsFish();
        PlayAnim(partner, m_IsFish ? HumanAnimName::TRANS_PASS1 : HumanAnimName::TRANS_PASS_1);
        m_Step = 1;
    }
    return true;
}

// 0x00233C9C (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdatePlayerPass(NpcTalkRecept* owner, const Event* event)
{
    switch (m_Step) {
    case 0:
        if (PlayerIsTransactionPassItemShown()) {
            NextStep();
            AcNpc* npc = owner->m_pNpc;
            if (event->GetTarget() == Event::TARGET_PARTNER) {
                AcNpc* partner = GetPartner(owner, event);
                if (partner != NULL) {
                    StartHand2(npc, partner, BsHandItem::Item::STATE_PLAYER_APPEAR, GetHoldKind());
                }
            } else {
                StartHand(npc, BsHandItem::Item::STATE_PLAYER_APPEAR, 1.0f, GetHoldKind());
            }
        }
        break;
    case 1:
        m_Timer++;
        if (m_Timer > 30) {
            m_Step = 2;
            m_Timer = 0;
        }
        break;
    case 2:
        if (PlayerIsTransactionPassDone()) {
            if (event->GetVariant() == Event::VARIANT_PUT_DOWN) {
                NextStep();
                SetHandState(owner->m_pNpc, BsHandItem::Item::STATE_TO_FREE);
            } else if (event->GetTarget() == Event::TARGET_PARTNER) {
                SetState(STATE_PARTNER_RECEIVE, owner, event);
            } else {
                SetState(STATE_NPC_RECEIVE, owner, event);
            }
        }
        break;
    // (the player has put the item down: the NPC takes it)
    case 3:
        if (GetHandState() == BsHandItem::Item::STATE_FREE) {
            NextStep();
            PlayerStartTalkOrRest(true);
        }
        break;
    case 4:
        m_Timer++;
        if (m_Timer > 10) {
            m_Timer = 0;
            m_Step = 5;
            PlayAnim(owner->m_pNpc, m_IsFish ? HumanAnimName::TRANS_RECEIVE1 : HumanAnimName::TRANS_RECEIVE_1);
        }
        break;
    case 5: {
        AcNpc* npc = owner->m_pNpc;
        if (npc->m_pModel->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            NextStep();
            SetHandState(npc, BsHandItem::Item::STATE_TO_NPC);
        }
        break;
    }
    case 6:
        if (GetHandState() == BsHandItem::Item::STATE_NPC_HOLD) {
            NextStep();
            PlayAnim(owner->m_pNpc, m_IsFish ? HumanAnimName::TRANS_RECEIVE2 : HumanAnimName::TRANS_RECEIVE_2);
        }
        break;
    case 7:
        if (owner->m_pNpc->m_pModel->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            SetState(STATE_NPC_PUT_AWAY, owner, event);
        }
        break;
    }
    return false;
}

// 0x002340B8 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdatePartnerPass(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    AcNpc* partner = GetPartner(owner, event);
    if (partner == NULL) {
        return false;
    }
    HumanModel* model = partner->m_pModel;
    switch (m_Step) {
    case 0:
        if (!partner->m_Action.HasRequest() && partner->m_Action.m_State == ACTION_TURN &&
            partner->m_Action.m_IsInterruptible) {
            UpdateIsFish();
            PlayAnim(partner, m_IsFish ? HumanAnimName::TRANS_PASS1 : HumanAnimName::TRANS_PASS_1);
            m_Step++;
        }
        break;
    case 1:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            PlayAnim(partner, m_IsFish ? HumanAnimName::TRANS_PASS2 : HumanAnimName::TRANS_PASS_2);
            partner->m_Audio.StartSound(SE_ACT_ITEM_CMN_PUT_OUT);
            m_Step++;
        }
        break;
    case 2:
        if (model->IsAnimFramePassed(HumanModel::ANIM_SLOT_BODY, 0.0f)) {
            StartHand2(npc, partner, BsHandItem::Item::STATE_NPC2_APPEAR, GetHoldKind());
            const nn::math::VEC3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
            if (player != NULL) {
                BsHandItem::s_pInstance->SetPlane(netgame::GetMyPlayerNo(), npc, &GetPosition(partner), player);
            }
            PlayShow(partner, m_IsFish ? HumanAnimName::TRANS_PASS3 : HumanAnimName::TRANS_PASS_3, m_Item);
            m_Step++;
        }
        break;
    case 3:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            PlayAnim(partner, m_IsFish ? HumanAnimName::TRANS_PASS_WAIT1 : HumanAnimName::TRANS_PASS_WAIT_1);
            if (event->kind == Event::KIND_EXCHANGE && event->GetTarget() == Event::TARGET_EXCHANGE) {
                SetState(STATE_NPC_RECEIVE, owner, event);
            } else if (PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false) != NULL) {
                SetState(STATE_PLAYER_RECEIVE, owner, event);
            } else {
                m_Step++;
            }
        }
        break;
    }
    return false;
}

// 0x00234450 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginNpcEat(NpcTalkRecept* owner, const Event*)
{
    AcNpc* npc = owner->m_pNpc;
    PlayAnim(npc, HumanAnimName::TRANS_EAT_1);
    npc->m_Audio.StartSound(SE_ACT_EAT);
    HumanModel* model = npc->m_pModel;
    nn::math::MTX34 matrix;
    model->GetBoneMatrix(&matrix, model->m_BoneIndices[HumanModel::BONE_MOUTH], false);
    SeadParticle::StartMatrix(&m_Particle, PARTICLE_CGU_NPC_BEV_EAT, &matrix, SeadParticle::GROUP_DEFAULT);
    SetHandState(npc, BsHandItem::Item::STATE_NPC_MOUTH);
    return true;
}

// 0x0023450C (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginPlayerPutAway(NpcTalkRecept* owner, const Event*)
{
    PlayerStartTransactionPutaway(GetPlayerKind(), true);
    ResetStep();
    SetHandState(owner->m_pNpc, BsHandItem::Item::STATE_PLAYER_VANISH);
    return true;
}

// 0x00234564 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginPartnerPutAway(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    AcNpc* partner = GetPartner(owner, event);
    if (partner == NULL) {
        return false;
    }
    PlayAnim(partner, m_IsFish ? HumanAnimName::TRANS_PUTAWAY1 : HumanAnimName::TRANS_PUTAWAY_1);
    SetHandState(npc, BsHandItem::Item::STATE_NPC2_VANISH);
    return true;
}

// 0x00234630 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginNpcPutDownMail(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    if (event->kind == Event::KIND_NPC_PASS_MAIL) {
        SetDefaultItem(static_cast<SvFgName::ID>(SvFgName::NAME_MAIL_SPRITE));
    }
    const s16 angle =
        event->GetTarget() == Event::TARGET_PARTNER ? LookAtNpc(npc, GetHandNpc2()) : LookAtPlayer(npc);
    if (TurnBy(npc, angle)) {
        m_Step = 0;
    } else {
        PlayAnim(npc, HumanAnimName::TRANS_PASS_1);
        m_Step = 1;
    }
    m_IsFish = false;
    return true;
}

// 0x00234814 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginPlayerReceiveMail(NpcTalkRecept*, const Event*)
{
    ResetStep();
    PlayerStartTransactionReceive(PLAYER_TRANS_KIND_MAIL, NULL);
    return true;
}

// 0x00234834 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginPartnerReceiveMail(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* partner = GetPartner(owner, event);
    if (partner == NULL) {
        return false;
    }
    ResetStep();
    PlayAnim(partner, HumanAnimName::MAIL_RECEIVE_1);
    return true;
}

// 0x002348D0 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdateNpcEat(NpcTalkRecept* owner, const Event*)
{
    AcNpc* npc = owner->m_pNpc;
    HumanModel* model = npc->m_pModel;
    if (m_Particle.GetEmitterSet() != NULL) {
        nn::math::MTX34 matrix;
        model->GetBoneMatrix(&matrix, model->m_BoneIndices[HumanModel::BONE_MOUTH], false);
        m_Particle.SetMatrix(&matrix);
    }
    if (!model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
        return false;
    }
    m_Count++;
    PlayWait(npc);
    m_IsItemDone = true;
    return true;
}

// 0x00234984 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdatePlayerPutAway(NpcTalkRecept* owner, const Event* event)
{
    m_Timer++;
    if (m_Step == 0 && PlayerIsTalk(netgame::PLAYER_NO_MY_NO)) {
        m_Count++;
        if (event->kind == Event::KIND_BUY && m_Count == 1) {
            SetState(STATE_PLAYER_PASS, owner, event);
            return false;
        }
        m_IsItemDone = true;
        return true;
    }
    return false;
}

// 0x00234A04 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdatePartnerPutAway(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* partner = GetPartner(owner, event);
    if (partner == NULL) {
        return false;
    }
    HumanModel* model = partner->m_pModel;
    if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
        m_Count++;
        if (event->GetTarget() == Event::TARGET_EXCHANGE &&
            (event->kind == Event::KIND_BUY || event->kind == Event::KIND_SELL || event->kind == Event::KIND_EXCHANGE) &&
            m_Count < 2) {
            SetState(STATE_PARTNER_PASS, owner, event);
            return false;
        }
        PlayWait(partner);
        m_IsItemDone = true;
        return true;
    }
    if (model->IsAnimFramePassed(HumanModel::ANIM_SLOT_BODY, 9.0f)) {
        partner->m_Audio.StartSound(SE_ACT_ITEM_CMN_PUT_IN);
    }
    return false;
}

// 0x00234B40 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdateNpcPutDownMail(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    HumanModel* model = npc->m_pModel;
    switch (m_Step) {
    case 0:
        if (!npc->m_Action.HasRequest() && npc->m_Action.m_State == ACTION_TURN && npc->m_Action.m_IsInterruptible) {
            PlayAnim(npc, HumanAnimName::TRANS_PASS_1);
            m_Step++;
        }
        break;
    case 1:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            PlayAnim(npc, HumanAnimName::TRANS_PASS_2);
            npc->m_Audio.StartSound(SE_ACT_ITEM_CMN_PUT_OUT);
            m_Step++;
        }
        break;
    case 2:
        if (model->IsAnimFramePassed(HumanModel::ANIM_SLOT_BODY, 0.0f)) {
            StartHand(npc, BsHandItem::Item::STATE_NPC_APPEAR, 1.0f, BsHandItem::Item::HOLD_KIND_FRONT);
            PlayShow(npc, HumanAnimName::TRANS_PASS_3, m_Item);
            m_Timer = 0;
            m_Step++;
        }
        break;
    case 3:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            m_Timer++;
            if (m_Timer > 5) {
                PlayAnim(npc, m_IsFish ? HumanAnimName::TRANS_PASS_WAIT1 : HumanAnimName::TRANS_PASS_WAIT_1);
                SetHandState(npc, BsHandItem::Item::STATE_TO_FREE);
                m_Timer = 0;
                m_Step++;
            }
        }
        break;
    case 4:
        if (GetHandState() == BsHandItem::Item::STATE_FREE) {
            m_Timer++;
            if (m_Timer > 10) {
                PlayWait(npc);
                if (event->GetTarget() == Event::TARGET_PARTNER) {
                    if (GetHandNpc2() != NULL) {
                        SetState(STATE_PARTNER_RECEIVE_MAIL, owner, event);
                        return false;
                    }
                    m_Step++;
                } else {
                    PlayerStartTransactionReceive(PLAYER_TRANS_KIND_ITEM, NULL);
                    NextStep();
                }
            }
        }
        break;
    case 5:
        if (PlayerIsTransactionReceive1Done()) {
            NextStep();
            SetHandState(npc, BsHandItem::Item::STATE_TO_PLAYER);
        }
        break;
    case 6:
        if (GetHandState() == BsHandItem::Item::STATE_PLAYER_HOLD) {
            NextStep();
            PlayerStartTransactionReceive2(PLAYER_TRANS_KIND_ITEM);
        }
        break;
    case 7:
        if (PlayerIsTransactionReceive2Done()) {
            SetState(STATE_PLAYER_PUT_AWAY, owner, event);
        }
        break;
    }
    return false;
}

// 0x00234FA0 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdatePlayerReceiveMail(NpcTalkRecept* owner, const Event* event)
{
    switch (m_Step) {
    case 0:
        if (PlayerIsTransactionReceive1Done()) {
            NextStep();
            SetHandState(owner->m_pNpc, BsHandItem::Item::STATE_TO_PLAYER);
        }
        break;
    case 1:
        if (GetHandState() == BsHandItem::Item::STATE_PLAYER_HOLD) {
            NextStep();
            PlayerStartTransactionReceive2(PLAYER_TRANS_KIND_MAIL);
        }
        break;
    case 2:
        if (PlayerIsTransactionReceive2Done()) {
            if (event->kind == Event::KIND_NPC_PASS && event->IsHold()) {
                return true;
            }
            SetState(STATE_PLAYER_PUT_AWAY_MAIL, owner, event);
        }
        break;
    }
    return false;
}

// 0x002350C4 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdatePartnerReceiveMail(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    AcNpc* partner = GetPartner(owner, event);
    if (partner == NULL) {
        return false;
    }
    HumanModel* model = partner->m_pModel;
    switch (m_Step) {
    case 0:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            m_Step++;
            SetHandState(npc, BsHandItem::Item::STATE_TO_NPC2);
        }
        break;
    case 1:
        if (GetHandState() == BsHandItem::Item::STATE_NPC2_HOLD) {
            NextStep();
            PlayAnim(partner, HumanAnimName::MAIL_RECEIVE_2);
        }
        break;
    case 2:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            if (event->IsHold()) {
                PlayAnim(partner, HumanAnimName::TRANS_RECEIVE_WAIT_1);
                SetHandState(npc, BsHandItem::Item::STATE_NPC2_HOLD_NEAR);
                return true;
            }
            SetState(STATE_PARTNER_PUT_AWAY, owner, event);
        }
        break;
    }
    return false;
}

// 0x002352C4 (name is ours)
s32 NpcTalkRecept::ItemCtrl::PassFromPartner(NpcTalkRecept* owner, u32 partner, u32, BsHandItem::Drawer* drawer)
{
    Event event(Event::KIND_NPC_PASS);
    event.SetTarget(Event::TARGET_FROM_PARTNER);
    event.SetPartner(partner);
    return Update(owner, &event, drawer);
}

// 0x002352FC (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginNpcPutAwayMail(NpcTalkRecept* owner, const Event*)
{
    AcNpc* npc = owner->m_pNpc;
    PlayAnim(npc, HumanAnimName::MAIL_PUTAWAY_1);
    SetHandState(npc, BsHandItem::Item::STATE_NPC_VANISH);
    return true;
}

// 0x0023536C (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginNpcTakeOutMail(NpcTalkRecept* owner, const Event* event)
{
    if (event->kind == Event::KIND_NPC_TAKE_OUT_MAIL || event->kind == Event::KIND_NPC_PASS_MAIL) {
        SetDefaultItem(static_cast<SvFgName::ID>(SvFgName::NAME_MAIL_SPRITE));
    }
    ResetStep();
    PlayAnimReverse(owner->m_pNpc, HumanAnimName::MAIL_PUTAWAY_1);
    return true;
}

// 0x00235418 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdateNpcPutAwayMail(NpcTalkRecept* owner, const Event*)
{
    AcNpc* npc = owner->m_pNpc;
    HumanModel* model = npc->m_pModel;
    if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
        PlayWait(npc);
        m_IsItemDone = true;
        return true;
    }
    if (model->IsAnimFramePassed(HumanModel::ANIM_SLOT_BODY, 15.0f)) {
        npc->m_Audio.StartSound(SE_ACT_ITEM_CMN_PUT_IN);
    }
    return false;
}

// 0x002354B4 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdateNpcTakeOutMail(NpcTalkRecept* owner, const Event*)
{
    AcNpc* npc = owner->m_pNpc;
    HumanModel* model = npc->m_pModel;
    switch (m_Step) {
    case 0:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            PlayAnimReverse(npc, HumanAnimName::MAIL_RECEIVE_2);
            NextStep();
        } else if (model->IsAnimFramePassed(HumanModel::ANIM_SLOT_BODY, 9.0f)) {
            StartHand(npc, BsHandItem::Item::STATE_NPC_APPEAR, 1.0f, BsHandItem::Item::HOLD_KIND_HAND);
            npc->m_Audio.StartSound(SE_ACT_ITEM_CMN_PUT_OUT);
        }
        break;
    case 1:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            NextStep();
            SetHandState(npc, BsHandItem::Item::STATE_TO_FREE);
        }
        break;
    case 2:
        if (GetHandState() == BsHandItem::Item::STATE_FREE) {
            PlayAnimReverse(npc, HumanAnimName::MAIL_RECEIVE_1);
            PlayerStartTransactionMail();
            NextStep();
        }
        break;
    case 3:
        return UpdatePlayerPickUp(npc);
    }
    return false;
}

// 0x002357AC (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginNpcCoffee(NpcTalkRecept* owner, const Event*)
{
    SetDefaultItem(static_cast<SvFgName::ID>(SvFgName::NAME_COFFEE));
    ResetStep();
    PlayAnim(owner->m_pNpc, HumanAnimName::PGE_PASS_1);
    return true;
}

// 0x00235844 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginPlayerPlant(NpcTalkRecept* owner, const Event*)
{
    m_IsFish = false;
    ResetStep();
    BsHandItem::s_pInstance->SetHoldKind(netgame::GetMyPlayerNo(), owner->m_pNpc, BsHandItem::Item::HOLD_KIND_BODY);
    PlayerStartCeremonyTreePut(NULL, NULL, 0);
    return true;
}

// 0x00235894 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdateNpcCoffee(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    HumanModel* model = npc->m_pModel;
    switch (m_Step) {
    case 0:
        if (model->m_AnimIds[HumanModel::ANIM_SLOT_BODY] == HumanAnimName::PGE_PASS_1) {
            if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
                m_Step++;
            } else if (model->IsAnimFramePassed(HumanModel::ANIM_SLOT_BODY, 7.0f)) {
                StartHand(npc, BsHandItem::Item::STATE_NPC_HOLD, 0.8f, BsHandItem::Item::HOLD_KIND_HAND);
            } else if (model->IsAnimFramePassed(HumanModel::ANIM_SLOT_BODY, 33.0f)) {
                SetHandState(npc, BsHandItem::Item::STATE_TO_FREE);
            }
        }
        break;
    case 1:
        if (GetHandState() == BsHandItem::Item::STATE_FREE) {
            npc->m_Anims.waitId = HumanAnimName::PGE_WAIT_2;
            PlayWait(npc);
            npc->m_Rotation.y.value += 0x4000;
            npc->m_PrevRotation.y = npc->m_Rotation.y;
            if (event->GetTarget() == Event::TARGET_PARTNER) {
                if (GetHandNpc2() != NULL) {
                    SetState(STATE_PARTNER_RECEIVE_MAIL, owner, event);
                    return false;
                }
                m_Step++;
            } else {
                PlayerStartTransactionMail();
                NextStep();
            }
        }
        break;
    case 2:
        return UpdatePlayerPickUp(npc);
    }
    return false;
}

// 0x00235BB0 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdatePlayerPlant(NpcTalkRecept* owner, const Event*)
{
    HumanModel* player = PlayerGetHumanModel(netgame::PLAYER_NO_MY_NO);
    AcNpc* npc = owner->m_pNpc;
    BsStrcMgr* strcMgr = BsStrcMgr::s_InitState == BsStrcMgr::INIT_STATE_READY ? BsStrcMgr::s_pInstance : NULL;
    switch (m_Step) {
    case 0:
        if (player->IsAnimFramePassed(HumanModel::ANIM_SLOT_BODY, 40.0f)) {
            SetHandState(npc, BsHandItem::Item::STATE_TO_FREE);
            m_Step++;
        }
        break;
    case 1:
        if (GetHandState() == BsHandItem::Item::STATE_FREE && strcMgr != NULL) {
            strcMgr->Func6DD878();
            if (npc != NULL && npc->m_Index == PROC_AC_NPC_SP_SECRETARY_PLANT_TREE) {
                reinterpret_cast<SecretaryPlantTreeView*>(npc)->m_Unknown2671 = true;
            }
            m_Step++;
        }
        break;
    case 2:
        if (player->IsAnimFramePassed(HumanModel::ANIM_SLOT_BODY, 70.0f)) {
            if (strcMgr != NULL) {
                strcMgr->Func6DCD74();
            }
            m_Step++;
        }
        break;
    case 3:
        if (PlayerIsTalk(netgame::PLAYER_NO_MY_NO)) {
            return true;
        }
        break;
    }
    return false;
}

// 0x00235D24 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginNpcReceiveFromPartner(NpcTalkRecept* owner, const Event*)
{
    ResetStep();
    PlayAnim(owner->m_pNpc, m_IsFish ? HumanAnimName::TRANS_RECEIVE1 : HumanAnimName::TRANS_RECEIVE_1);
    return true;
}

// 0x00235D88 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginPartnerEat(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    AcNpc* partner = GetPartner(owner, event);
    if (partner == NULL) {
        return false;
    }
    PlayAnim(partner, HumanAnimName::TRANS_EAT_1);
    partner->m_Audio.StartSound(SE_ACT_EAT);
    SetHandState(npc, BsHandItem::Item::STATE_NPC2_VANISH_LATE);
    return true;
}

// 0x00235E60 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginPlayerPassMail(NpcTalkRecept*, const Event* event)
{
    if (event->kind == Event::KIND_PLAYER_PASS_MAIL) {
        SetDefaultItem(static_cast<SvFgName::ID>(SvFgName::NAME_MAIL_SPRITE));
    }
    ResetStep();
    PlayerStartTransactionPass(PLAYER_TRANS_KIND_MAIL, &m_Item);
    return true;
}

// 0x00235ED0 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdateNpcReceiveFromPartner(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    AcNpc* partner = GetPartner(owner, event);
    HumanModel* model = npc->m_pModel;
    switch (m_Step) {
    case 0:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            m_Step++;
            SetHandState(npc, BsHandItem::Item::STATE_TO_NPC);
        }
        break;
    case 1:
        if (GetHandState() == BsHandItem::Item::STATE_NPC_HOLD) {
            NextStep();
            PlayAnim(npc, m_IsFish ? HumanAnimName::TRANS_RECEIVE2 : HumanAnimName::TRANS_RECEIVE_2);
            PlayWait(partner);
        }
        break;
    case 2:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            if (event->IsHold()) {
                PlayAnim(npc, m_IsFish ? HumanAnimName::TRANS_RECEIVE_WAIT1 : HumanAnimName::TRANS_RECEIVE_WAIT_1);
                SetHandState(npc, BsHandItem::Item::STATE_NPC_HOLD_NEAR);
                return true;
            }
            SetState(STATE_NPC_PUT_AWAY, owner, event);
        }
        break;
    }
    return false;
}

// 0x002360F8 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdatePartnerEat(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* partner = GetPartner(owner, event);
    if (partner == NULL) {
        return false;
    }
    if (!partner->m_pModel->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
        return false;
    }
    m_Count++;
    PlayWait(partner);
    m_IsItemDone = true;
    return true;
}

// 0x002361A4 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdatePlayerPassMail(NpcTalkRecept* owner, const Event* event)
{
    switch (m_Step) {
    case 0:
        m_Timer++;
        if (m_Timer > 15) {
            m_Step = 1;
            m_Timer = 0;
            AcNpc* npc = owner->m_pNpc;
            if (event->GetTarget() == Event::TARGET_PARTNER) {
                AcNpc* partner = GetPartner(owner, event);
                if (partner != NULL) {
                    StartHand2(npc, partner, BsHandItem::Item::STATE_PLAYER_APPEAR, BsHandItem::Item::HOLD_KIND_HAND);
                }
            } else {
                StartHand(npc, BsHandItem::Item::STATE_PLAYER_APPEAR, 1.0f, BsHandItem::Item::HOLD_KIND_HAND);
            }
        }
        break;
    case 1:
        m_Timer++;
        if (m_Timer > 24) {
            m_Step = 2;
            m_Timer = 0;
            SetHandState(owner->m_pNpc, BsHandItem::Item::STATE_TO_FREE);
        }
        break;
    case 2:
        if (GetHandState() == BsHandItem::Item::STATE_FREE) {
            if (event->GetTarget() == Event::TARGET_PARTNER) {
                SetState(STATE_PARTNER_RECEIVE_MAIL, owner, event);
            } else {
                SetState(STATE_NPC_RECEIVE_MAIL, owner, event);
            }
        }
        break;
    }
    return false;
}

// 0x002363CC (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginPlayerPutAwayMail(NpcTalkRecept* owner, const Event*)
{
    PlayerStartTransactionPutaway(PLAYER_TRANS_KIND_MAIL, true);
    ResetStep();
    SetHandState(owner->m_pNpc, BsHandItem::Item::STATE_PLAYER_VANISH);
    return true;
}

// 0x0023641C (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginPartnerPutAwayMail(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* npc = owner->m_pNpc;
    AcNpc* partner = GetPartner(owner, event);
    if (partner == NULL) {
        return false;
    }
    PlayAnim(partner, m_IsFish ? HumanAnimName::TRANS_PUTAWAY1 : HumanAnimName::TRANS_PUTAWAY_1);
    SetHandState(npc, BsHandItem::Item::STATE_NPC2_VANISH);
    return true;
}

// 0x002364E8 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdatePlayerPutAwayMail(NpcTalkRecept*, const Event*)
{
    m_Timer++;
    if (m_Step == 0 && PlayerIsTalk(netgame::PLAYER_NO_MY_NO)) {
        m_IsItemDone = true;
        return true;
    }
    return false;
}

// 0x0023652C (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdatePartnerPutAwayMail(NpcTalkRecept* owner, const Event* event)
{
    AcNpc* partner = GetPartner(owner, event);
    if (partner == NULL) {
        return false;
    }
    HumanModel* model = partner->m_pModel;
    if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
        m_Count++;
        PlayWait(partner);
        m_IsItemDone = true;
        return true;
    }
    if (model->IsAnimFramePassed(HumanModel::ANIM_SLOT_BODY, 9.0f)) {
        partner->m_Audio.StartSound(SE_ACT_ITEM_CMN_PUT_IN);
    }
    return false;
}

// 0x00236610 (name is ours)
bool NpcTalkRecept::ItemCtrl::BeginNpcTowel(NpcTalkRecept* owner, const Event*)
{
    AcNpc* npc = owner->m_pNpc;
    PlayAnim(npc, HumanAnimName::NPC_TOWEL_1);
    npc->m_HeadCtrl.LookAtNothing(1);
    ResetStep();
    // (away from the camera)
    m_Angle = Actor::CalcAngleY(&BsCamera::s_pInstance->m_pCamera->m_Eye, &npc->m_Position).value;
    return true;
}

// 0x00236694 (name is ours)
bool NpcTalkRecept::ItemCtrl::UpdateNpcTowel(NpcTalkRecept* owner, const Event*)
{
    AcNpc* npc = owner->m_pNpc;
    HumanModel* model = npc->m_pModel;
    switch (m_Step) {
    case 0: {
        m_Timer++;
        const s16 divisor = m_Timer < 20 ? 20 - m_Timer : 1;
        ssys::ma::ChaseDivide(reinterpret_cast<s16*>(&npc->m_Rotation.y.value), m_Angle, divisor, 0x71C, 0x666);
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            PlayAnim(npc, HumanAnimName::NPC_TOWEL_2);
            m_Timer = 0;
            m_Step = 1;
            npc->m_Audio.StartSound(SE_ACT_WIPE_FACE);
        }
        break;
    }
    case 1:
        m_Timer++;
        if (m_Timer >= 60) {
            m_Count++;
            PlayWait(npc);
            m_IsItemDone = true;
            SetHandState(npc, BsHandItem::Item::STATE_END);
            return true;
        }
        break;
    }
    return false;
}

// 0x002367F8 (name is ours)
s32 NpcTalkRecept::ItemCtrl::Update(NpcTalkRecept* owner, const Event* event, BsHandItem::Drawer* drawer)
{
    const u8 kind = event->kind;
    s32 result = RESULT_WAIT;
    m_pDrawer = drawer;
    const u32 eventState = owner->m_pLeader != NULL ? owner->m_pLeader->m_EventState : owner->m_EventState;
    if (eventState == 0) {
        owner->vf_0x108(event);
        if (owner->m_pLeader != NULL) {
            owner->m_pLeader->m_EventState = 1;
        } else {
            owner->m_EventState = 1;
        }
        m_Count = 0;
        // (the original sets this state for an unknown kind too, behind the end of the table)
        u32 state = STATE_NONE;
        switch (kind) {
        case Event::KIND_NPC_PASS:
            if (event->GetTarget() == Event::TARGET_FROM_PARTNER) {
                state = STATE_PARTNER_PASS;
            } else if (event->GetTarget() == Event::TARGET_RECEIVE_ONLY) {
                state = STATE_PLAYER_RECEIVE;
            } else {
                state = STATE_NPC_PASS;
            }
            break;
        case Event::KIND_PLAYER_PASS:
            state = event->GetVariant() == Event::VARIANT_PLANT ? STATE_PLAYER_PLANT : STATE_PLAYER_PASS;
            break;
        case Event::KIND_BUY:
            state = GetHandState() == BsHandItem::Item::STATE_NPC_HOLD_NEAR ? STATE_NPC_GIVE_BACK : STATE_PLAYER_PASS;
            break;
        case Event::KIND_SELL:
            state = STATE_PLAYER_PASS;
            break;
        case Event::KIND_PLAYER_PUT_AWAY:
            state = STATE_PLAYER_PUT_AWAY;
            break;
        case Event::KIND_NPC_WEAR:
        case Event::KIND_NPC_WEAR_30:
            state = STATE_NPC_WEAR;
            break;
        case Event::KIND_NPC_GIVE_BACK:
            state = STATE_NPC_GIVE_BACK;
            break;
        case Event::KIND_NPC_EAT:
            state = STATE_NPC_EAT;
            break;
        case Event::KIND_NPC_PUT_AWAY:
            state = event->GetTarget() == Event::TARGET_PARTNER ? STATE_PARTNER_PUT_AWAY : STATE_NPC_PUT_AWAY;
            break;
        case Event::KIND_OPEN_PRESENT:
        case Event::KIND_OPEN_PRESENT_34:
            SeadParticle::Start(PARTICLE_CG_ITM_PRESENTOPEN, BsHandItem::s_pInstance->GetPosition(netgame::GetMyPlayerNo()),
                                &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT);
            owner->m_pNpc->m_Audio.StartSound(SE_ACT_PRESENT_OPEN);
            if (m_Item.Func769190()) {
                SvFgName item(m_Item);
                item.Unwrap();
                SetItem(owner, &item, BsHandItem::Item::WRAP_NONE);
            } else if (m_Wrap == BsHandItem::Item::WRAP_PRESENT || m_Wrap == BsHandItem::Item::WRAP_PRESENT_FOR_OTHER) {
                SetWrap(owner, BsHandItem::Item::WRAP_NONE);
            }
            m_pDrawer = NULL;
            return RESULT_DONE;
        case Event::KIND_EXCHANGE:
            state = event->GetTarget() == Event::TARGET_EXCHANGE ? STATE_NPC_PASS : STATE_PLAYER_PASS;
            break;
        case Event::KIND_NPC_PASS_MAIL:
            if (event->GetVariant() == Event::VARIANT_PUT_DOWN) {
                state = STATE_NPC_PUT_DOWN_MAIL;
            } else if (event->GetVariant() == Event::VARIANT_COFFEE) {
                state = STATE_NPC_COFFEE;
            } else {
                state = STATE_NPC_TAKE_OUT_MAIL;
            }
            break;
        case Event::KIND_PLAYER_PASS_MAIL:
            state = event->GetVariant() == Event::VARIANT_PUT_DOWN ? STATE_PLAYER_PASS : STATE_PLAYER_PASS_MAIL;
            break;
        case Event::KIND_UNKNOWN_38:
            return RESULT_DONE;
        case Event::KIND_NPC_TAKE_OUT_MAIL:
            state = STATE_NPC_TAKE_OUT_MAIL;
            break;
        case Event::KIND_PUT_AWAY_MAIL:
            if (event->GetTarget() != Event::TARGET_PARTNER) {
                return RESULT_DONE;
            }
            state = STATE_PARTNER_PUT_AWAY_MAIL;
            break;
        case Event::KIND_NPC_TOWEL:
            state = STATE_NPC_TOWEL;
            break;
        }
        SetState(state, owner, event);
        script::TalkSystem* talk = owner->ITalkRecept::m_pOwner;
        if (talk != NULL && talk->CanQuit(false)) {
            talk->RequestQuit(0, false, true);
        }
    }
    if (m_State == STATE_NONE || (this->*s_States[m_State].update)(owner, event)) {
        m_State = STATE_NONE;
        result = RESULT_DONE;
        owner->vf_0x10C(event);
        if (m_IsItemDone) {
            m_Item = SvFgName::s_Empty;
            m_IsItemDone = false;
        }
    }
    m_pDrawer = NULL;
    return result;
}
