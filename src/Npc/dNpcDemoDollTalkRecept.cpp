#include "Npc/dNpcDemoDollTalkRecept.h"
#include "Ac/dAcNpc.h"
#include "Bs/dBsBalloonChatExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "event/event_Extern.h"
#include "field/dFdInfo.h"
#include "Human/dHumanAnimName.h"
#include "Item/item_Api.h"
#include "Npc/dNpcModelBase.h"
#include "Npc/dNpcVillager.h"
#include "Npc/npc_Extern.h"
#include "Other/dMailLoadAdapt.h"
#include "script/dScriptExtern.h"
#include "script/dTalkSystem.h"
#include "script/dWordFix.h"
#include "sead/seadDelegate1.h"
#include "sead/seadHeap.h"
#include "sead/seadHeapMgr.h"
#include "Sound/dSoundLabel.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvPlayer.h"

#include <string.h>

// What the arms of a NPC with a coffee do when an animation begins (class name after the RTTI of its delegate, the function
// name is ours).
class DemoDollSetNpcCafeHold
{
public:
    void SetArmAnim(HumanModel* model); // 0x0032FE98
};

namespace {
// the states of NpcAction the commands test
const u8 ACTION_WAIT = 0;
const u8 ACTION_TURN = 4;
// the giver turns when its angle differs more than this
const s32 TURN_ANGLE = 0x100;
// the kind of AcNpc::vf_0xB8
const u8 PLACE_KIND = 9;
// the giver has turned sideways in CAFE_PASS_1
const u16 COFFEE_TURN_ANGLE = 0x4000;
const f32 COFFEE_PASS_FRAME = 21.0f;
const f32 COFFEE_SCALE = 0.8f;
const f32 PUT_AWAY_SOUND_FRAME = 9.0f;
// the special characters in g_UnknownA8513C
const u32 SPECIAL_NUM = 72;

// the NPC plays the animation / waits / turns to the angle
inline void PlayAnim(AcNpc* npc, u16 animId)
{
    npc->m_Action.RequestState13(0, animId, 2, 0.0f, g_Unknown8816A4, 0);
}

inline void PlayWait(AcNpc* npc)
{
    npc->m_Action.RequestState0(0, g_Unknown8816A4);
}

inline void TurnTo(AcNpc* npc, s16 angle)
{
    npc->m_Action.RequestState4(0, &angle, &g_Unknown9547E2, 0, g_Unknown8816A4);
}

inline void SetHandState(const NpcDemoDollTalkRecept::ItemEvent* event, AcNpc* npc, u8 state)
{
    BsHandItem::s_pInstance->SetState(event->handIndex, npc, state);
}

// (the state of the hand item of the event)
inline u8 GetHandItemState(const BsHandItem* item, u32 index)
{
    if (index < BsHandItem::ITEM_NUM) {
        const BsHandItem::Item* items = item->m_Items.mBuffer;
        return items[index].m_State;
    }
    return static_cast<u8>(BsHandItem::Item::STATE_NONE);
}
} // namespace

// the voices of the personalities
// 0x008820D4 (name is ours)
extern const u32 s_DemoDollVoices[8] = {5, 6, 7, 8, 1, 2, 3, 4};

// 0x00954810 (name is ours)
DemoDollSetNpcCafeHold s_DemoDollSetNpcCafeHold;
// (nothing reads it)
// 0x00954814 (name is ours)
f32 s_DemoDollUnusedFrames = static_cast<u16>(static_cast<u32>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f));
// 0x00A84444 (name is ours)
sead::Delegate1<DemoDollSetNpcCafeHold, HumanModel*> s_DemoDollCafeHoldDelegate(&s_DemoDollSetNpcCafeHold,
                                                                               &DemoDollSetNpcCafeHold::SetArmAnim);

// the unused number and the delegate
// 0x0079ED2C (static initializer)

// 0x00954818
NpcDemoDollTalkRecept::DollItemCtrl::StateFuncs NpcDemoDollTalkRecept::DollItemCtrl::s_States[STATE_NUM] = {
    {&DollItemCtrl::BeginPass, &DollItemCtrl::UpdatePass},
    {&DollItemCtrl::BeginReceive, &DollItemCtrl::UpdateReceive},
    {&DollItemCtrl::BeginPutAway, &DollItemCtrl::UpdatePutAway},
    {&DollItemCtrl::BeginPassCoffee, &DollItemCtrl::UpdatePassCoffee},
    {&DollItemCtrl::BeginReceiveCoffee, &DollItemCtrl::UpdateReceiveCoffee},
};

// 0x0032901C slot 0x140
void NpcDemoDollTalkRecept::SetNpcs(NpcList* npcs)
{
    m_pNpcs = npcs;
}

inline void NpcDemoDollTalkRecept::Look(const Command::Args* args)
{
    AcNpc* npc = GetNpc(args->pair.npc);
    AcNpc* target = GetNpc(args->pair.target);
    if (npc != NULL && target != NULL) {
        if (npc == target) {
            npc->m_HeadCtrl.LookAtNothing(1);
        } else {
            npc->m_HeadCtrl.LookAtActor(1, target, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[0]);
        }
    }
}

// 0x00329024 (name is ours)
s32 NpcDemoDollTalkRecept::RunLookCommand(const Command::Args* args)
{
    Look(args);
    return RESULT_DONE;
}

// 0x0032908C slot 0x150
void NpcDemoDollTalkRecept::Calc()
{
    // empty (in the original too)
}

// 0x00329090 slot 0x34
void NpcDemoDollTalkRecept::GetWord238(script::IWord* word)
{
    if (m_pSpeaker != this && m_pSpeaker != NULL) {
        m_pSpeaker->GetWord238(word);
        return;
    }
    const stage::NpcInfo& info = m_pNpc->m_Info;
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    SvPersonalId* person = &player->playerInfo;
    if (!person->IsValid()) {
        return;
    }
    if (info.kind == stage::NpcInfo::KIND_ID && IsTownVillager(&info.villager.id)) {
        SvNpc* npc = static_cast<SvNpc*>(
            event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, static_cast<s8>(info.villager.netValue)));
        if (npc != NULL) {
            const SvNpcHomeHistory* record = Func309D90(npc, person);
            // (bit fields of the record; meanings unknown)
            if (record != NULL && record->unk_0xB6_7 != 0 && record->unk_0xB9_1 >= 60) {
                Func11B3AC(record, word);
                return;
            }
        }
    }
    script::WordFix<9> name;
    MakePlayerName(&name, person->playerData.playerName, person->playerData.gender & 1);
    word->Copy(name);
}

// 0x003291E0 slot 0x88
s32 NpcDemoDollTalkRecept::GetValue88(u8 gender)
{
    if (m_pSpeaker != this && m_pSpeaker != NULL) {
        return m_pSpeaker->GetValue88(gender);
    }
    const stage::NpcInfo& info = m_pNpc->m_Info;
    if (info.kind != stage::NpcInfo::KIND_ID) {
        return -1;
    }
    return Func632534(GetVillagerPersonality(&info.villager.id), gender);
}

// 0x00329238 slot 0x158
s32 NpcDemoDollTalkRecept::RunCustomCommand(const Command::Args*)
{
    return RESULT_WAIT;
}

// 0x00329240 (name is ours)
s32 NpcDemoDollTalkRecept::RunCommands(const CommandRange* range)
{
    if (IsFirstCall()) {
        m_pCommand = range->begin;
    }
    return RunCommands(range, &m_pCommand);
}

// (the kind comes from m_pCommand, the arguments from *current: the same command in the only call)
// 0x00329274 (name is ours)
s32 NpcDemoDollTalkRecept::RunCommands(const CommandRange* range, const Command** current)
{
    s32 result = 0;
    const Command* end = range->end;
    while (*current != end) {
        switch (m_pCommand->kind) {
        case Command::KIND_WAIT: {
            const Command::Args* args = &(*current)->args;
            result = RESULT_WAIT;
            if (GetEventState() == 0) {
                m_WaitFrames = 0;
                NextEventState();
            }
            m_WaitFrames++;
            if (m_WaitFrames < args->frames) {
                return result;
            }
            break;
        }
        case Command::KIND_WALK: {
            const Command::Place& place = (*current)->args.place;
            result = RESULT_WAIT;
            AcNpc* npc = GetNpc(place.npc);
            if (npc == NULL) {
                break;
            }
            switch (GetEventState()) {
            case 0: {
                nn::math::VEC3 position;
                FdInfo::ToCenterWorldWithUnitHeight(&position, place.x, place.z);
                npc->m_Action.RequestState1(0, &position, &g_Unknown9547DC, 0, NpcAction::ARRIVE_DISTANCES[0]);
                NextEventState();
                return result;
            }
            case 1: {
                // (not used)
                s32 x;
                s32 z;
                FdInfo::ToUnit(x, z, static_cast<const nn::math::VEC3&>(npc->m_Position));
                if (!npc->m_Action.m_IsInterruptible) {
                    return result;
                }
                PlayWait(npc);
                break;
            }
            default:
                return result;
            }
            break;
        }
        case Command::KIND_PLACE: {
            const Command::Place& place = (*current)->args.place;
            result = RESULT_WAIT;
            AcNpc* npc = GetNpc(place.npc);
            if (npc == NULL) {
                break;
            }
            if (GetEventState() != 0) {
                return result;
            }
            nn::math::VEC3 position;
            FdInfo::ToCenterWorldWithUnitHeight(&position, place.x, place.z);
            math::Angle16 angle;
            angle.value = place.angle;
            npc->vf_0xB8(PLACE_KIND, &position, angle);
            NextEventState();
            break;
        }
        case Command::KIND_TURN: {
            const Command::Turn& turn = (*current)->args.turn;
            result = RESULT_WAIT;
            AcNpc* npc = GetNpc(turn.npc);
            if (npc == NULL) {
                break;
            }
            switch (GetEventState()) {
            case 0:
                TurnTo(npc, turn.angle);
                NextEventState();
                return result;
            case 1:
                if (!npc->m_Action.m_IsInterruptible) {
                    return result;
                }
                PlayWait(npc);
                break;
            default:
                return result;
            }
            break;
        }
        case Command::KIND_TURN_TO_NPC: {
            const Command::Pair& pair = (*current)->args.pair;
            result = RESULT_WAIT;
            AcNpc* npc = GetNpc(pair.npc);
            AcNpc* target = GetNpc(pair.target);
            if (npc == NULL || target == NULL) {
                break;
            }
            switch (GetEventState()) {
            case 0:
                TurnTo(npc, npc->GetAngleTo(target).value);
                NextEventState();
                return result;
            case 1:
                if (!npc->m_Action.m_IsInterruptible) {
                    return result;
                }
                PlayWait(npc);
                break;
            default:
                return result;
            }
            break;
        }
        case Command::KIND_FACE: {
            const Command::Pair& pair = (*current)->args.pair;
            result = RESULT_WAIT;
            AcNpc* npc = GetNpc(pair.npc);
            AcNpc* target = GetNpc(pair.target);
            if (npc == NULL || target == NULL) {
                break;
            }
            switch (GetEventState()) {
            case 0: {
                const s16 angle = npc->GetAngleTo(target).value;
                TurnTo(npc, angle);
                TurnTo(target, static_cast<s16>(angle + 0x8000));
                NextEventState();
                return result;
            }
            case 1:
                if (npc->m_Action.m_IsInterruptible && npc->m_Action.m_State == ACTION_TURN) {
                    PlayWait(npc);
                }
                if (target->m_Action.m_IsInterruptible && target->m_Action.m_State == ACTION_TURN) {
                    PlayWait(target);
                }
                if (npc->m_Action.m_State != ACTION_WAIT || target->m_Action.m_State != ACTION_WAIT) {
                    return result;
                }
                break;
            default:
                return result;
            }
            break;
        }
        case Command::KIND_LOOK:
            Look(&(*current)->args);
            break;
        case Command::KIND_CLOSE_TALK: {
            result = RESULT_WAIT;
            script::TalkSystem* system = script::ITalkRecept::GetOwner();
            if (system == NULL || !system->CanQuit(false)) {
                return result;
            }
            system->RequestQuit(0, false, true);
            break;
        }
        case Command::KIND_ITEM:
            result = RESULT_WAIT;
            if (!m_DollItemCtrl.Update(this, &(*current)->args.item)) {
                return result;
            }
            break;
        case Command::KIND_END_ITEM: {
            const Command::EndItem& endItem = (*current)->args.endItem;
            BsHandItem::s_pInstance->End(endItem.handIndex, GetNpc(endItem.npc));
            break;
        }
        case Command::KIND_EMOTICON: {
            const Command::Emoticon& emoticon = (*current)->args.emoticon;
            AcNpc* npc = GetNpc(emoticon.npc);
            if (npc != NULL) {
                npc->m_Action.RequestState12(0, static_cast<u8>(emoticon.emoticon), g_Unknown8816A4);
            }
            break;
        }
        case Command::KIND_STATE: {
            const Command::State& state = (*current)->args.state;
            AcNpc* npc = GetNpc(state.npc);
            if (npc != NULL) {
                if (state.isWait == 1) {
                    PlayWait(npc);
                } else {
                    npc->m_Action.RequestState27(0);
                }
            }
            break;
        }
        case Command::KIND_CUSTOM:
            result = RunCustomCommand(&(*current)->args);
            if (result != RESULT_DONE) {
                return result;
            }
            break;
        }
        result = RESULT_DONE;
        SetEventState(0);
        ++*current;
    }
    return result;
}

// 0x00329980 slot 0x14C
bool NpcDemoDollTalkRecept::Finalize()
{
    return true;
}

// 0x00329988 slot 0x154
void NpcDemoDollTalkRecept::SetupItem(const ItemEvent*)
{
    m_DollItemCtrl.SetItem(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_COCONUT)), BsHandItem::Item::WRAP_NONE);
}

// 0x003299C0 slot 0x148
bool NpcDemoDollTalkRecept::Initialize()
{
    return true;
}

// 0x003299C8 slot 0x144 | virtual slot, introduced by NpcDemoDollTalkRecept
void NpcDemoDollTalkRecept::vf_0x144()
{
    // empty (in the original too)
}

inline void NpcDemoDollTalkRecept::DollItemCtrl::SetItem(const SvFgName& item, u8 wrap)
{
    m_Item = item;
    m_Wrap = wrap;
}

inline void NpcDemoDollTalkRecept::DollItemCtrl::PlayPass(AcNpc* giver)
{
    m_IsFish = m_Item.GetKind() == item::KIND_FISH;
    PlayAnim(giver, m_IsFish ? HumanAnimName::TRANS_PASS1 : HumanAnimName::TRANS_PASS_1);
}

// 0x003299CC (name is ours)
bool NpcDemoDollTalkRecept::DollItemCtrl::SetState(u32 state, NpcDemoDollTalkRecept* owner, const ItemEvent* event)
{
    if ((this->*s_States[state].begin)(owner, event)) {
        m_State = state;
    }
    return true;
}

// 0x00329A20 (name is ours)
bool NpcDemoDollTalkRecept::DollItemCtrl::BeginPass(NpcDemoDollTalkRecept* owner, const ItemEvent* event)
{
    AcNpc* giver = owner->GetNpc(event->giver);
    switch (event->kind) {
    case Event::KIND_SELL:
        SetItem(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_1_000_BELLS)), BsHandItem::Item::WRAP_NONE);
        break;
    case Event::KIND_BUY:
        SetItem(m_NextItem, m_NextWrap);
        m_NextItem = SvFgName::s_Empty;
        m_NextWrap = BsHandItem::Item::WRAP_NONE;
        break;
    }
    AcNpc* receiver = owner->GetNpc(event->receiver);
    if (receiver != NULL) {
        const s16 angle = giver->GetAngleTo(receiver).value - giver->m_Rotation.y.value;
        giver->m_HeadCtrl.LookAtActor(1, receiver, HumanModel::s_HeadDivisors[0], HumanModel::s_HeadDivisors[0]);
        if (angle < -TURN_ANGLE || angle > TURN_ANGLE) {
            TurnTo(giver, static_cast<s16>(giver->m_Rotation.y.value + angle));
            m_Step = 0;
            return true;
        }
    }
    PlayPass(giver);
    m_Step = 1;
    return true;
}

// 0x00329BBC (name is ours)
bool NpcDemoDollTalkRecept::DollItemCtrl::BeginReceive(NpcDemoDollTalkRecept* owner, const ItemEvent* event)
{
    AcNpc* receiver = owner->GetNpc(event->receiver);
    if (receiver == NULL) {
        return false;
    }
    m_Timer = 0;
    m_Step = 0;
    PlayAnim(receiver, m_IsFish ? HumanAnimName::TRANS_RECEIVE1 : HumanAnimName::TRANS_RECEIVE_1);
    return true;
}

// 0x00329C2C (name is ours)
bool NpcDemoDollTalkRecept::DollItemCtrl::UpdatePass(NpcDemoDollTalkRecept* owner, const ItemEvent* event)
{
    AcNpc* giver = owner->GetNpc(event->giver);
    HumanModel* model = giver->m_pModel;
    switch (m_Step) {
    case 0:
        if (!giver->m_Action.HasRequest() && giver->m_Action.m_State == ACTION_TURN && giver->m_Action.m_IsInterruptible) {
            PlayPass(giver);
            m_Step++;
        }
        break;
    case 1:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            PlayAnim(giver, m_IsFish ? HumanAnimName::TRANS_PASS2 : HumanAnimName::TRANS_PASS_2);
            giver->m_Audio.StartSound(SE_ACT_ITEM_CMN_PUT_OUT);
            m_Step++;
        }
        break;
    case 2:
        if (model->IsAnimFramePassed(0.0f, HumanModel::ANIM_SLOT_BODY)) {
            AcNpc* receiver = owner->GetNpc(event->receiver);
            if (receiver != NULL) {
                BsHandItem::s_pInstance->StartNpcToNpc(event->handIndex, &m_Item, giver, receiver, receiver,
                                                       BsHandItem::Item::STATE_NPC_APPEAR, 1.0f,
                                                       BsHandItem::Item::HOLD_KIND_FRONT, m_pDrawer);
            }
            PlayAnim(giver, m_IsFish ? HumanAnimName::TRANS_PASS3 : HumanAnimName::TRANS_PASS_3);
            giver->m_Audio.StartSound(SE_ACT_ITEM_CMN_SHOW);
            m_Step++;
        }
        break;
    case 3:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            PlayAnim(giver, m_IsFish ? HumanAnimName::TRANS_PASS_WAIT1 : HumanAnimName::TRANS_PASS_WAIT_1);
            if (owner->GetNpc(event->receiver) != NULL) {
                SetState(STATE_RECEIVE, owner, event);
            }
        }
        break;
    }
    return false;
}

// 0x00329EB4 (name is ours)
bool NpcDemoDollTalkRecept::DollItemCtrl::UpdateReceive(NpcDemoDollTalkRecept* owner, const ItemEvent* event)
{
    AcNpc* receiver = owner->GetNpc(event->receiver);
    AcNpc* giver = owner->GetNpc(event->giver);
    if (receiver == NULL) {
        return false;
    }
    HumanModel* model = receiver->m_pModel;
    switch (m_Step) {
    case 0:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            m_Step++;
            SetHandState(event, giver, BsHandItem::Item::STATE_TO_NPC2);
        }
        break;
    case 1:
        if (BsHandItem::s_pInstance->GetState(event->handIndex) == BsHandItem::Item::STATE_NPC2_HOLD) {
            m_Timer = 0;
            m_Step = 2;
            PlayAnim(receiver, m_IsFish ? HumanAnimName::TRANS_RECEIVE2 : HumanAnimName::TRANS_RECEIVE_2);
            PlayWait(giver);
        }
        break;
    case 2:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            if (event->isHold) {
                PlayAnim(receiver, m_IsFish ? HumanAnimName::TRANS_RECEIVE_WAIT1 : HumanAnimName::TRANS_RECEIVE_WAIT_1);
                SetHandState(event, giver, BsHandItem::Item::STATE_NPC2_HOLD_NEAR);
                return true;
            }
            SetState(STATE_PUT_AWAY, owner, event);
        }
        break;
    }
    return false;
}

// 0x0032A088 (name is ours)
bool NpcDemoDollTalkRecept::DollItemCtrl::BeginPutAway(NpcDemoDollTalkRecept* owner, const ItemEvent* event)
{
    AcNpc* receiver = owner->GetNpc(event->receiver);
    AcNpc* giver = owner->GetNpc(event->giver);
    if (receiver == NULL) {
        return false;
    }
    {
        u8 unknown2C = 2;
        receiver->m_Action.RequestState13(0,
            m_IsFish ? HumanAnimName::TRANS_PUTAWAY1 : HumanAnimName::TRANS_PUTAWAY_1, unknown2C, 0.0f,
            g_Unknown8816A4, 0);
    }
    SetHandState(event, giver, BsHandItem::Item::STATE_NPC2_VANISH);
    return true;
}

// 0x0032A11C (name is ours)
bool NpcDemoDollTalkRecept::DollItemCtrl::UpdatePutAway(NpcDemoDollTalkRecept* owner, const ItemEvent* event)
{
    AcNpc* receiver = owner->GetNpc(event->receiver);
    if (receiver == NULL) {
        return false;
    }
    HumanModel* model = receiver->m_pModel;
    if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
        PlayWait(receiver);
        m_IsItemDone = true;
        return true;
    }
    if (model->IsAnimFramePassed(PUT_AWAY_SOUND_FRAME, HumanModel::ANIM_SLOT_BODY)) {
        receiver->m_Audio.StartSound(SE_ACT_ITEM_CMN_PUT_IN);
    }
    return false;
}

// 0x0032A1B4 (name is ours)
bool NpcDemoDollTalkRecept::DollItemCtrl::BeginPassCoffee(NpcDemoDollTalkRecept* owner, const ItemEvent* event)
{
    AcNpc* receiver = owner->GetNpc(event->receiver);
    AcNpc* giver = owner->GetNpc(event->giver);
    if (event->kind == Event::KIND_PLAYER_PASS_MAIL) {
        SetItem(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_COFFEE)), BsHandItem::Item::WRAP_NONE);
    }
    PlayAnim(giver, HumanAnimName::CAFE_PASS_1);
    giver->m_Audio.StartSound(SE_ACT_ITEM_CMN_SHOW);
    BsHandItem::s_pInstance->StartNpcToNpc(netgame::GetMyPlayerNo(), &m_Item, giver, receiver, receiver,
                                           BsHandItem::Item::STATE_NPC_HOLD, COFFEE_SCALE,
                                           BsHandItem::Item::HOLD_KIND_HAND, m_pDrawer);
    BsHandItem* handItem = BsHandItem::s_pInstance;
    handItem->m_HasFreePosition = true;
    handItem->m_FreePosition = nn::math::VEC3(218.0f, 28.0f, 336.0f);
    m_Step = 0;
    return true;
}

// 0x0032A2E4 (name is ours)
bool NpcDemoDollTalkRecept::DollItemCtrl::BeginReceiveCoffee(NpcDemoDollTalkRecept* owner, const ItemEvent* event)
{
    AcNpc* receiver = owner->GetNpc(event->receiver);
    if (receiver == NULL) {
        return false;
    }
    m_Timer = 0;
    m_Step = 0;
    PlayAnim(receiver, HumanAnimName::MAIL_RECEIVE_1);
    return true;
}

// 0x0032A340 (name is ours)
bool NpcDemoDollTalkRecept::DollItemCtrl::UpdatePassCoffee(NpcDemoDollTalkRecept* owner, const ItemEvent* event)
{
    AcNpc* giver = owner->GetNpc(event->giver);
    HumanModel* model = giver->m_pModel;
    switch (m_Step) {
    case 0:
        if (model->m_AnimIds[HumanModel::ANIM_SLOT_BODY] == HumanAnimName::CAFE_PASS_1) {
            if (model->IsAnimFramePassed(COFFEE_PASS_FRAME, HumanModel::ANIM_SLOT_BODY)) {
                if (owner->GetNpc(event->receiver) == NULL) {
                    return false;
                }
                SetHandState(event, giver, BsHandItem::Item::STATE_TO_FREE);
            } else if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
                m_Step++;
            }
        }
        break;
    case 1:
        if (BsHandItem::s_pInstance->GetState(event->handIndex) == BsHandItem::Item::STATE_FREE) {
            model->ClearRootRotation();
            giver->m_Rotation.y.value += COFFEE_TURN_ANGLE;
            giver->m_PrevRotation.y = giver->m_Rotation.y;
            PlayWait(giver);
            if (owner->GetNpc(event->receiver) != NULL) {
                SetState(STATE_RECEIVE_COFFEE, owner, event);
            }
        }
        break;
    }
    return false;
}

// 0x0032A4A4 (name is ours)
bool NpcDemoDollTalkRecept::DollItemCtrl::UpdateReceiveCoffee(NpcDemoDollTalkRecept* owner, const ItemEvent* event)
{
    AcNpc* receiver = owner->GetNpc(event->receiver);
    AcNpc* giver = owner->GetNpc(event->giver);
    if (receiver == NULL) {
        return false;
    }
    HumanModel* model = receiver->m_pModel;
    switch (m_Step) {
    case 0:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            m_Step++;
            BsHandItem::s_pInstance->SetHoldKind(event->handIndex, giver, BsHandItem::Item::HOLD_KIND_HAND_3);
            SetHandState(event, giver, BsHandItem::Item::STATE_TO_NPC2);
        }
        break;
    case 1:
        if (GetHandItemState(BsHandItem::s_pInstance, event->handIndex) == BsHandItem::Item::STATE_NPC2_HOLD) {
            m_Timer = 0;
            m_Step = 2;
            PlayAnim(receiver, HumanAnimName::NPC_CAFE_RECEIVE_2);
        }
        break;
    case 2:
        if (model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            if (event->isHold) {
                // (the local keeps the argument setup in the original's order)
                u8 unknown2C = 2;
                receiver->m_Action.RequestState13(0, HumanAnimName::NML_WAIT_1, unknown2C, 0.0f,
                                                  g_Unknown8816A4, 0);
                NpcModelBase* npcModel = receiver->vf_0xF4();
                if (npcModel != NULL) {
                    npcModel->m_pAnimCallback = &s_DemoDollCafeHoldDelegate;
                    npcModel->m_Unknown36D = false;
                }
                SetHandState(event, giver, BsHandItem::Item::STATE_NPC2_HOLD_NEAR);
                return true;
            }
            SetState(STATE_PUT_AWAY, owner, event);
        }
        break;
    }
    return false;
}

// (an event of another kind calls the entry behind the table, like the original)
// 0x0032A680 (name is ours)
bool NpcDemoDollTalkRecept::DollItemCtrl::Update(NpcDemoDollTalkRecept* owner, const ItemEvent* event)
{
    if (owner->GetEventState() == 0) {
        owner->SetupItem(event);
        owner->NextEventState();
        u32 state = STATE_NONE;
        switch (event->kind) {
        case Event::KIND_PLAYER_PASS:
            state = STATE_PASS;
            break;
        case Event::KIND_NPC_PUT_AWAY:
            state = STATE_PUT_AWAY;
            break;
        case Event::KIND_PLAYER_PASS_MAIL:
            state = STATE_PASS_COFFEE;
            break;
        }
        SetState(state, owner, event);
    }
    if (m_State == STATE_NONE) {
        return true;
    }
    return (this->*s_States[m_State].update)(owner, event);
}

// 0x0032A760
NpcDemoDollTalkRecept::NpcDemoDollTalkRecept(AcNpc* npc)
    : NpcTalkRecept(npc), m_pCommand(NULL), m_pNpcs(NULL), m_WaitFrames(0), m_NameIndex(NAME_INDEX_NONE), m_Voice(0)
{
    m_TalkCtrl.m_IsCameraKept = true;
    m_TalkCtrl.m_IsCameraKeptAtEnd = true;
    m_TalkCtrl.m_Unknown16 = true;
}

NpcDemoDollTalkRecept::NpcDemoDollTalkRecept()
{
}

// 0x0032A890
void NpcDemoDollTalkRecept::operator delete(void* ptr)
{
    if (ptr == NULL) {
        return;
    }
    sead::Heap* heap = sead::HeapMgr::s_pInstance->findContainHeap(ptr);
    if (heap != NULL) {
        heap->free(ptr);
    }
}

// 0x0032A8D4
void* NpcDemoDollTalkRecept::operator new(size_t size, sead::Heap* heap)
{
    void* ptr = heap->tryAlloc(size, 4);
    if (ptr != NULL) {
        std::memset(ptr, 0, size);
    }
    return ptr;
}

// 0x0032FE98 (name is ours)
void DemoDollSetNpcCafeHold::SetArmAnim(HumanModel* model)
{
    if (model->m_AnimIds[HumanModel::ANIM_SLOT_BODY] == HumanAnimName::NPC_CAFE_DRINK_1) {
        model->StopAnim(HumanModel::ANIM_SLOT_ARMS, 0.0f);
    } else {
        model->PlayArmAnim(HumanAnimName::NPC_CAFE_HOLD_1, true, false, 0.0f);
    }
}

// 0x0071C110 slot 0x30
void NpcDemoDollTalkRecept::GetTag5_7(script::IWord* word)
{
    if (m_pSpeaker != this && m_pSpeaker != NULL) {
        m_pSpeaker->GetTag5_7(word);
        return;
    }
    const stage::NpcInfo& info = m_pNpc->m_Info;
    if (info.kind != stage::NpcInfo::KIND_ID) {
        word->Clear();
        return;
    }
    GetVillagerCatchphrase(&info.villager.id, word);
}

// 0x0071C2BC slot 0x44
void NpcDemoDollTalkRecept::GetTag5_35(script::IWord* word, u32 index)
{
    const stage::NpcInfo& info = m_pNpc->m_Info;
    if (info.kind != stage::NpcInfo::KIND_ID) {
        word->Clear();
        return;
    }
    GetVillagerFashionLooks(&info.villager.id, word, index);
}

// 0x007258EC slot 0x138 | virtual slot, introduced by NpcTalkRecept
bool NpcDemoDollTalkRecept::GetName(script::WordFix<9>* name, u8* mode)
{
    const stage::NpcInfo& info = m_pNpc->m_Info;
    switch (info.kind) {
    case stage::NpcInfo::KIND_ID: {
        const u16 villager = info.villager.id;
        script::WordFix<9> word;
        Func56E35C(&word, &villager);
        // male / female
        switch (GetVillagerPersonality(&info.villager.id)) {
        case 0:
        case 1:
        case 2:
        case 3:
            *mode = 0;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            *mode = 1;
            break;
        }
        static_cast<script::IWord*>(name)->Copy(word);
        return true;
    }
    case stage::NpcInfo::KIND_MODEL: {
        if (m_NameIndex != NAME_INDEX_NONE) {
            script::WordFix<9> word;
            GetSpecialNpcName(&word, m_NameIndex);
            *mode = 2;
            static_cast<script::IWord*>(name)->Copy(word);
            return true;
        }
        script::WordFix<9> word;
        Func56E5BC(&word, info.model);
        *mode = 2;
        static_cast<script::IWord*>(name)->Copy(word);
        return true;
    }
    case stage::NpcInfo::KIND_VALUE: {
        const SvPlayer* player = reinterpret_cast<const SvPlayer*>(info.value);
        if (player == NULL) {
            break;
        }
        script::WordFix<9> word;
        const SvPlayerId& id = player->playerInfo.playerData;
        MakePlayerName(&word, id.playerName, id.gender & 1);
        *mode = id.gender & 1;
        static_cast<script::IWord*>(name)->Copy(word);
        return true;
    }
    }
    return false;
}

// 0x00725AC0 slot 0x118 | virtual slot, introduced by NpcTalkRecept
u32 NpcDemoDollTalkRecept::GetVoice()
{
    u32 voice = 0;
    if (m_Voice != 0) {
        return m_Voice;
    }
    const stage::NpcInfo& info = m_pNpc->m_Info;
    switch (info.kind) {
    case stage::NpcInfo::KIND_ID:
        voice = s_DemoDollVoices[GetVillagerPersonality(&info.villager.id)];
        break;
    case stage::NpcInfo::KIND_MODEL: {
        const u16 index = Func724650(&g_UnknownA8513C, info.model);
        if (index != 0xFFFF && g_UnknownA8513C.entries != NULL && index < SPECIAL_NUM) {
            const UnknownA8513C::Entry* entry = &g_UnknownA8513C.entries[index];
            if (entry != NULL) {
                voice = entry->voice;
            }
        }
        break;
    }
    }
    return voice;
}
