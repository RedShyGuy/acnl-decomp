#include "Player/dPlayerApi.h"
#include "ssys/ma/dVec3.h"
#include "ftr/dFtrApi.h"
#include "Other/dProcMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "nw/gfx/res/gfx_ResModel.h"
#include "cfl/dCfl.h"
#include "sead/seadHeapMgr.h"
#include "event/event_Extern.h"
#include "script/dSysPlayerLabel.h"
#include "Bank/bank_Extern.h"
#include "Sv/dSvMyDesign.h"
#include "Bs/dBsSvMgr.h"
#include "Sv/dSvHouse.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "bg/bg_Extern.h"
#include "stage/stage_Extern.h"
#include "Ac/dAcInsectCatcher.h"
#include "stage/stage_Api.h"
#include "Human/human_Extern.h"
#include "Human/dHumanFaceAnimControl.h"
#include "field/dFdInfo.h"
#include "Camera/camera_Api.h"
#include "Bs/dBsSnowBallMgrExtern.h"
#include "demo/demo_Extern.h"
#include "Audio/bgm/dBgmMgr.h"
#include "Sv/dSvMail.h"
#include "Ac/dAcPlayer_ActionPosition.h"
#include "Ac/dAcPlayer.h"
#include "demo/demo_Api.h"
#include "Player/dPlayerWork.h"
#include "Player/player_Extern.h"
#include "netgame/netgame_Api.h"
#include "Human/dHumanAnimName.h"
#include "Sound/dSoundLabel.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvProcExtern.h"
#include "ssys/ma/ma_Math.h"
#include "Player/dBoatSeats.h"
#include "Bs/dBsShowMgr.h"
#include "Player/dPlayerModel.h"
#include "Other/dToolBank.h"
#include "stage/dTransitionMgr.h"
#include "Other/dBitFlag.h"
#include "netgame/dGameGlobals.h"
#include "netgame/dPacketId.h"
#include "time/time_Api.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayerInventory.h"
#include "netgame/dGameFunctions.h"
#include "Item/item_Api.h"
#include "Audio/dAudioObjPlayer.h"
#include <stddef.h>
#include <string.h>

extern const nn::math::VEC3 VEC3_ZERO;

namespace {
// a player number, or the own player for an invalid one (the original masks the valid one)
inline netgame::PlayerNo GetPlayerNoOrOwn(u32 player)
{
    return player < netgame::PLAYER_NO_MAX ? static_cast<netgame::PlayerNo>(player % netgame::PLAYER_NO_MAX)
                                          : netgame::GetMyPlayerNo();
}

// the house (Func6FB278) whose field the player is in (-1: no player or not in a house field)
inline s32 GetHouseOfPlayer(netgame::PlayerNo player)
{
    if (player >= netgame::PLAYER_NO_MAX || PlayerGetActor(player, false) == NULL) {
        return -1;
    }
    const FieldName field = GetFieldName(static_cast<stage::Name>(PlayerGetState(player)->stage));
    if (field < FIELD_NAME_PLAYER_HOUSE_0_1F || field > FIELD_NAME_PLAYER_HOUSE_3_BACK) {
        return -1;
    }
    return Func6FB278(field);
}

// the ATCH_* animations of PlayerStartAtchPose
// 0x00882BA0
const u16 s_AtchAnims[4] = {
    HumanAnimName::ATCH_LEFT,
    HumanAnimName::ATCH_RIGHT,
    HumanAnimName::ATCH_UP,
    HumanAnimName::ATCH_DOWN,
};
} // namespace

// 0x005C075C (name is ours)
bool PlayerIsMenuShowFinished()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    const u16 anim = actor->m_Model.m_AnimIds[HumanModel::ANIM_SLOT_BODY];
    if (anim != HumanAnimName::MENU_SHOW_1 && anim != HumanAnimName::MENU_SHOW_2) {
        return false;
    }
    return actor->m_Model.IsAnimFinished(HumanModel::ANIM_SLOT_BODY);
}

// 0x005C07A4 (name is ours)
bool PlayerSetTemporaryOutfit(const SvPlayerOutfit* outfit, u32 player)
{
    const netgame::PlayerNo no = GetPlayerNoOrOwn(player);
    PlayerOwnWork& own = g_PlayerWork.own;
    if (no >= netgame::PLAYER_NO_MAX || own.unk_0x1C9.Test(no)) {
        return false;
    }
    SvPlayer* netPlayer = SvGetNetPlayer(no);
    if (netPlayer == NULL) {
        return false;
    }
    own.unk_0x1C9.On(no);
    SvPlayerOutfit newOutfit(*outfit);
    newOutfit.unk_0x20 = netPlayer->playerAppearance.playerOutfit.unk_0x20 != 0;
    own.outfits[no] = netPlayer->playerAppearance.playerOutfit;
    netPlayer->playerAppearance.playerOutfit = newOutfit;
    return true;
}

// 0x005C09F4 (name is ours)
bool PlayerStartEatItem(const SvFgName* item, SvFgName* rest, u8 kind)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    if (actor->StartEatItem(item, rest, kind)) {
        return true;
    }
    return false;
}

// 0x005C0A48 (name is ours)
void PlayerStartAtchPose(u8 direction)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return;
    }
    actor->StartAnimation(s_AtchAnims[direction % 4], AcPlayer::TALK_POSE_STAND, NULL, 0.0f, 0, -1, SE_ACT_ATCH_HOI);
}

// 0x005C0AC0 (name is ours)
bool PlayerStartMenuShowOff(const SvFgName* item)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    if (!actor->StartMenuShowOff(item)) {
        return false;
    }
    actor->StartCameraState2();
    return true;
}

// 0x005C0B1C (name is ours)
void PlayerHandleBoatSeatPacket(netgame::PlayerNo sender, const void* data, u32 /* size */, u32 /* target */, u8 /* stage */)
{
    const BoatSeatPacket* packet = static_cast<const BoatSeatPacket*>(data);
    const u32 player = packet->player;
    switch (packet->kind) {
    case BoatSeatPacket::KIND_REQUEST: {
        const s32 seat = PlayerGetBoatSeats()->Assign(player);
        BoatSeatPacket answer;
        answer.player = player;
        answer.seat = seat;
        answer.kind = BoatSeatPacket::KIND_SET;
        netgame::EnqueuePacket(netgame::PACKET_BOAT_SEAT, sender, &answer,
                               sizeof(answer));
        break;
    }
    case BoatSeatPacket::KIND_SET:
        PlayerGetBoatSeats()->Set(player, packet->seat);
        break;
    default:
        PlayerGetBoatSeats()->Clear(player);
        break;
    }
}

// 0x005C0BC0 (name is ours)
void BoatSeats::Set(u32 player, u32 seat)
{
    SetImpl(player, seat);
}

// 0x005C0BD0 (name is ours)
s32 BoatSeats::Assign(u32 player)
{
    const s32 current = m_Seats[player];
    if (current < static_cast<s32>(SEAT_NUM) && current >= 0) {
        return current;
    }
    BitFlag<4> used;
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        used.On(m_Seats[i]);
    }
    for (u32 seat = 0; seat < SEAT_NUM; seat++) {
        if (!used.Test(seat)) {
            SetImpl(player, seat);
            return seat;
        }
    }
    // (no seat is free)
    if (player >= netgame::PLAYER_NO_MAX) {
        return 0;
    }
    if (IsAnySeated()) {
        const s32 seat = Get(player);
        if (seat >= 0 && static_cast<u32>(seat) < SEAT_NUM) {
            return seat;
        }
    }
    return player;
}

// 0x005C0CC4 (name is ours)
void BoatSeats::Clear(u32 player)
{
    if (player < netgame::PLAYER_NO_MAX) {
        m_Seats[player] = -1;
    }
}

// 0x005C0CEC (name is ours)
bool PlayerPutAwayTool(PlayerPocketSlot* pocketSlot)
{
    if (IsSaveIoOnMainData()) {
        return false;
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return false;
    }
    const SvFgName tool(*player->playerAppearance.playerOutfit.GetHeldItem());
    SvPlayerInventory* inventory = &player->inventory;
    if (!tool.Func30BB68()) {
        return false;
    }
    const s32 slot = inventory->FindEmptySlot();
    if (slot == -1) {
        return false;
    }
    Func2BFF98(inventory, slot, &tool, 0, !AcPlayer::IsTourItemOnTourStage(&tool));
    PlayerSetPocketSlot(pocketSlot, slot);
    pocketSlot->isPutAway = 1;
    return true;
}

// 0x005C0DFC (name is ours)
SvFgName PlayerSwapPrevTool(PlayerPocketSlot* pocketSlot)
{
    return PlayerSwapTool(pocketSlot, false);
}

// 0x005C0E04 (name is ours)
SvFgName PlayerSwapTool(PlayerPocketSlot* pocketSlot, bool isNext)
{
    PlayerOwnWork& own = g_PlayerWork.own;
    // (the slot is taken again when it belongs to another player: slot 15 or the first slot without a tool)
    if (pocketSlot->slot < 0 || own.pPlayer == NULL || !pocketSlot->owner.IsValid() ||
        !own.pPlayer->playerInfo.IsSamePersonalId(&pocketSlot->owner)) {
        pocketSlot->slot = 0;
        if (own.pPlayer != NULL) {
            netgame::AssignPersonalId(&pocketSlot->owner, &own.pPlayer->playerInfo);
            own.pPlayer->playerAppearance.playerOutfit.GetHeldItem();
            if (own.pPlayer != NULL) {
                const SvPlayerInventory* inventory = &own.pPlayer->inventory;
                if (!(inventory->GetItem(SvPlayerInventory::SIZE - 1))->Func30BB68()) {
                    pocketSlot->slot = SvPlayerInventory::SIZE - 1;
                } else {
                    for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
                        if (!inventory->GetItem(i)->Func30BB68()) {
                            pocketSlot->slot = i;
                            break;
                        }
                    }
                }
            }
        } else {
            ClearPersonalId(&pocketSlot->owner);
        }
    }
    if (IsSaveIoOnMainData()) {
        return SvFgName::s_Empty;
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return SvFgName::s_Empty;
    }
    const SvFgName held(*player->playerAppearance.playerOutfit.GetHeldItem());
    SvPlayerInventory* inventory = &player->inventory;
    const s32 step = isNext ? 1 : -1;
    const u32 start = pocketSlot->slot % SvPlayerInventory::SIZE;
    u32 last = start;
    s32 offset = 0;
    if (pocketSlot->isLastNext != isNext || pocketSlot->isPutAway) {
        // (the search starts at the slot itself)
        pocketSlot->isPutAway = 0;
        offset = -step;
        last = (start - step) % SvPlayerInventory::SIZE;
        pocketSlot->isLastNext = !isNext;
    }
    for (;;) {
        offset += step;
        const u32 slot = (start + offset) % SvPlayerInventory::SIZE;
        SvPlayerInventory::ItemAppearance appearance;
        const SvFgName item(*inventory->GetItem(slot, &appearance));
        if ((appearance == SvPlayerInventory::ITEM_APPEARANCE_DEFAULT || item.GetKind() == item::KIND_SANTA_SACK) &&
            Func76BA8C(&item)) {
            if (held.Func30BB68()) {
                if (Func769CE4(&held)) {
                    Func2BFF98(inventory, slot, &held, 0, !AcPlayer::IsTourItemOnTourStage(&held));
                } else {
                    Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, true);
                }
            } else if (!held.IsEmpty()) {
                Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, true);
            }
            pocketSlot->slot = slot;
            pocketSlot->isLastNext = isNext;
            return item;
        }
        if (slot == last) {
            return SvFgName::s_Empty;
        }
    }
}

// 0x005C1118 (name is ours)
void PlayerSetPocketSlot(PlayerPocketSlot* pocketSlot, u32 slot)
{
    PlayerOwnWork& own = g_PlayerWork.own;
    if (slot < SvPlayerInventory::SIZE && own.pPlayer != NULL) {
        netgame::AssignPersonalId(&pocketSlot->owner, &own.pPlayer->playerInfo);
        pocketSlot->slot = slot;
        pocketSlot->isLastNext = false;
        pocketSlot->isPutAway = 0;
    }
}

// 0x005C1164 (name is ours)
SvFgName PlayerSwapNextTool(PlayerPocketSlot* pocketSlot)
{
    return PlayerSwapTool(pocketSlot, true);
}

// 0x005C116C (name is ours)
bool PlayerIsMale()
{
    const SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return true;
    }
    return !(player->playerInfo.playerData.gender & 1);
}

// 0x005C119C (name is ours)
AudioObjPlayer* PlayerGetAudioObj(netgame::PlayerNo player)
{
    AcPlayer* actor = PlayerGetActor(player, true);
    return actor != NULL ? &actor->m_Audio : NULL;
}

// 0x005C11B8 (name is ours)
bool PlayerRequestBedLiedown(const ssys::ma::Vec3* position, math::Angle16 angle, bool isRightSide, bool isForced)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (!isForced && actor->m_CurrentAction != PlayerAction::TALK && actor->m_CurrentAction != PlayerAction::WAIT) {
        return false;
    }
    const u8 unknown = !isForced;
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        const SvFgName tool = PlayerGetHeldTool();
        if (IsUmbrella(&tool)) {
            if (actor->StartUmbrellaPutawayToBed(position, angle, isRightSide, unknown)) {
                actor->m_NextAction = PlayerAction::FTR_BED_SLEEP;
                return true;
            }
        } else if (!tool.IsEmpty()) {
            if (actor->StartPutawayHeldItemToBed(position, angle, isRightSide, unknown)) {
                actor->m_NextAction = PlayerAction::FTR_BED_SLEEP;
                return true;
            }
        }
    }
    if (!actor->StartFtrBedLiedown(position, angle, isRightSide, unknown)) {
        return false;
    }
    actor->m_NextAction = PlayerAction::FTR_BED_SLEEP;
    return true;
}

// 0x005C1344
void Func5C1344()
{
    UnknownAAEAD4* flags = &g_PlayerWork.flags;
    flags->Clear(UnknownAAEAD4::FLAG_UNKNOWN_6);
    flags->Clear(UnknownAAEAD4::FLAG_UNKNOWN_13);
}

// 0x005C1368 (name is ours)
SvFgName PlayerGetHeldTool()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return SvFgName::s_Empty;
    }
    return *actor->GetHeldTool();
}

// 0x005C13F4 (name is ours)
bool PlayerIsDoorEnter(netgame::PlayerNo player)
{
    AcPlayer* actor = PlayerGetActor(player, false);
    bool isDoorEnter = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::DOOR_ENTER) {
        isDoorEnter = true;
    }
    return isDoorEnter;
}

// 0x005C1420 (name is ours)
bool PlayerStartFtrBedStandup(u8 unknown5)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_CurrentAction != PlayerAction::LIE_TALK) {
        return false;
    }
    if (!actor->StartFtrBedStandup(static_cast<const ssys::ma::Vec3*>(&actor->m_Position), actor->m_Rotation.y,
                                   unknown5, 2, 1)) {
        return false;
    }
    actor->m_NextAction = PlayerAction::IDLE;
    return true;
}

// 0x005C14A0 (name is ours)
bool PlayerStartDoorEnter(const ssys::ma::Vec3* position, math::Angle16 angle, u8 enterKind, s32 sound, u32 value)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    if (sound >= 0) {
        return actor->StartDoorKnock(position, angle, 0, sound, value);
    }
    return actor->StartDoorEnter(enterKind, position, angle, value, 1);
}

// 0x005C1538 (name is ours)
bool PlayerEndDemoAction()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor != NULL && actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_IS_CONTROLLED)) {
        if (actor->m_CurrentAction == PlayerAction::ROOM_EDIT_BEGIN ||
            actor->m_CurrentAction == PlayerAction::ROOM_EDIT) {
            actor->StartRoomEditEnd();
        } else {
            const PlayerActionInfo* info = actor->GetActionInfo();
            if (info == NULL || !(info->cameraFlags & PlayerActionInfo::CAMERA_FLAG_UNKNOWN_6)) {
                if (!actor->Func6741B4(false)) {
                    Func5C1344();
                    return false;
                }
            }
        }
    }
    Func5C1344();
    return true;
}

// 0x005C15E0 (name is ours)
bool PlayerWakeUp()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || !actor->IsSleeping()) {
        return false;
    }
    return actor->StartRest(6.0f);
}

// 0x005C161C (name is ours)
PlayerFishingState PlayerGetFishingState()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return PLAYER_FISHING_NONE;
    }
    switch (actor->m_CurrentAction) {
    case PlayerAction::ROD_WAIT:
        if (actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_UNKNOWN_36)) {
            return PLAYER_FISHING_NO_FISH;
        }
        return PLAYER_FISHING_WAIT;
    case PlayerAction::ROD_FALL:
    case PlayerAction::ROD_CATCH:
        return PLAYER_FISHING_WAIT;
    case PlayerAction::ROD_CATCH_FALL:
        return PLAYER_FISHING_NO_FISH;
    case PlayerAction::ROD_CAUGHT: {
        SvFgName item;
        item.SetWord(actor->m_State.GetActionData<AcPlayer::ActionRodCaught>()->item);
        if (item.GetKind() == item::KIND_FISH) {
            return PLAYER_FISHING_CAUGHT;
        }
        return PLAYER_FISHING_NO_FISH;
    }
    default:
        return PLAYER_FISHING_NONE;
    }
}

// 0x005C16C8
f32 Func5C16C8(math::Angle16* angle)
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor == NULL) {
        angle->value = 0;
        return 0.0f;
    }
    *angle = actor->m_Stamps[2].stamp.unknownC;
    return actor->m_Stamps[2].unknown10[3] != 0 ? actor->m_Stamps[2].stamp.position.z : 0.0f;
}

// 0x005C1714 (name is ours)
bool PlayerIsBuryAnimEnded()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return true;
    }
    const u16 lastAnim = actor->m_FrameStartAnimId;
    return lastAnim != actor->m_Model.m_AnimIds[HumanModel::ANIM_SLOT_BODY] &&
           lastAnim == HumanAnimName::SCOOP_BURY_1;
}

// 0x005C1760 (name after the address)
bool Func5C1760(ssys::ma::Vec3* position, u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), true);
    if (actor == NULL) {
        return false;
    }
    if (position != NULL) {
        *position = actor->m_MapPositionF;
    }
    return actor->Func7636B4();
}

// 0x005C17AC (name is ours)
bool PlayerIsFtrBedSleep(ssys::ma::Vec3* position, u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), true);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_CurrentAction != PlayerAction::FTR_BED_SLEEP) {
        return false;
    }
    if (position != NULL) {
        *position = actor->m_Position;
    }
    return true;
}

// 0x005C1800 (name is ours)
bool PlayerStartDoorExit(u8 unknown0, u8 unknown1)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    if (actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_UNKNOWN_56)) {
        return true;
    }
    if (g_PlayerWork.unkFlags.Test(PlayerWork::UNK_FLAG_4)) {
        return false;
    }
    return actor->StartDoorExit(unknown0, unknown1);
}

// 0x005C1870 (name is ours)
bool PlayerStartStartle(u8 pose)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartAnimation(HumanAnimName::STARTLE_1, pose, NULL, 0.0f, 0, 0, -1);
}

// 0x005C18DC (name is ours)
bool PlayerSendInstructionManualMail(SvPlayer* player)
{
    const bool flag = player->playerFlags.unk_0x2B_4;
    SvMail mail;
    const SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_NINTENDO_PAPER));
    const bool isLoaded = mail.LoadPlayer("Mail_SP_Nintendo", 1, flag ? 1 : 2, 1, &player->playerInfo, &paper,
                                          30, static_cast<sead::IDelegate1<script::Phrase*>*>(NULL));
    if (!isLoaded) {
        return false;
    }
    mail.Func769154(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_INSTRUCTION_MANUAL)), 0);
    if (!mail.Func2FF418(3, 2, NULL)) {
        return false;
    }
    return true;
}

// 0x005C19EC (name is ours)
void PlayerEndBingo()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return;
    }
    audio::bgm::GetFieldMusic()->RemoveBingo();
    actor->EndFanfares(30);
}

// 0x005C1A2C (name is ours)
HumanModel* PlayerGetHumanModel(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), true);
    if (actor == NULL) {
        return NULL;
    }
    return &actor->m_Model;
}

// 0x005C1A44 (name is ours)
bool PlayerIsApproachDoor(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    bool isApproachDoor = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::APPROACH_DOOR) {
        isApproachDoor = true;
    }
    return isApproachDoor;
}

// 0x005C1A70 (name is ours)
bool PlayerIsTalk(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    if (actor == NULL) {
        return false;
    }
    const u8 action = actor->m_CurrentAction;
    return action == PlayerAction::TALK || action == PlayerAction::SWIM_TALK || action == PlayerAction::SIT_TALK ||
           action == PlayerAction::LIE_TALK;
}

// 0x005C1AAC (name is ours)
bool PlayerIsWaitNpc(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    bool isWaitNpc = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::WAIT_NPC) {
        isWaitNpc = true;
    }
    return isWaitNpc;
}

// 0x005C1AD8 (name is ours)
bool PlayerIsWait(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    bool isWait = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::WAIT) {
        isWait = true;
    }
    return isWait;
}

// 0x005C1B04 (name is ours)
bool PlayerIsRoomEdit(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    if (actor == NULL) {
        return false;
    }
    const u8 action = actor->m_CurrentAction;
    return action == PlayerAction::ROOM_EDIT_BEGIN || action == PlayerAction::ROOM_EDIT;
}

// 0x005C1B30 (name is ours)
bool PlayerIsThink(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    bool isThink = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::THINK) {
        isThink = true;
    }
    return isThink;
}

// 0x005C1B5C (name after the address)
void Func5C1B5C()
{
    g_PlayerWork.unkFlags.On(PlayerWork::UNK_FLAG_5);
    g_PlayerWork.unkFlags.Clear(PlayerWork::UNK_FLAG_1);
}

// 0x005C1B78 (name is ours)
bool PlayerStartApproachDoor(const ssys::ma::Vec3* position, const math::Angle16* angle, u8 next, u8 walkKind,
                             u8 player)
{
    if (!demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartApproachDoor(position, angle, next, 0.0f, walkKind);
}

// 0x005C1BEC (name is ours)
bool PlayerStartApproachDoorEx(const ssys::ma::Vec3* position, const math::Angle16* angle, bool isTalk,
                               u8 walkKind, u8 player)
{
    if (!demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    // (true: ActionApproachDoor::NEXT_TALK, false: NEXT_WAIT)
    return actor->StartApproachDoor(position, angle, !isTalk, 0.0f, walkKind);
}

// 0x005C1C68 (name is ours)
bool PlayerStartWaitNpc(const math::Angle16& angle, bool isUnknown, u8 turnDivisor, u8 unknown4, u8 unknown5)
{
    if (unknown5 == 0 && !demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartWaitNpc(angle, !isUnknown, turnDivisor, unknown4);
}

// 0x005C1CEC (name is ours)
bool PlayerStartAtchPoseAction()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->DoAction(PlayerAction::ATCH_POSE, NULL, false);
}

// 0x005C1D30 (name is ours)
bool PlayerStartPostOpen(const ssys::ma::Vec3* position, math::Angle16 angle)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartPostOpen(position, angle);
}

// 0x005C1E18 (name after the address)
bool Func5C1E18()
{
    if (!demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor == NULL) {
        return false;
    }
    const u8 action = actor->m_CurrentAction;
    return action != PlayerAction::PUTAWAY_HELD_ITEM && action != PlayerAction::UMBRELLA_PUTAWAY;
}

// 0x005C1E5C (name is ours)
bool PlayerIsInBed(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), true);
    if (actor == NULL) {
        return false;
    }
    switch (actor->m_CurrentAction) {
    case PlayerAction::FTR_BED_LIEDOWN:
    case PlayerAction::FTR_BED_SLEEP:
    case PlayerAction::FTR_BED_TURN_PREPARE:
    case PlayerAction::FTR_BED_TURN:
    case PlayerAction::FTR_BED_STANDUP_PREPARE:
    case PlayerAction::FTR_BED_STANDUP:
        return true;
    default:
        return false;
    }
}

// 0x005C1EB0 (name after the address)
void Func5C1EB0()
{
    UnknownAAEAD4* flags = &g_PlayerWork.flags;
    flags->On(UnknownAAEAD4::FLAG_UNKNOWN_4);
}

// 0x005C1EC8 (name is ours)
bool PlayerStartCoffeeServe()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    return actor->DoAction(PlayerAction::COFFEE_SERVE_1, NULL, false);
}

// 0x005C1EF8 (name is ours)
bool PlayerChangeHat(const SvFgName* item, u32 /* unknown */)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    AcPlayer::ActionChangeOutfitItem items[1];
    items[0].item.SetWord(item->GetWord());
    items[0].slot = SvPlayerOutfit::SLOT_HAT;
    return actor->StartChangeOutfit(items, 1, false, true, false);
}

// 0x005C1F58 (name is ours)
bool PlayerPutOnMiiMask(u16 mii)
{
    SvFgName mask;
    mask.MakeMiiMask(mii);
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    AcPlayer::ActionChangeOutfitItem items[2];
    items[0].item.SetWord(mask.GetWord());
    items[0].slot = SvPlayerOutfit::SLOT_HAT;
    items[1].item.SetWord(SvFgName::s_Empty.GetWord());
    items[1].slot = SvPlayerOutfit::SLOT_ACCESSORY;
    return actor->StartChangeOutfit(items, 2, false, true, false);
}

// 0x005C1FF0 (name is ours)
bool PlayerStartChestOpen(u8 unknown)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    const math::Angle16 angle = actor->m_Unknown1534;
    return actor->StartChestOpen(static_cast<const ssys::ma::Vec3*>(&actor->m_Unknown1528), angle, unknown);
}

// 0x005C2044 (name is ours)
bool PlayerStartTrainWalkBegin(u8 player, u8 unknown)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    if (actor == NULL) {
        return false;
    }
    return actor->StartTrainWalkBegin(unknown);
}

// 0x005C206C (name is ours)
bool PlayerStartJankenHoi()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->DoAction(PlayerAction::JANKEN_HOI, NULL, false);
}

// 0x005C20B0 (name is ours)
bool PlayerStartPostClose(const ssys::ma::Vec3* position, math::Angle16 angle, u8 unknown)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartPostClose(position, angle, unknown);
}

// 0x005C2100 (name is ours)
bool PlayerStartFortuneSeiza1(const ssys::ma::Vec3* position, const math::Angle16* angle)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (position == NULL) {
        position = static_cast<const ssys::ma::Vec3*>(&actor->m_Position);
    }
    if (angle == NULL) {
        angle = &actor->m_Rotation.y;
    }
    return actor->StartFortuneSeiza1(position, *angle);
}

// 0x005C214C (name is ours)
void PlayerSetActor(netgame::PlayerNo player, AcPlayer* actor)
{
    if (player < netgame::PLAYER_NO_MAX) {
        g_PlayerWork.actors[player] = actor;
    }
}

// 0x005C216C (name is ours)
bool PlayerStartSleep()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->IsSleeping()) {
        return false;
    }
    if (!PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_NET, false) && !PlayerCanStartPoseTalk(PLAYER_TALK_POSE_SIT, true) && !PlayerCanStartPoseTalk(PLAYER_TALK_POSE_SWIM, true)) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return actor->StartSwimSleep(0.0f);
    }
    if (actor->m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        if (actor->m_State.flags2.Test(PlayerState::FLAG2_SITTING_OTHER)) {
            return actor->StartChairSleep2(0.0f);
        }
        return actor->StartChairSleepWait(0.0f);
    }
    return actor->StartSleep(0.0f);
}

// 0x005C2244 (name after the address)
bool Func5C2244()
{
    if (g_PlayerWork.unkFlags.Test(PlayerWork::UNK_FLAG_5)) {
        return true;
    }
    return false;
}

// 0x005C2260 (name is ours)
oml::framework::Process* PlayerSetStart(netgame::PlayerNo no, const nn::math::VEC3_* position,
                                        const math::Angle16Vec3* rotation, u32 action, u32 arg)
{
    const u32 player = GetPlayerNoOrOwn(no);
    if (player >= netgame::PLAYER_NO_MAX) {
        return NULL;
    }
    return AcPlayer::Create(static_cast<netgame::PlayerNo>(player), position, rotation, action, arg);
}

// 0x005C22B4 (name after the address)
bool Func5C22B4(bool force)
{
    if (demo::IsOrder5Running()) {
        return true;
    }
    return demo::MakeOrder5(force);
}

// 0x005C22D8 (name is ours)
g3d::ResourceLoader* PlayerGetLutLoader()
{
    return &g_PlayerLutLoader;
}

// 0x005C22E4 (name after the address)
const ssys::ma::Vec3* Func5C22E4(netgame::PlayerNo player, bool unknown)
{
    AcPlayer* actor = PlayerGetActor(player, unknown);
    if (actor == NULL) {
        return NULL;
    }
    return static_cast<const ssys::ma::Vec3*>(actor->vf_0x5C());
}

// 0x005C2308 (name is ours)
const ssys::ma::Vec3* PlayerGetMapPosition(netgame::PlayerNo player, bool unknown)
{
    AcPlayer* actor = PlayerGetActor(player, unknown);
    if (actor == NULL) {
        return NULL;
    }
    return &actor->m_MapPositionF;
}

// 0x005C2320 (name is ours)
SvPlayerHouse* PlayerGetHouse(SvPlayer* player)
{
    if (player != NULL) {
        for (u32 i = 0; i < 4; i++) {
            const PlayerSaveNumber save = static_cast<PlayerSaveNumber>(i & 0xFF);
            SvPlayer* candidate;
            if (SvIsValidPlayerSaveNo(save)) {
                candidate = GetGardenPlus()->data.players.Get(save);
            } else if (SvIsNetPlayerSaveNo(save)) {
                const u32 slot = SvGetNetPlayerSlot(save);
                candidate = slot < 4 ? &g_PlayerWork.netPlayerList.players.players[slot] : NULL;
            } else {
                candidate = NULL;
            }
            if (candidate == player) {
                return GetGardenData()->GetPlayerHouse(save);
            }
        }
    }
    return NULL;
}

// 0x005C23E0 (name is ours)
bool PlayerIsBirthdayBlowout()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    bool result = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::BIRTHDAY_BLOWOUT) {
        result = true;
    }
    return result;
}

// 0x005C2410 (name is ours)
bool PlayerIsSwimming(netgame::PlayerNo player)
{
    AcPlayer* actor = PlayerGetActor(player, true);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return true;
    }
    return false;
}

// 0x005C2438 (name is ours)
// the own player plays NPC_BOXING_1, turned towards target if it is given (called by ModuleFtr)
bool PlayerStartBoxing(const ssys::ma::Vec3* target)
{
    if (!PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND, false)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    math::Angle16 angle;
    if (target != NULL) {
        ssys::ma::Vec3 direction;
        direction.x = target->x - actor->m_Position.x;
        direction.y = target->y - actor->m_Position.y;
        direction.z = target->z - actor->m_Position.z;
        ssys::ma::NormalizeIfPossible(&direction);
        angle = math::Angle16::Atan2(direction.x, direction.z);
    }
    actor->StartAnimation(HumanAnimName::NPC_BOXING_1, AcPlayer::TALK_POSE_REST, target != NULL ? &angle : NULL, 0.0f, 1, 0, -1);
    return false;
}

// 0x005C2508 (name is ours)
bool PlayerStartFtrBedLiedownPrepare(const ssys::ma::Vec3* position, math::Angle16 angle, u8 unknown)
{
    if (!PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_NET, false)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartFtrBedLiedownPrepare(position, angle, unknown);
}

// 0x005C256C (name is ours)
bool PlayerStartCoffeeServe2(u8 unknown)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    return actor->StartCoffeeServe2(unknown);
}

// 0x005C2598 (name is ours)
bool PlayerStartBirthdayBlowout()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->DoAction(PlayerAction::BIRTHDAY_BLOWOUT, NULL, false);
}

// 0x005C25DC (name is ours)
bool PlayerChangeAccessory(const SvFgName* item, u32 /* unknown */)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    AcPlayer::ActionChangeOutfitItem items[1];
    items[0].item.SetWord(item->GetWord());
    items[0].slot = SvPlayerOutfit::SLOT_ACCESSORY;
    return actor->StartChangeOutfit(items, 1, false, true, false);
}

// 0x005C263C (name is ours)
bool PlayerStartChangeTool(const SvFgName* item, u8 unknown)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartChangeTool(item, unknown);
}

// 0x005C2684 (name is ours)
bool PlayerChangeTopWear(const SvFgName* item, u32 /* unknown */)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    const SvFgName topWear(*item);
    AcPlayer::ActionChangeOutfitItem items[1];
    items[0].item.SetWord(topWear.GetWord());
    items[0].slot = SvPlayerOutfit::SLOT_TOP_WEAR;
    return actor->StartChangeOutfit(items, 1, false, true, false);
}

// 0x005C270C (name is ours)
bool PlayerStartChestClose(u8 unknown)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartChestClose(unknown);
}

// 0x005C274C (name is ours)
// the own player starts talking (isTalk) or goes back to idle
bool PlayerStartTalk(bool isTalk)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    if (isTalk) {
        return actor->DoAction(PlayerAction::TALK, NULL, false);
    }
    return actor->DoAction(PlayerAction::IDLE, NULL, false);
}

// 0x005C27A8 (name is ours)
bool PlayerChangeOutfit(const SvPlayerOutfit* outfit, u8 isQuick)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartChangeOutfitTo(outfit, true, true, isQuick);
}

// 0x005C27F4 (name is ours)
void PlayerRequestFanfareComplete()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return;
    }
    actor->RequestFanfareComplete(false);
}

// 0x005C281C (name is ours)
void Func5C281C()
{
    g_PlayerWork.unkFlags.Clear(PlayerWork::UNK_FLAG_5);
}

// 0x005C2834 (name is ours)
bool Func5C2834()
{
    const UnknownAAEAD4* flags = &g_PlayerWork.flags;
    return flags->Test(UnknownAAEAD4::FLAG_UNKNOWN_4);
}

// 0x005C2850 (name is ours)
// the number of players with an actor
s32 PlayerGetActorNum()
{
    s32 num = 0;
    for (u32 i = 0; i < 4; i++) {
        if (PlayerGetActor(static_cast<netgame::PlayerNo>(i & 0xFF), false) != NULL) {
            num++;
        }
    }
    return num;
}

// 0x005C28A0 (name is ours)
// the seat of the index-th player with a seat (the players in their order; without seats the player of that number)
u32 PlayerGetBoatSeatOfIndex(u32 index)
{
    if (index < BoatSeats::SEAT_NUM) {
        u32 count = 0;
        for (u32 i = 0; i < 4; i++) {
            const u32 player = i & 0xFF;
            s32 seat;
            if (player < BoatSeats::SEAT_NUM) {
                const BoatSeats& seats = netgame::g_UnknownA83000.boatSeats;
                seat = seats.IsAnySeated() ? seats.Get(player) : static_cast<s32>(player);
            } else {
                seat = 0;
            }
            if (seat < 0) {
                continue;
            }
            if (count == index) {
                return seat;
            }
            count++;
        }
    }
    return index % BoatSeats::SEAT_NUM;
}

// 0x005C2938 (name is ours)
g3d::ResourceLoader* PlayerGetBodyResource()
{
    return &g_PlayerCommonModelLoader;
}

// 0x005C2944 (name is ours)
// the position of the float of the fishing rod of the player (NULL: no tool bank)
const ssys::ma::Vec3* PlayerGetFloatPosition(netgame::PlayerNo player, bool unknown)
{
    AcPlayer* actor = PlayerGetActor(player, unknown);
    if (actor == NULL) {
        return NULL;
    }
    ToolBank* bank = actor->m_Model.GetToolBank();
    if (bank == NULL) {
        return NULL;
    }
    return &bank->m_FloatPosition;
}

// 0x005C29C0 (name is ours)
// the target stage of the entrance the own player goes through (NAME_NONE: none)
stage::Name PlayerGetEntranceTarget()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_ExitIndex < 0) {
        return stage::NAME_NONE;
    }
    return stage::GetTransitionMgr()->GetEntranceTarget(actor->m_ExitIndex);
}

// 0x005C2A08 (name is ours)
bool PlayerIsFortuneSeizaWait()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    bool result = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::FORTUNE_SEIZA_WAIT) {
        result = true;
    }
    return result;
}

// 0x005C2A38 (name is ours)
// (ModuleOutdoor) value receives PlayerActionInfo::unknown4 of the action of the own player (-1: none; 20 during the
// credits); false: the action does not have CAMERA_FLAG_UNKNOWN_1
bool Func5C2A38(u16* value)
{
    u16 dummy;
    if (value == NULL) {
        value = &dummy;
    }
    *value = 0xFFFF;
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    const PlayerActionInfo* info = actor->GetActionInfo();
    if (info == NULL) {
        return false;
    }
    if (actor->m_CreditsState != AcPlayer::CREDITS_STATE_NONE) {
        *value = 20;
        return true;
    }
    if ((info->cameraFlags & PlayerActionInfo::CAMERA_FLAG_UNKNOWN_1) == 0) {
        return false;
    }
    if (actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_UNKNOWN_16)) {
        return true;
    }
    *value = info->unknown4 != 0xFF ? info->unknown4 : 0xFFFF;
    return true;
}

// 0x005C2AD0 (name is ours)
// the player sits on a chair or on the ground (position receives its position)
bool PlayerGetSittingPosition(ssys::ma::Vec3* position, u32 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), true);
    if (actor != NULL && (actor->m_CurrentAction == PlayerAction::FTR_CHAIR_SITTING ||
                          actor->m_CurrentAction == PlayerAction::FTR_CHAIR_SIT_FAIL ||
                          actor->m_CurrentAction == PlayerAction::CHAIR_SIT_TURN)) {
        if (position != NULL) {
            *position = actor->m_Position;
        }
        return true;
    }
    actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), true);
    if (actor != NULL && (actor->m_CurrentAction == PlayerAction::FG_SITTING ||
                          actor->m_CurrentAction == PlayerAction::FG_STANDUP_FAIL ||
                          actor->m_CurrentAction == PlayerAction::CHAIR_SIT_TURN)) {
        if (position != NULL) {
            *position = actor->m_Position;
        }
        return true;
    }
    return false;
}

// 0x005C2B6C (name is ours)
bool PlayerIsExitConnectionWalk(netgame::PlayerNo player)
{
    AcPlayer* actor = PlayerGetActor(player, false);
    bool result = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::EXIT_CONNECTION_WALK) {
        result = true;
    }
    return result;
}

// 0x005C2B98 (name is ours)
// the own player plays NPC_WARMING_2 and once NPC_WARMING_1 (ModuleFtr)
bool PlayerStartWarming()
{
    if (!PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND, false)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    return actor->StartAnimationLoop(HumanAnimName::NPC_WARMING_2, HumanAnimName::NPC_WARMING_1, 4, 1, NULL, 1);
}

// 0x005C2BF0 (name is ours)
bool PlayerChangeShoes(const SvFgName* item, u32 /* unknown */)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    AcPlayer::ActionChangeOutfitItem items[1];
    items[0].item.SetWord(item->GetWord());
    items[0].slot = SvPlayerOutfit::SLOT_SHOES;
    return actor->StartChangeOutfit(items, 1, false, true, false);
}

// 0x005C2C58 (name is ours)
bool PlayerChangeSocks(const SvFgName* item, u32 /* unknown */)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    AcPlayer::ActionChangeOutfitItem items[1];
    items[0].item.SetWord(item->GetWord());
    items[0].slot = SvPlayerOutfit::SLOT_SOCKS;
    return actor->StartChangeOutfit(items, 1, false, true, false);
}

// 0x005C2CC0 (name is ours)
// the own player leaves its action for PlayerActionInfo::interruptAction (only while PlayerCanInterruptAction holds)
bool PlayerInterruptAction()
{
    if (!PlayerCanInterruptAction()) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    return actor->InterruptAction();
}

// 0x005C2CF4 (name is ours)
bool PlayerStartJankenPose()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->DoAction(PlayerAction::JANKEN_POSE, NULL, false);
}

// 0x005C2D38 (name is ours)
bool PlayerStartPutawayHeldItemTalk()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    return actor->StartPutawayHeldItemTalk(1, 0, 0);
}

// 0x005C2D68 (name is ours)
// the own player takes an item that was put down
bool PlayerStartTransactionMail()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->DoAction(PlayerAction::TRANSACTION_MAIL, NULL, false);
}

// 0x005C2DAC (name is ours)
// the own player releases a fish / an insect at position
bool PlayerStartThrowInsectfish(const SvFgName* item, const ssys::ma::Vec3* position, bool unknown)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    return actor->StartThrowInsectfish(item, position, unknown, BsShowMgr::IsInsectShown());
}

// 0x005C2DF0 (name is ours)
// the own player with the fishing rod in ROD_WAIT pulls the rod out (next: AcPlayer::StartRodOut)
bool PlayerStartRodOut(u8 next)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_CurrentAction != PlayerAction::ROD_WAIT) {
        return false;
    }
    ToolBank* bank = actor->m_Model.GetToolBank();
    if (bank == NULL) {
        return false;
    }
    return actor->StartRodOut(&bank->m_FloatPosition, next);
}

// 0x005C2E94 (name is ours)
// the own player in MENU_SHOW_OFF puts the shown item away (BsMenuItem)
bool PlayerStartMenuShowOffPutAway(u8 next)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING) ||
        actor->m_CurrentAction != PlayerAction::MENU_SHOW_OFF) {
        return false;
    }
    const PlayerActionMenuShowOff* data = actor->m_State.GetActionData<PlayerActionMenuShowOff>();
    SvFgName item;
    item.SetWord(data->item);
    actor->EndCameraState();
    actor->StartPutAway(&item, 0, next, HumanAnimName::MENU_PUTAWAY_1, 2, &VEC3_ZERO);
    return true;
}

// 0x005C2F54 (name is ours)
// the own player receives a tool (ModulePlayerGhost): into the hand, the held tool into the pockets first, or the new
// one into the pockets (PlayerGetToolReceiveMode)
bool PlayerReceiveTool(const SvFgName* item)
{
    if (!item->Func30BB68()) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || IsSaveIoOnMainData()) {
        return false;
    }
    SvPlayer* player = g_PlayerWork.own.pPlayer;
    if (player == NULL) {
        return false;
    }
    SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
    switch (PlayerGetToolReceiveMode()) {
    case PLAYER_TOOL_RECEIVE_SWAP:
        Func2BFDE0(&player->inventory, outfit->GetHeldItem(), 0, 1);
        // fall through
    case PLAYER_TOOL_RECEIVE_HAND:
        outfit->heldItem = *item;
        actor->UpdateAppearance();
        actor->m_ActionFlags.On(AcPlayer::ACTION_FLAG_NEED_RETRIEVE_TOOL);
        actor->m_State.flags.On(PlayerState::FLAG_RETRIEVE_TOOL);
        break;
    case PLAYER_TOOL_RECEIVE_POCKETS:
        Func2BFDE0(&player->inventory, item, 0, 1);
        break;
    }
    return true;
}

// 0x005C75F4 (name is ours)
PlayerToolReceiveMode PlayerGetToolReceiveMode()
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return PLAYER_TOOL_RECEIVE_NONE;
    }
    const SvFgName held(*player->playerAppearance.playerOutfit.GetHeldItem());
    if (held.IsEmpty()) {
        return PLAYER_TOOL_RECEIVE_HAND;
    }
    if (player->inventory.FindEmptySlot() < 0) {
        return PLAYER_TOOL_RECEIVE_NONE;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    const SvFgName tool(actor != NULL ? *actor->GetHeldTool() : SvFgName::s_Empty);
    if (Func76BA8C(&tool)) {
        return PLAYER_TOOL_RECEIVE_POCKETS;
    }
    return PLAYER_TOOL_RECEIVE_SWAP;
}

// 0x005C3DC8 (name is ours)
bool PlayerCanReceiveTool()
{
    return PlayerGetToolReceiveMode() != PLAYER_TOOL_RECEIVE_NONE;
}

// 0x005C304C (name is ours)
// the player gets the letter "Mail_SP_Star" (one of three texts on the night sky paper) with an item of
// GROUP_FEATURED_FURNITURE (SvPlayer::Func6BE93C); false: it was not sent
bool PlayerSendStarMail(SvPlayer* player)
{
    SvMail mail;
    const SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_NIGHT_SKY_PAPER));
    if (!mail.Func306374("Mail_SP_Star", GetRandom(3) + 1, &player->playerInfo, &paper, 20, NULL)) {
        return false;
    }
    // 0x00A85480 (guard 0x00954F78)
    static SvFgNameSet s_Items;
    s_Items.Clear();
    s_Items.SetupFgNameSet(item::GROUP_FEATURED_FURNITURE);
    if (!s_Items.RemoveUnlocked(player)) {
        s_Items.Clear();
        s_Items.SetupFgNameSet(item::GROUP_FEATURED_FURNITURE);
    }
    const SvFgName item = s_Items.PickFgName();
    mail.Func769154(item, 0);
    return mail.Func2FF418(3, 1, NULL);
}

// 0x005C0CD4 (name is ours)
BoatSeats::BoatSeats()
{
    std::memset(m_Seats, -1, sizeof(m_Seats));
}

// 0x005C1A20 (name is ours)
BoatSeats* PlayerGetBoatSeats()
{
    return &netgame::g_UnknownA83000.boatSeats;
}

// 0x005C1DA0 (name is ours)
u32 PlayerGetBoatSeat(netgame::PlayerNo player)
{
    if (player >= netgame::PLAYER_NO_MAX) {
        return player % netgame::PLAYER_NO_MAX;
    }
    const BoatSeats& seats = netgame::g_UnknownA83000.boatSeats;
    if (seats.IsAnySeated()) {
        const s32 seat = seats.Get(player);
        if (seat >= 0 && static_cast<u32>(seat) < BoatSeats::SEAT_NUM) {
            return seat;
        }
    }
    return player;
}

// 0x005C4558 (name is ours)
void PlayerRequestBoatSeat()
{
    const netgame::PlayerNo my = netgame::GetMyPlayerNo();
    if (my >= netgame::PLAYER_NO_MAX || netgame::g_UnknownA83000.boatSeats.Get(my) >= 0) {
        return;
    }
    if (!netgame::IsMultiplePlayer() || netgame::IsHost()) {
        PlayerGetBoatSeats()->Assign(0);
        return;
    }
    BoatSeatPacket packet;
    packet.player = netgame::GetMyPlayerNo();
    packet.kind = BoatSeatPacket::KIND_REQUEST;
    netgame::EnqueuePacket(netgame::PACKET_BOAT_SEAT, netgame::PLAYER_NO_HOST, &packet, sizeof(packet));
}

// 0x005C771C (name is ours)
void PlayerClearBoatSeat()
{
    BoatSeats& seats = netgame::g_UnknownA83000.boatSeats;
    seats.Clear(netgame::GetMyPlayerNo());
    if (!netgame::IsMultiplePlayer()) {
        return;
    }
    BoatSeatPacket packet;
    packet.player = netgame::GetMyPlayerNo();
    packet.kind = BoatSeatPacket::KIND_CLEAR;
    netgame::EnqueuePacket(netgame::PACKET_BOAT_SEAT, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
}

// 0x005C9C70 (name is ours)
bool PlayerHasBoatSeat(netgame::PlayerNo player)
{
    if (player >= netgame::PLAYER_NO_MAX) {
        return true;
    }
    return netgame::g_UnknownA83000.boatSeats.Get(player) >= 0;
}

// 0x005C9D54 (name is ours)
bool PlayerRestoreOutfit(u32 player)
{
    const netgame::PlayerNo no = GetPlayerNoOrOwn(player);
    PlayerOwnWork& own = g_PlayerWork.own;
    if (no >= netgame::PLAYER_NO_MAX || !own.unk_0x1C9.Test(no)) {
        return false;
    }
    own.unk_0x1C9.Clear(no);
    SvPlayer* netPlayer = SvGetNetPlayer(no);
    if (netPlayer == NULL) {
        return false;
    }
    netPlayer->playerAppearance.playerOutfit = own.outfits[no];
    own.outfits[no].Clear();
    return true;
}


// 0x005C99E4 (name is ours)
void BeanLandList::Update()
{
    isLastSet = false;
    const bool isFirstUsed = frames[0] != 0;
    for (u32 i = 0; i < NUM; i++) {
        if (frames[i] == 0) {
            continue;
        }
        frames[i]--;
        if (isFirstUsed && frames[i] == 0 && frames[0] == 0) {
            isLastSet = true;
            last = positions[i];
            return;
        }
    }
}

// 0x005C9A88 (name is ours)
void BeanLandList::Add(const ssys::ma::Vec3* position, u8 num)
{
    if (num == 0) {
        return;
    }
    for (u32 i = 0; i < NUM; i++) {
        if (frames[i] == 0) {
            positions[i] = *position;
            frames[i] = num;
            return;
        }
    }
}

// 0x005C9AE8 (name is ours)
BeanLandList::BeanLandList() : isLastSet(false), last(VEC3_ZERO)
{
    for (u32 i = 0; i < NUM; i++) {
        positions[i] = ssys::ma::Vec3(0.0f, 0.0f, 0.0f);
        frames[i] = 0;
    }
}

// 0x005C13AC | libgarden [tier A]
// (the map position (unit) of a player; 0, 0 without a player)
bool PlayerGetPosition(long& x, long& z, netgame::PlayerNo player, bool unknown)
{
    const AcPlayer* actor = PlayerGetActor(player, unknown);
    if (actor == NULL) {
        z = 0;
        x = 0;
        return false;
    }
    x = actor->m_MapPosition.x;
    z = actor->m_MapPosition.z;
    return true;
}

// 0x005C1DFC (name is ours)
AcPlayer* PlayerGetActorCopy(netgame::PlayerNo player, bool unknown)
{
    return PlayerGetActor(player, unknown);
}

// 0x005C1E00 (name is ours)
PlayerModel* PlayerGetModel(netgame::PlayerNo player)
{
    AcPlayer* actor = PlayerGetActor(player, true);
    if (actor == NULL) {
        return NULL;
    }
    return &actor->m_Model;
}

// 0x005C31E8 (name after the address)
// clears what Func5C1EB0 sets
void Func5C31E8()
{
    UnknownAAEAD4* flags = &g_PlayerWork.flags;
    flags->Clear(UnknownAAEAD4::FLAG_UNKNOWN_4);
}

// 0x005C3200 (name is ours)
// the unit in front of position in the direction angle (AcPlayer::GetPositionInFront)
void PlayerGetUnitInFront(s32* x, s32* z, const ssys::ma::Vec3* position, math::Angle16 angle)
{
    ssys::ma::Vec3 front;
    AcPlayer::GetPositionInFront(&front, position, angle);
    FdInfo::ToUnit(*x, *z, front);
}

// 0x005C32B8 (name after the address)
// camera::GetTransitionFramesLeft while the arrival type is PLAYER_ARRIVAL_UNKNOWN_1 (else 0)
u32 Func5C32B8()
{
    if (g_PlayerWork.own.arrivalType != PLAYER_ARRIVAL_UNKNOWN_1) {
        return 0;
    }
    return camera::GetTransitionFramesLeft();
}

// 0x005C32D8 (name is ours)
// the own player may leave its action for PlayerActionInfo::interruptAction (PlayerInterruptAction): not while the
// flags FLAG_UNKNOWN_3/4 or UNK_FLAG_5 are set or the credits run; the net is swung without an insect or the action
// has a kind 1..5 in the high bits of PlayerActionInfo::unknown5
bool PlayerCanInterruptAction()
{
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_4) ||
        g_PlayerWork.unkFlags.Test(PlayerWork::UNK_FLAG_5) ||
        g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_3)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (demo::IsCreditsRunning()) {
        return false;
    }
    const PlayerActionInfo* info = actor->GetActionInfo();
    if (info == NULL) {
        return false;
    }
    if (actor->m_CurrentAction == PlayerAction::NET_SWING && actor->m_InsectCatcher.pInsect == NULL) {
        return true;
    }
    switch (info->unknown5 >> 4) {
    case PlayerActionInfo::TALK_POSE_UNKNOWN_1:
    case PlayerActionInfo::TALK_POSE_STAND:
    case PlayerActionInfo::TALK_POSE_SIT:
    case PlayerActionInfo::TALK_POSE_LIE:
    case PlayerActionInfo::TALK_POSE_SWIM:
        return true;
    default:
        return false;
    }
}

// 0x005C3238 | libgarden [tier A]
const ssys::ma::Vec3* PlayerGetPositionForCamera()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor == NULL) {
        return NULL;
    }
    // 0x00A853C8 (guard 0x00954F70)
    static ssys::ma::Vec3 s_Position;
    s_Position = actor->GetCameraPosition();
    return &s_Position;
}

// 0x005C339C (name is ours)
// the player has an actor that is not hidden (PlayerAction::HIDE)
bool PlayerIsShown(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    if (actor == NULL) {
        return false;
    }
    return actor->m_CurrentAction != PlayerAction::HIDE;
}

// 0x005C33C0 (name is ours)
bool PlayerIsChangingOutfit()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    bool isChangeOutfit = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::CHANGE_OUTFIT) {
        isChangeOutfit = true;
    }
    return isChangeOutfit;
}

// 0x005C33F0 (name after the address)
// PlayerActionInfo::CAMERA_FLAG_UNKNOWN_5 of the action of the player (also a hidden one)
bool Func5C33F0(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), true);
    if (actor == NULL) {
        return false;
    }
    const PlayerActionInfo* info = actor->GetActionInfo();
    if (info == NULL) {
        return false;
    }
    return (info->cameraFlags & PlayerActionInfo::CAMERA_FLAG_UNKNOWN_5) != 0;
}

// 0x005C3420 (name is ours)
bool PlayerIsEnterConnectionWalk(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    bool isEnterConnectionWalk = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::ENTER_CONNECTION_WALK) {
        isEnterConnectionWalk = true;
    }
    return isEnterConnectionWalk;
}

// 0x005C344C (name after the address)
bool PlayerReplaceHeldItems1(const SvFgName* item)
{
    return PlayerReplaceHeldItems(item, 1);
}

// 0x005C3454 (name is ours)
// the own player stands up from SIT_TALK on side (FTR_CHAIR_STANDUP; true when it does not sit and talk)
bool PlayerStandUpFromSitTalk(u8 side)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_CurrentAction != PlayerAction::SIT_TALK) {
        return true;
    }
    if (!actor->StartFtrChairStandup(&static_cast<const ssys::ma::Vec3&>(actor->m_Position), actor->m_Rotation.y, side,
                                     2, 0)) {
        return false;
    }
    actor->m_NextAction = PlayerAction::IDLE;
    return true;
}

// 0x005C34C8 (name is ours)
// the player turns its head to target (AcPlayer::SetHeadTarget)
bool PlayerSetHeadTarget(const ssys::ma::Vec3* target, u32 frames, s16 divisor, s16 returnDivisor, u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    if (actor == NULL) {
        return false;
    }
    return actor->SetHeadTarget(target, frames, divisor, returnDivisor);
}

// 0x005C3508 (name after the address)
bool PlayerStartStandTalk()
{
    return PlayerStartPoseTalk(PLAYER_TALK_POSE_STAND, true) != 0;
}

// 0x005C3524 (name is ours)
// the own player starts to edit the room (ROOM_EDIT_BEGIN; true while it edits already, false while it ends)
bool PlayerStartRoomEdit()
{
    if (!PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_SIT | PLAYER_TALK_POSE_LIE, false)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    switch (actor->m_CurrentAction) {
    case PlayerAction::ROOM_EDIT_BEGIN:
    case PlayerAction::ROOM_EDIT:
        return true;
    case PlayerAction::ROOM_EDIT_END:
        return false;
    default:
        if (actor->StartRoomEditBegin()) {
            return true;
        }
        return false;
    }
}

// 0x005C3580 (name is ours)
// the face of the own player plays NML_WAIT_1
bool PlayerPlayFaceWait()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    HumanFaceAnimControl* face = actor->m_Model.GetFaceCtrl();
    if (face == NULL) {
        return false;
    }
    face->PlayAnimA(HumanAnimName::NML_WAIT_1, 0.0f, 1, 1.0f, false);
    return true;
}

// 0x005C35D0 (name is ours)
// the own player starts to think (THINK; not while the flags FLAG_UNKNOWN_4 or UNK_FLAG_5 are set)
bool PlayerStartThink()
{
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_4) ||
        g_PlayerWork.unkFlags.Test(PlayerWork::UNK_FLAG_5)) {
        return false;
    }
    if (!PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_UNKNOWN_4, true)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_CurrentAction == PlayerAction::THINK) {
        return false;
    }
    return actor->StartThink(AcPlayer::GetInterruptIdleFrame());
}

// 0x005C3654 (name is ours)
// the kind of the tool the own player holds: the net while it poses or swings it; otherwise only with
// ACTION_FLAG_UNKNOWN_30, then the tools from the axe to the megaphone except the net, the umbrella and the balloon
// (PARAM_KIND_NUM for them and all other kinds)
item::ParamKind PlayerGetUsedToolKind()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return item::PARAM_KIND_NONE;
    }
    const item::ParamKind kind = GetItemParamKind(actor->GetHeldTool());
    if (kind == item::PARAM_KIND_NET && (IsNetPoseAnim(actor->m_Model.m_AnimIds[HumanModel::ANIM_SLOT_BODY]) ||
                                         actor->m_CurrentAction == PlayerAction::NET_SWING)) {
        return kind;
    }
    if (!actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_UNKNOWN_30)) {
        return item::PARAM_KIND_NONE;
    }
    switch (kind) {
    case item::PARAM_KIND_AXE:
    case item::PARAM_KIND_FISHING_ROD:
    case item::PARAM_KIND_SHOVEL:
    case item::PARAM_KIND_WATERING_CAN:
    case item::PARAM_KIND_DANDELION_PUFFS:
    case item::PARAM_KIND_TOY_HAMMER:
    case item::PARAM_KIND_SLINGSHOT:
    case item::PARAM_KIND_SPARKLER:
    case item::PARAM_KIND_PARTY_POPPER:
    case item::PARAM_KIND_BUBBLE_WAND:
    case item::PARAM_KIND_MEGAPHONE:
        return kind;
    default:
        return item::PARAM_KIND_NUM;
    }
}

// 0x005C3708 (name is ours)
// the own player is controlled; sets its ACTION_FLAG_UNKNOWN_31 (AcPlayer::Func65E5BC)
bool PlayerCanReturn()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    return actor->Func65E5BC();
}

// 0x005C372C (name is ours)
bool PlayerEndEmoticonAction()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    return actor->EndEmoticonAction();
}

// 0x005C3750 (name is ours)
// the save number of the own player is a valid one (IsNetPlayerSaveValid for the own player)
bool PlayerIsOwnSaveValid()
{
    return SvIsValidPlayerSaveNo(SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO));
}

// 0x005C378C (name is ours)
// AcPlayer::m_Unknown870 of the player (NULL without an actor or while it is clear)
AcPlayer::Unknown870* PlayerGetUnknown870(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    if (actor == NULL) {
        return NULL;
    }
    AcPlayer::Unknown870* unknown = &actor->m_Unknown870;
    if (unknown->unknown0 == 11) {
        return NULL;
    }
    return unknown;
}

// 0x005C37B0 (name is ours)
// the position of the player actor (NULL without one)
const ssys::ma::Vec3* PlayerGetActorPosition(u8 player, bool includeHidden)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), includeHidden);
    if (actor == NULL) {
        return NULL;
    }
    return &static_cast<const ssys::ma::Vec3&>(actor->m_Position);
}

// 0x005C37C4 (name after the address)
// PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_NET, false) while the own player does not disappear
bool Func5C37C4()
{
    return PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_NET, false) && !PlayerIsDisappearing(netgame::PLAYER_NO_MAX);
}

// 0x005C37F4 (name after the address)
// PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_SIT | PLAYER_TALK_POSE_LIE | PLAYER_TALK_POSE_SWIM | PLAYER_TALK_POSE_UNKNOWN_4, true) while the own player does not disappear
bool Func5C37F4()
{
    if (PlayerIsDisappearing(netgame::PLAYER_NO_MAX)) {
        return false;
    }
    return PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_SIT | PLAYER_TALK_POSE_LIE | PLAYER_TALK_POSE_SWIM | PLAYER_TALK_POSE_UNKNOWN_4, true);
}

// 0x005C3820 (name after the address)
// (the house editor of the room menu may be used)
bool Func5C3820()
{
    return PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_SIT | PLAYER_TALK_POSE_LIE, false);
}

// 0x005C382C (name after the address)
// PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_UNKNOWN_4, true) while the flags
// FLAG_UNKNOWN_4 and UNK_FLAG_5 are clear
bool Func5C382C()
{
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_4) ||
        g_PlayerWork.unkFlags.Test(PlayerWork::UNK_FLAG_5)) {
        return false;
    }
    return PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_UNKNOWN_4, true);
}

// 0x005C3870 (name is ours)
bool PlayerIsAutocampDance(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    bool isAutocampDance = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::AUTOCAMP_DANCE) {
        isAutocampDance = true;
    }
    return isAutocampDance;
}

// 0x005C389C (name is ours)
bool PlayerIsSignboardWait()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    bool isSignboardWait = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::SIGNBOARD_WAIT) {
        isSignboardWait = true;
    }
    return isSignboardWait;
}

// 0x005C38CC (name is ours)
// the save number of the player is a valid one (PlayerIsOwnSaveValid is the same for the own player)
bool IsNetPlayerSaveValid(netgame::PlayerNo player)
{
    return SvIsValidPlayerSaveNo(SvGetPlayerSaveNo(player));
}

// 0x005C3910 (name is ours)
// the own player puts on the bottom wear item (not while swimming)
bool PlayerChangeBottomWear(const SvFgName* item, u32 /* unknown */)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    const SvFgName bottomWear(*item);
    AcPlayer::ActionChangeOutfitItem items[1];
    items[0].item.SetWord(bottomWear.GetWord());
    items[0].slot = SvPlayerOutfit::SLOT_BOTTOM_WEAR;
    return actor->StartChangeOutfit(items, 1, false, true, false);
}

// 0x005C3998 (name after the address)
// sets FLAG_UNKNOWN_10 (Func5C4E10 takes it)
void Func5C3998()
{
    g_PlayerWork.flags.On(UnknownAAEAD4::FLAG_UNKNOWN_10);
}

// 0x005C39B0 (name is ours)
// the player approaches a door (APPROACH_DOOR; isTalk: ActionApproachDoor::NEXT_TALK, else NEXT_WAIT; only while an
// order revoked the control of the player and not while swimming)
bool PlayerStartApproachDoor(const ssys::ma::Vec3* position, const math::Angle16* angle, bool isTalk, f32 frame,
                             u8 player)
{
    if (!demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartApproachDoor(position, angle, !isTalk, frame, AcPlayer::WALK_KIND_DEFAULT);
}

// 0x005C3A34 (name after the address)
u32 PlayerStartStandOrNetTalk()
{
    return PlayerStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_NET, false);
}

// 0x005C3A40 (name is ours)
// the own player talks or stands (TALK or IDLE; not while swimming)
bool PlayerStartTalkOnLand(bool isTalk)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    if (isTalk) {
        return actor->DoAction(PlayerAction::TALK);
    }
    return actor->DoAction(PlayerAction::IDLE);
}

// 0x005C3A9C (name is ours)
// the own player sets off a party popper and talks afterwards
bool PlayerStartCrackerSetoff()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    return actor->StartCrackerSetoff(true);
}

// 0x005C3AC4 (name is ours)
// a mosquito stings the own player (STING_MOSQUITO; not while swimming)
bool PlayerStartStingMosquito()
{
    if (PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_NET, false) || PlayerIsStandingNpcEmoticon()) {
        AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
        if (actor != NULL && !actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
            return actor->DoAction(PlayerAction::STING_MOSQUITO);
        }
    }
    return false;
}

// 0x005C3B2C (name is ours)
// the own player releases an insect (PlayerStartThrowInsectfish at VEC3_ZERO)
bool PlayerStartReleaseInsect(const SvFgName* item, bool unknown)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    return actor->StartThrowInsectfish(item, &VEC3_ZERO, unknown, BsShowMgr::IsInsectShown());
}

// 0x005C3B70 (name is ours)
// the own player buries item at the unit x, z (BURY_ITEM; not while swimming; isOrdered: demo::PLAYER_THINK is
// ordered); the last argument tells a pitfall seed
bool PlayerStartBuryItem(s32 x, s32 z, bool isOrdered, const SvFgName* item)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartScoopFillHole(x, z, isOrdered, true, item->GetKind() == item::KIND_PITFALL_SEED);
}

// 0x005C3BEC (name is ours)
// on an outdoor stage: the water in front of the own player where a fish is released (its position into position)
bool PlayerFindReleaseWater(ssys::ma::Vec3* position)
{
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return false;
    }
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor == NULL) {
        return false;
    }
    ssys::ma::Vec3 from = actor->m_Position;
    return Func6F95A8(position, &from, actor->m_Rotation.y, 16, 62.0f, FdInfo::UNIT_WORLD_SIZE_HALF_XF);
}

// 0x005C3C7C (name is ours)
// sends the state of the player to the other players (in a network game)
void PlayerSendState(netgame::PlayerNo player, const PlayerState* state)
{
    if (netgame::IsMultiplePlayer()) {
        netgame::EnqueuePacket(netgame::s_PlayerStatePackets[player & 3], netgame::PLAYER_NO_TARGET_ALL, state,
                               sizeof(PlayerState));
    }
}

// 0x00766E44 (name is ours)
bool AcPlayer::IsSaveValid() const
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return PlayerIsOwnSaveValid();
    }
    return SvIsValidPlayerSaveNo(SvGetPlayerSaveNo(static_cast<netgame::PlayerNo>(m_PlayerNo)));
}

// 0x00764C60 (name is ours)
const ssys::ma::Vec3* AcPlayer::GetHouseFrontPosition() const
{
    // 0x00986754 (guard 0x0094EF74)
    static ssys::ma::Vec3 s_Position;
    s_Position = static_cast<const ssys::ma::Vec3&>(m_Position);
    if (!IsSaveValid()) {
        return NULL;
    }
    const PlayerSaveNumber save = SvGetPlayerSaveNo(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (!IsStructurePlaced(save)) {
        return NULL;
    }
    nn::math::VEC3_ position;
    GetStructurePosition(&position, save);
    position.z += FdInfo::UNIT_WORLD_SIZE_XF;
    position.y = FdInfo::GetHeight(static_cast<const ssys::ma::Vec3&>(position), FIELD_NAME_CURRENT);
    s_Position = static_cast<const ssys::ma::Vec3&>(position);
    return &s_Position;
}

// 0x005C3CBC (name is ours)
// the position in front of the house of the own player (AcPlayer::GetHouseFrontPosition), else its position
// (VEC3_ZERO without an actor)
void PlayerGetHouseFrontPosition(ssys::ma::Vec3* out)
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor == NULL) {
        *out = VEC3_ZERO;
        return;
    }
    const ssys::ma::Vec3* position = actor->GetHouseFrontPosition();
    if (position == NULL) {
        *out = actor->m_Position;
        return;
    }
    *out = *position;
}

// 0x005C3D1C (name is ours)
// the position of an item in the left hand of the player (the bone with the offset of AcPlayer::GetHandItemOffset)
bool PlayerGetHandItemPosition(ssys::ma::Vec3* out, netgame::PlayerNo player)
{
    if (out == NULL) {
        return false;
    }
    HumanModel* model = PlayerGetHumanModel(player);
    if (model == NULL) {
        return false;
    }
    ssys::ma::Vec3 bone;
    model->GetBonePosition(&bone, model->m_BoneIndices[HumanModel::BONE_L_HAND], true);
    bone.x += PLAYER_CONST_887A30;
    bone.y += PLAYER_CONST_887A34;
    bone.z += PLAYER_CONST_887A38;
    *out = bone;
    return true;
}

// 0x005C3DDC | libgarden [tier A]
const PlayerState* PlayerGetState(netgame::PlayerNo player)
{
    if (player >= netgame::PLAYER_NO_MAX) {
        return &g_PlayerWork.states[0];
    }
    PlayerState* state = &g_PlayerWork.states[player];
    // (the state and the data of the action are shared by the network game)
    const void* shared = netgame::GetState(netgame::s_PlayerStates[player]);
    if (shared != NULL) {
        memcpy(static_cast<void*>(state), shared, offsetof(PlayerState, pad));
    }
    const void* action = netgame::GetState(netgame::s_PlayerActionStates[player]);
    if (action != NULL) {
        memcpy(state->action, action, sizeof(state->action));
    }
    return state;
}

// 0x005C3E9C (name is ours)
AcPlayer* PlayerGetActorEntry(netgame::PlayerNo player, bool includeHidden)
{
    // a forwarder: the functions of this file call it and ARMCC inlines it there (which is why they
    // load player before includeHidden); armlink replaced its tail call by a nop, so it falls into
    // PlayerGetActor
    return PlayerGetActor(player, includeHidden);
}

// 0x005C3EA0 | libgarden [tier A]
// the actor of the player (PLAYER_NO_MAX and above: the own player); NULL when it is not on the current stage (a
// remote player) or, without includeHidden, while its action is HIDE
AcPlayer* PlayerGetActor(netgame::PlayerNo player, bool includeHidden)
{
    const u32 no = player < netgame::PLAYER_NO_MAX ? player & 3 : netgame::GetMyPlayerNo();
    if (no >= netgame::PLAYER_NO_MAX) {
        return NULL;
    }
    AcPlayer* actor = g_PlayerWork.actors[no];
    if (actor == NULL) {
        return NULL;
    }
    if (!actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_IS_CONTROLLED) &&
        PlayerGetState(static_cast<netgame::PlayerNo>(no))->stage != stage::GetCurrent()) {
        return NULL;
    }
    if (!includeHidden && actor->m_CurrentAction == PlayerAction::HIDE) {
        return NULL;
    }
    return actor;
}

// 0x005C3F40 (name after the address)
bool Func5C3F40()
{
    return PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_NET, false);
}

// 0x005C3F4C (name is ours)
// the own player fishes (one of the actions from ROD_BEGIN to ROD_CAUGHT)
bool PlayerIsFishing()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_CurrentAction == PlayerAction::ROD_BEGIN || actor->m_CurrentAction == PlayerAction::ROD_OUT) {
        return true;
    }
    actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    switch (actor->m_CurrentAction) {
    case PlayerAction::ROD_WAIT:
    case PlayerAction::ROD_FALL:
    case PlayerAction::ROD_CATCH:
    case PlayerAction::ROD_CATCH_FALL:
        return true;
    case PlayerAction::ROD_CAUGHT: {
        // (the original reads the kind of the caught item and returns true either way)
        SvFgName item;
        item.SetWord(actor->m_State.GetActionData<AcPlayer::ActionRodCaught>()->item);
        item.GetKind();
        return true;
    }
    default:
        return false;
    }
}

// 0x005C3FF0 (name is ours)
bool PlayerIsEnterConnectionStair(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    bool isEnterConnectionStair = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::ENTER_CONNECTION_STAIR) {
        isEnterConnectionStair = true;
    }
    return isEnterConnectionStair;
}

// 0x005C401C (name after the address)
bool PlayerRestoreHeldItems0()
{
    return PlayerRestoreHeldItems(0);
}

// 0x005C4024 (name after the address)
u32 PlayerStartStandOrSwimTalk()
{
    return PlayerStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_SWIM, true);
}

// 0x005C4030 (name is ours)
// the own player shows the emoticon (AcPlayer::DoEmoticonAction; without isForced only while PlayerCanUseReaction allows it,
// and the NPCs are told; endKind 0 in the photo booth)
bool PlayerDoEmoticon(u8 emoticon, u32 endKind, u32 isLoop, const math::Angle16* angle, u32 isForced)
{
    if (!isForced && !PlayerCanUseReaction()) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    const u32 kind = stage::GetCurrent() == stage::NAME_PHOTO_BOX ? 0 : endKind;
    return actor->DoEmoticonAction(static_cast<EmoticonId>(emoticon), kind, 0, 0, 0, angle, !isForced, isLoop);
}

namespace {

// a part of the own outfit that shows the design slot is taken off (replaced by an empty item)
inline void AddDesignPart(AcPlayer::ActionChangeOutfitItem* items, u32* itemNum,
                                        const SvPlayerOutfit* outfit,
                                        const SvFgName* (SvPlayerOutfit::*get)() const, s32 slot, u8 outfitSlot)
{
    if (((outfit->*get)())->Func30F704() && (outfit->*get)()->Func76CAE0() == slot) {
        AcPlayer::ActionChangeOutfitItem* entry = &items[*itemNum];
        entry->item.SetWord(SvFgName::s_Empty.GetWord());
        entry->slot = outfitSlot;
        (*itemNum)++;
    }
}

} // namespace

// 0x005C40F0 (name is ours)
// the own player takes off the hat, top wear, under top wear and held item that show one of the designs (slots of
// SvPlayer::patterns; called when designs were replaced); the change is animated unless it only takes off the under top
// wear or the held item indoors
bool PlayerTakeOffDesigns(const BitFlag<10>* designs)
{
    const SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return false;
    }
    const SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
    AcPlayer::ActionChangeOutfitItem items[4];
    u32 itemNum = 0;
    bool isUnderTopWear = false;
    bool isHeldItem = false;
    for (u32 i = 0; i < BitFlag<10>::BIT_NUM; i++) {
        if (!designs->Test(i)) {
            continue;
        }
        AddDesignPart(items, &itemNum, outfit, &SvPlayerOutfit::GetHat, i, SvPlayerOutfit::SLOT_HAT);
        AddDesignPart(items, &itemNum, outfit, &SvPlayerOutfit::GetTopWear, i, SvPlayerOutfit::SLOT_TOP_WEAR);
        const u32 before = itemNum;
        AddDesignPart(items, &itemNum, outfit, &SvPlayerOutfit::GetUnderTopWear, i,
                      SvPlayerOutfit::SLOT_UNDER_TOP_WEAR);
        if (itemNum != before) {
            isUnderTopWear = true;
        }
        const u32 beforeHeld = itemNum;
        AddDesignPart(items, &itemNum, outfit, &SvPlayerOutfit::GetHeldItem, i, SvPlayerOutfit::SLOT_HELD_ITEM);
        if (itemNum != beforeHeld) {
            isHeldItem = true;
        }
    }
    if (itemNum == 0) {
        return false;
    }
    u32 quietNum = 0;
    if (isHeldItem && stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        quietNum = 1;
    }
    if (isUnderTopWear) {
        quietNum++;
    }
    const bool isAnimated = itemNum - quietNum != 0;
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (!actor->StartChangeOutfit(items, itemNum, true, isAnimated, false)) {
        return false;
    }
    if (isHeldItem) {
        actor->m_State.flags.Clear(PlayerState::FLAG_RETRIEVE_TOOL);
        actor->m_State.flags2.Clear(PlayerState::FLAG2_DIALOG);
    }
    return true;
}

// 0x005C4398 (name is ours)
// called with the slot after a design of the own player was replaced
void PlayerTakeOffDesign(s32 slot)
{
    BitFlag<10> designs;
    designs.On(slot);
    PlayerTakeOffDesigns(&designs);
}

// 0x005C43D4 (name is ours)
// the own player holds the tree of the ceremony (AcPlayer::StartCeremonyTreeHold; not while swimming)
bool PlayerStartCeremonyTreeHold(const math::Angle16& angle, const ssys::ma::Vec3* position)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartCeremonyTreeHold(angle, position);
}

// 0x005C441C (name is ours)
// 0x005C57AC (copy)
// the player number no plays the save number saveNo (no < 4, saveNo < 8): a player of another town (net player slot)
// is copied from player into the net player list; for the own player number the own player becomes the one of
// saveNo
void PlayerSetSaveNo(u32 no, u32 saveNo, const SvPlayer* player)
{
    if (no >= netgame::PLAYER_NO_MAX || saveNo >= PLAYER_SAVE_NUMBER_INVALID) {
        return;
    }
    g_PlayerWork.netPlayerList.saveNumbers[no] = static_cast<PlayerSaveNumber>(saveNo);
    if (SvIsNetPlayerSaveNo(static_cast<PlayerSaveNumber>(saveNo)) && player != NULL) {
        const u32 slot = SvGetNetPlayerSlot(static_cast<PlayerSaveNumber>(saveNo));
        if (slot < 4) {
            SvCopyPlayer(&g_PlayerWork.netPlayerList.players.players[slot], player);
        }
    }
    if (netgame::GetMyPlayerNo() == no) {
        g_PlayerWork.own.pPlayer = SvGetPlayer(static_cast<PlayerSaveNumber>(saveNo));
        if (g_PlayerWork.own.pPlayer != NULL) {
            Func23DBA8(g_PlayerWork.own.pPlayer);
            g_PlayerWork.own.date = *time::GetCurrentDate();
        }
    }
}

// 0x005C44E4 (name is ours)
// the state of the player number no is kept and becomes the net states of the player and of its action
void PlayerSetState(u32 no, const PlayerState* state)
{
    if (no >= netgame::PLAYER_NO_MAX) {
        return;
    }
    PlayerState* own = &g_PlayerWork.states[no];
    std::memcpy(own, state, sizeof(PlayerState));
    netgame::UpdateState(netgame::s_PlayerStates[no], own, true);
    netgame::UpdateState(netgame::s_PlayerActionStates[no], own->action, true);
}

// 0x005C45E8 (name is ours)
f32 PlayerGetHeightRatio()
{
    const ssys::ma::Vec3* position = PlayerGetPositionForCamera();
    if (position == NULL) {
        return 0.0f;
    }
    const f32 y = position->y;
    if (y >= 111.9f) {
        return 0.0f;
    }
    if (y <= 32.1f) {
        return 1.0f;
    }
    return (y - 111.9f) * (-1.0f / 79.8f);
}

// 0x005C46D4 (name is ours)
// the own player is put at position with the rotation angle around y (the positions of the last frames, of the bones
// and on the map with it)
bool PlayerSetPosition(const ssys::ma::Vec3* position, math::Angle16 angle)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    actor->m_Position = *position;
    actor->m_BackupPosition = *position;
    actor->m_Unknown860 = *position;
    actor->m_Rotation.y = angle;
    actor->m_PrevRotation.y = angle;
    actor->m_MapPositionF = *position;
    actor->m_LeftFootPosition = *position;
    actor->m_RightFootPosition = *position;
    actor->m_BasePosition = *position;
    actor->m_LeftHandPosition = *position;
    actor->m_RightHandPosition = *position;
    actor->m_HeadPosition = *position;
    FdInfo::ToUnit(actor->m_MapPosition.x, actor->m_MapPosition.z, *position);
    actor->m_MapPosition2 = actor->m_MapPosition;
    return true;
}

// 0x005C481C (name is ours)
// the actor of the player (PlayerGetActor) when it is initialized and not being finalized, else NULL
AcPlayer* PlayerGetReadyActor(netgame::PlayerNo player, bool includeHidden)
{
    AcPlayer* actor = PlayerGetActor(player, includeHidden);
    if (actor != NULL && actor->m_UtlFlags.Get(AcPlayer::UTL_FLAG_INITIALIZED) &&
        !actor->m_UtlFlags.Get(AcPlayer::UTL_FLAG_FINALIZING)) {
        return actor;
    }
    return NULL;
}

// 0x005C4854 (name is ours)
// z of the oldest stamp of the own player when its last flag byte is set, else 0 (meaning unknown)
f32 Func5C4854()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor != NULL && actor->m_Stamps[2].unknown10[3] != 0) {
        return actor->m_Stamps[2].stamp.position.z;
    }
    return 0.0f;
}

// 0x005C4888 (name is ours)
// the house of the player of the town (index 0..3 of the save numbers) that player is (NULL: none)
SvPlayerHouse* PlayerGetHouse(const SvPlayer* player)
{
    if (player == NULL) {
        return NULL;
    }
    for (u32 i = 0; i < 4; i++) {
        const PlayerSaveNumber save = static_cast<PlayerSaveNumber>(i);
        const SvPlayer* entry;
        if (SvIsValidPlayerSaveNo(save)) {
            entry = Func302030(&GetGardenPlus()->data.players, save);
        } else {
            entry = NULL;
            if (SvIsNetPlayerSaveNo(save)) {
                const u32 slot = SvGetNetPlayerSlot(save);
                if (slot < 4) {
                    entry = &g_PlayerWork.netPlayerList.players.players[slot];
                }
            }
        }
        if (entry == player) {
            return GetGardenPlus()->data.GetPlayerHouse(save);
        }
    }
    return NULL;
}

// 0x005C4948 (name is ours)
bool Func5C4948()
{
    return PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_SWIM, true);
}

// 0x005C4954 (name is ours)
bool PlayerCanUseReaction()
{
    if (stage::GetCurrent() == stage::NAME_PHOTO_BOX) {
        AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
        if (actor == NULL || actor->m_CurrentAction != PlayerAction::EMOTICON) {
            return true;
        }
        const AcPlayer::ActionEmoticon* data = actor->m_State.GetActionData<AcPlayer::ActionEmoticon>();
        if (data->emoticon != EMOTICON_SHRUNK_FUNK_SHUFFLE || !actor->m_Unknown5BA[5].IsDone()) {
            return false;
        }
        return true;
    }
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_3)) {
        return false;
    }
    if (PlayerIsDisappearing(netgame::PLAYER_NO_MAX)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor != NULL) {
        if (actor->m_State.flags2.Test(PlayerState::FLAG2_SLEEPING)) {
            return false;
        }
        if (PlayerIsFishing()) {
            return false;
        }
        if (actor->m_State.flags.Test(PlayerState::FLAG_SITTING_BOAT)) {
            return false;
        }
        switch (actor->m_CurrentAction) {
        case PlayerAction::DIVE_BEGIN:
        case PlayerAction::DIVE:
        case PlayerAction::DIVE_END:
        case PlayerAction::JELLY_STING_BEGIN:
        case PlayerAction::JELLY_STING:
        case PlayerAction::JELLY_STING_END:
        case PlayerAction::FALL_IN_HOLE:
        case PlayerAction::IN_HOLE:
        case PlayerAction::EXIT_HOLE:
        case PlayerAction::BOAT_GET_UP:
        case PlayerAction::SIGNBOARD_WAIT:
            return false;
        default:
            break;
        }
    }
    actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor != NULL) {
        if (actor->m_CurrentAction == PlayerAction::EMOTICON) {
            if (actor->m_Unknown5BA[5].IsDone() &&
                actor->m_State.GetActionData<AcPlayer::ActionEmoticon>()->emoticon == EMOTICON_SHRUNK_FUNK_SHUFFLE) {
                return true;
            }
        } else if (actor->m_CurrentAction == PlayerAction::UNKNOWN_227) {
            if (actor->m_Unknown5BA[3].IsDone()) {
                return true;
            }
        }
    }
    if (!Func5C6D08(netgame::PLAYER_NO_MAX)) {
        return false;
    }
    return true;
}

// 0x005C4B5C (name is ours)
bool PlayerAreAllShown()
{
    u32 count = 0;
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(static_cast<u8>(i)), false);
        if (actor != NULL && actor->m_CurrentAction != PlayerAction::HIDE) {
            count++;
        }
    }
    return netgame::GetPlayerCount() <= count;
}

// 0x005C4BA4 (name is ours; a nop that falls into PlayerRestoreHeldItems)
bool PlayerRestoreHeldItems1()
{
    return PlayerRestoreHeldItems(1);
}

// 0x005C4BAC (name is ours)
bool PlayerRestoreHeldItems(u32 index)
{
    if (index >= BitFlag<2>::BIT_NUM) {
        return false;
    }
    bool result = false;
    for (u32 i = 0; i < 4; i++) {
        if (!g_PlayerWork.own.unk_0x1C4[i].Test(index)) {
            continue;
        }
        g_PlayerWork.own.unk_0x1C4[i].Clear(index);
        SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(i));
        if (player != NULL && player->playerInfo.IsValid()) {
            player->playerAppearance.playerOutfit.heldItem = g_PlayerWork.own.unk_0x1C[index][i];
        }
        g_PlayerWork.own.unk_0x1C[index][i] = SvFgName::s_Empty;
        result = true;
    }
    return result;
}

// 0x005C4D04 (name is ours)
bool PlayerReplaceHeldItems0(const SvFgName* item)
{
    return PlayerReplaceHeldItems(item, 0);
}

// 0x005C4D0C (name is ours)
bool PlayerStartCeremonyTreePut(const ssys::ma::Vec3* position, const math::Angle16* angle, u8 isNoTalk)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    if (actor->m_CurrentAction != PlayerAction::CEREMONY_TREE_HOLD) {
        return actor->StartCeremonyTreePut(position, angle, isNoTalk);
    }
    math::Angle16 held;
    held.value = actor->m_State.GetActionData<AcPlayer::ActionCeremonyTreeHold>()->angle << 8;
    return actor->StartCeremonyTreePut(position, &held, isNoTalk);
}

// 0x005C6CC0 (name is ours)
bool PlayerDoSitTalk()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->DoAction(PlayerAction::SIT_TALK, NULL, false);
}

// 0x005C6D08 (name is ours)
bool Func5C6D08(u8 player)
{
    const u32 no = player < netgame::PLAYER_NO_MAX ? player & 3 : netgame::GetMyPlayerNo();
    if (player >= netgame::PLAYER_NO_MAX || netgame::GetMyPlayerNo() == no) {
        if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_4) ||
            g_PlayerWork.unkFlags.Test(PlayerWork::UNK_FLAG_5)) {
            return false;
        }
    }
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(no), false);
    if (actor == NULL) {
        return false;
    }
    const PlayerActionInfo* info = actor->GetActionInfo();
    if (info == NULL) {
        return false;
    }
    const u32 kind = info->unknown5 >> 4;
    return kind < 7 && (kind == PlayerActionInfo::TALK_POSE_STAND || kind == PlayerActionInfo::TALK_POSE_SIT || kind == PlayerActionInfo::TALK_POSE_LIE || kind == PlayerActionInfo::TALK_POSE_SWIM);
}

// 0x005C4E5C (name after the address)
bool Func5C4E5C()
{
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_3)) {
        return false;
    }
    if (PlayerIsDisappearing(netgame::PLAYER_NO_MAX)) {
        return false;
    }
    if (demo::IsCreditsRunning()) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    const PlayerActionInfo* info = actor->GetActionInfo();
    if (info == NULL) {
        return false;
    }
    return (info->cameraFlags & PlayerActionInfo::CAMERA_FLAG_UNKNOWN_2) != 0;
}

// 0x005C4ED0 (name is ours)
void PlayerClearSaveNo(u32 no)
{
    if (no >= netgame::PLAYER_NO_MAX) {
        return;
    }
    const PlayerSaveNumber save = g_PlayerWork.netPlayerList.saveNumbers[no];
    g_PlayerWork.netPlayerList.saveNumbers[no] = PLAYER_SAVE_NUMBER_INVALID;
    if (netgame::GetMyPlayerNo() == no && SvIsAnyPlayerSaveNo(save)) {
        g_PlayerWork.own.pPlayer = NULL;
    }
    if (SvIsNetPlayerSaveNo(save)) {
        const u32 slot = SvGetNetPlayerSlot(save);
        if (slot < 4) {
            g_PlayerWork.netPlayerList.players.players[slot].Clear(false);
        }
    }
}

// 0x005C4F70 (name is ours)
const SvMyDesign* PlayerGetHatDesign(PlayerSaveNumber saveNo)
{
    const SvPlayer* player = SvGetPlayer(saveNo);
    if (player == NULL) {
        return NULL;
    }
    const SvFgName hat = *player->playerAppearance.playerOutfit.GetHat();
    if (!Func76BBF0(&hat) && !Func76BA5C(&hat)) {
        return NULL;
    }
    return player->designs.GetDesign(hat.Func76CAE0() % 10u);
}

// 0x005C5004 (name is ours)
s32 Func5C5004(SvFgName item)
{
    if (!item.IsUsual()) {
        return -1;
    }
    return Func536740(&item);
}

// 0x005C502C (name is ours)
bool PlayerIsNotHalloweenChange()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::HALLOWEEN_CHANGE) {
        return false;
    }
    return true;
}

// 0x005C505C (name is ours)
bool PlayerIsSittingInBoat(netgame::PlayerNo player)
{
    AcPlayer* actor = PlayerGetActor(player, true);
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::BOAT_SITTING) {
        return true;
    }
    actor = PlayerGetActor(player, true);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_CurrentAction != PlayerAction::SIT_TALK) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SITTING_BOAT)) {
        return true;
    }
    return false;
}

// 0x005C50C0 (name is ours)
bool PlayerIsOnFtrChair(nn::math::VEC3_* position, netgame::PlayerNo player)
{
    AcPlayer* actor = PlayerGetActor(player, true);
    if (actor == NULL) {
        return false;
    }
    const u8 action = actor->m_CurrentAction;
    if (action != PlayerAction::FTR_CHAIR_SITTING && action != PlayerAction::FTR_CHAIR_SIT_FAIL &&
        action != PlayerAction::CHAIR_SIT_TURN) {
        return false;
    }
    if (position != NULL) {
        *position = actor->m_Position;
    }
    return true;
}

// 0x005C5120 (name is ours)
bool PlayerIsBoatSittingDown(netgame::PlayerNo player)
{
    AcPlayer* actor = PlayerGetActor(player, true);
    if (actor == NULL) {
        return false;
    }
    return actor->m_CurrentAction == PlayerAction::BOAT_SIT_PREPARE ||
           actor->m_CurrentAction == PlayerAction::BOAT_SIT_DOWN;
}

// 0x005C514C (name is ours)
bool PlayerIsResetCenterVoiceRecognitionInit()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    bool result = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::RESET_CENTER_VOICE_RECOGNITION_INIT) {
        result = true;
    }
    return result;
}

// 0x005C517C (name is ours; a nop that falls into PlayerReplaceHeldItems)
bool PlayerReplaceHeldItemsEntry(const SvFgName* item)
{
    return PlayerReplaceHeldItems(item, 0);
}

// 0x005C5184 (name is ours)
bool PlayerReplaceHeldItems(const SvFgName* item, u32 index)
{
    if (index >= BitFlag<2>::BIT_NUM) {
        return false;
    }
    bool result = false;
    for (u32 i = 0; i < 4; i++) {
        if (g_PlayerWork.own.unk_0x1C4[i].Test(index)) {
            continue;
        }
        SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(i));
        if (player == NULL || !player->playerInfo.IsValid()) {
            continue;
        }
        g_PlayerWork.own.unk_0x1C4[i].On(index);
        g_PlayerWork.own.unk_0x1C[index][i] = *player->playerAppearance.playerOutfit.GetHeldItem();
        player->playerAppearance.playerOutfit.heldItem = *item;
        result = true;
    }
    return result;
}

// 0x005C5310 (name is ours)
bool PlayerChangeHatAndAccessory(const SvFgName* hat, const SvFgName* accessory, u32 /* unused */)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    AcPlayer::ActionChangeOutfitItem items[2];
    items[0].item.SetWord(hat->GetWord());
    items[0].slot = SvPlayerOutfit::SLOT_HAT;
    items[1].item.SetWord(accessory->GetWord());
    items[1].slot = SvPlayerOutfit::SLOT_ACCESSORY;
    return actor->StartChangeOutfit(items, 2, false, true, false);
}

// 0x005C538C (name is ours; a nop that falls into PlayerStartPoseTalk)
u32 PlayerStartAnyTalk()
{
    return PlayerStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_SIT | PLAYER_TALK_POSE_LIE | PLAYER_TALK_POSE_SWIM | PLAYER_TALK_POSE_UNKNOWN_4, true);
}

// 0x005C5380 (name is ours)
u32 PlayerStartLieTalk()
{
    return PlayerStartPoseTalk(PLAYER_TALK_POSE_LIE, true);
}

namespace {

// the talk kind of the action info is kind (the kinds are below 7)
inline bool IsTalkKind(const PlayerActionInfo* info, PlayerActionInfo::TalkPose kind)
{
    u32 talkKind = info->unknown5 >> 4;
    return talkKind < 7 && talkKind == kind;
}

// the own player sleeps in a bed
inline bool IsOwnInBed()
{
    AcPlayer* own = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    return own != NULL && own->m_CurrentAction == PlayerAction::FTR_BED_SLEEP;
}

} // namespace

// 0x005C5398 (name is ours)
u32 PlayerStartPoseTalk(u32 poses, bool isStrict)
{
    if (!PlayerCanStartPoseTalk(poses, isStrict)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    const PlayerActionInfo* info = actor->GetActionInfo();
    if (info == NULL) {
        return false;
    }
    if (actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_UNKNOWN_82)) {
        if ((poses & PLAYER_TALK_POSE_SIT) && actor->m_State.flags2.Test(PlayerState::FLAG2_SITTING) &&
            actor->ChangeAction(PlayerAction::SIT_TALK, NULL, false)) {
            return true;
        }
        if ((poses & PLAYER_TALK_POSE_LIE) && IsOwnInBed() && actor->ChangeAction(PlayerAction::LIE_TALK, NULL, false)) {
            return true;
        }
        if ((poses & PLAYER_TALK_POSE_SWIM) && actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING) &&
            actor->ChangeAction(PlayerAction::SWIM_TALK, NULL, false)) {
            return true;
        }
        if (!(poses & PLAYER_TALK_POSE_STAND) || actor->m_State.flags2.Test(PlayerState::FLAG2_SITTING) ||
            actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING) || IsOwnInBed()) {
            return false;
        }
        return actor->ChangeAction(PlayerAction::TALK, NULL, true);
    }
    if ((poses & PLAYER_TALK_POSE_SIT) && IsTalkKind(info, PlayerActionInfo::TALK_POSE_SIT) && actor->ChangeAction(PlayerAction::SIT_TALK, NULL, false)) {
        return true;
    }
    if ((poses & PLAYER_TALK_POSE_LIE) && IsTalkKind(info, PlayerActionInfo::TALK_POSE_LIE) && actor->ChangeAction(PlayerAction::LIE_TALK, NULL, false)) {
        return true;
    }
    if ((poses & PLAYER_TALK_POSE_SWIM) && IsTalkKind(info, PlayerActionInfo::TALK_POSE_SWIM) &&
        actor->ChangeAction(PlayerAction::SWIM_TALK, NULL, false)) {
        return true;
    }
    if ((poses & PLAYER_TALK_POSE_STAND) && IsTalkKind(info, PlayerActionInfo::TALK_POSE_STAND) && actor->ChangeAction(PlayerAction::TALK, NULL, true)) {
        return true;
    }
    if ((poses & PLAYER_TALK_POSE_NET) && actor->m_CurrentAction == PlayerAction::NET_SWING &&
        actor->m_InsectCatcher.pInsect == NULL) {
        return actor->ChangeAction(PlayerAction::TALK, NULL, true);
    }
    return false;
}

// 0x005C5650 (name is ours)
u32 PlayerStartSitTalk()
{
    return PlayerStartPoseTalk(PLAYER_TALK_POSE_SIT, true);
}

namespace {

inline void SetBoatStaying(AcPlayer* actor, bool isStaying)
{
    if (isStaying) {
        actor->m_ActionFlags.On(AcPlayer::ACTION_FLAG_UNKNOWN_50);
    } else {
        actor->m_ActionFlags.Clear(AcPlayer::ACTION_FLAG_UNKNOWN_50);
    }
}

} // namespace

// 0x005C565C (name is ours)
bool PlayerStartBoatSitPrepare(bool isStaying)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (player != NULL) {
        u8 armFlags = player->m_Model.m_ToolArmFlags;
        bool hasTool = true;
        if (armFlags == 0) {
            SvFgName tool(*player->GetHeldTool());
            if (tool.IsEmpty()) {
                hasTool = false;
            } else {
                armFlags = 2;
            }
        }
        u8 action = player->m_CurrentAction;
        if (hasTool && action != PlayerAction::SWIM_TALK && action != PlayerAction::SIT_TALK &&
            action != PlayerAction::LIE_TALK && (armFlags & 3)) {
            const math::Angle16 zero(0);
            bool isStarted;
            if (IsUmbrella(player->m_Model.GetToolItem())) {
                isStarted =
                    player->StartUmbrellaPutaway(AcPlayer::ActionPutawayHeldItem::NEXT_BOAT_SIT_PREPARE, NULL, zero);
            } else {
                isStarted =
                    player->StartPutawayHeldItem(AcPlayer::ActionPutawayHeldItem::NEXT_BOAT_SIT_PREPARE, NULL, zero);
            }
            if (isStarted) {
                SetBoatStaying(actor, isStaying);
                return true;
            }
        }
    }
    if (!actor->DoAction(PlayerAction::BOAT_SIT_PREPARE, NULL, false)) {
        return false;
    }
    SetBoatStaying(actor, isStaying);
    return true;
}

// 0x005C5874 (name is ours)
void PlayerSaveStates()
{
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        memcpy(&g_PlayerWork.savedStates[i], PlayerGetState(static_cast<netgame::PlayerNo>(static_cast<u8>(i))),
               sizeof(g_PlayerWork.savedStates[i]));
    }
}

// 0x005C58C0 (name is ours)
u8 PlayerGetArrivalType()
{
    return g_PlayerWork.own.arrivalType;
}

namespace {

// the player number player (PLAYER_NO_MAX and above: the own one)
inline u32 GetPlayerIndex(u32 player)
{
    return player < netgame::PLAYER_NO_MAX ? (player & 3) : static_cast<u32>(netgame::GetMyPlayerNo());
}

// the save number of the player number no (PLAYER_SAVE_NUMBER_INVALID when it is none)
inline PlayerSaveNumber GetSaveNoOf(u32 no)
{
    PlayerSaveNumber save = g_PlayerWork.netPlayerList.saveNumbers[no & 3];
    if (!SvIsAnyPlayerSaveNo(save)) {
        save = PLAYER_SAVE_NUMBER_INVALID;
    }
    return save;
}

} // namespace

// 0x005C58D0 (name is ours)
SvPlayerHouse* PlayerGetOwnHouse()
{
    const PlayerSaveNumber save = GetSaveNoOf(netgame::GetMyPlayerNo());
    if (!SvIsValidPlayerSaveNo(save)) {
        return NULL;
    }
    return GetGardenData()->GetPlayerHouse(save);
}

namespace {

// the save data of the player number player (PLAYER_NO_MAX and above: the own one; NULL: none)
inline SvPlayer* GetSvPlayerOf(u32 player)
{
    const u32 no = GetPlayerIndex(player);
    if (netgame::GetMyPlayerNo() == no) {
        return PlayerGetOwnSvPlayer();
    }
    const PlayerSaveNumber save = GetSaveNoOf(GetPlayerIndex(no));
    if (save == PLAYER_SAVE_NUMBER_INVALID) {
        return NULL;
    }
    if (SvIsValidPlayerSaveNo(save)) {
        return Func302030(&GetGardenPlus()->data.players, save);
    }
    if (SvIsNetPlayerSaveNo(save)) {
        const u32 slot = SvGetNetPlayerSlot(save);
        if (slot < 4) {
            return &g_PlayerWork.netPlayerList.players.players[slot];
        }
    }
    return NULL;
}

} // namespace

// 0x005C592C
SvPlayer* netgame::GetSvPlayer(PlayerNo player)
{
    return GetSvPlayerOf(player);
}

// 0x005C5A0C (name is ours)
const SvMyDesign* PlayerGetHeldItemDesign(PlayerSaveNumber saveNo)
{
    const SvPlayer* player = SvGetPlayer(saveNo);
    if (player == NULL) {
        return NULL;
    }
    const SvFgName item = *player->playerAppearance.playerOutfit.GetHeldItem();
    if (!Func76BBF0(&item) && !Func76BA5C(&item)) {
        return NULL;
    }
    return player->designs.GetDesign(item.Func76CAE0() % 10u);
}

// 0x005C5AA0 (name is ours)
const SvMyDesign* PlayerGetTopWearDesign(PlayerSaveNumber saveNo)
{
    const SvPlayer* player = SvGetPlayer(saveNo);
    if (player == NULL) {
        return NULL;
    }
    const SvFgName top = *player->playerAppearance.playerOutfit.GetTopWear();
    if (!Func76BBF0(&top) && !Func76BA5C(&top)) {
        return NULL;
    }
    return player->designs.GetDesign(top.Func76CAE0() % 10u);
}

// 0x005C5B34 (name is ours)
bool PlayerCanStartLieTalk()
{
    return PlayerCanStartPoseTalk(PLAYER_TALK_POSE_LIE, true);
}

// 0x005C5B40 (name is ours; a nop that falls into PlayerCanStartPoseTalk)
bool PlayerCanStartStandTalk()
{
    return PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND, true);
}

// 0x005C5B4C (name is ours)
bool PlayerCanStartPoseTalk(u32 poses, bool isStrict)
{
    if (isStrict && (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_4) ||
                     g_PlayerWork.unkFlags.Test(PlayerWork::UNK_FLAG_5))) {
        return false;
    }
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_3)) {
        return false;
    }
    if (demo::IsCreditsRunning()) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_UNKNOWN_50)) {
        return false;
    }
    if (actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_UNKNOWN_82)) {
        if ((poses & PLAYER_TALK_POSE_SIT) && actor->m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
            return true;
        }
        if ((poses & PLAYER_TALK_POSE_LIE) && IsOwnInBed()) {
            return true;
        }
        if ((poses & PLAYER_TALK_POSE_SWIM) && actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
            return true;
        }
        return (poses & PLAYER_TALK_POSE_STAND) && !actor->m_State.flags2.Test(PlayerState::FLAG2_SITTING) &&
               !actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING) && !IsOwnInBed();
    }
    const PlayerActionInfo* info = actor->GetActionInfo();
    if (info == NULL) {
        return false;
    }
    if ((poses & PLAYER_TALK_POSE_SIT) && IsTalkKind(info, PlayerActionInfo::TALK_POSE_SIT)) {
        return true;
    }
    if ((poses & PLAYER_TALK_POSE_LIE) && IsTalkKind(info, PlayerActionInfo::TALK_POSE_LIE)) {
        return true;
    }
    if ((poses & PLAYER_TALK_POSE_SWIM) && IsTalkKind(info, PlayerActionInfo::TALK_POSE_SWIM)) {
        return true;
    }
    if ((poses & PLAYER_TALK_POSE_STAND) && IsTalkKind(info, PlayerActionInfo::TALK_POSE_STAND)) {
        return true;
    }
    return (poses & PLAYER_TALK_POSE_NET) && actor->m_CurrentAction == PlayerAction::NET_SWING &&
           actor->m_InsectCatcher.pInsect == NULL;
}

// 0x005C5D54 (name is ours)
bool PlayerCanStartSitTalk()
{
    return PlayerCanStartPoseTalk(PLAYER_TALK_POSE_SIT, true);
}

// 0x005C5D60 (name is ours)
bool PlayerStartBarberMiiMask(u16 mii, u8 unknown7)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    SvFgName item;
    item.MakeMiiMask(mii);
    return actor->StartBarberChangeAppearance(-1, -1, -1, &item, unknown7);
}

// 0x005C5DE8 (name is ours)
void PlayerSetArrivalType(u8 type)
{
    g_PlayerWork.own.arrivalType = type;
}

// 0x005C5DF8 (name is ours)
bool PlayerStartFtrChairSitdownPrepare(const ssys::ma::Vec3* position, math::Angle16 angle, u8 side, u8 isStrc)
{
    if (!PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_NET, false)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartFtrChairSitdownPrepare(position, angle, side, isStrc);
}

// 0x005C5E60 (name is ours)
bool PlayerWearDesignHat(u32 slot, u32 hatType)
{
    SvFgName item;
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (slot < 10 && player != NULL) {
        const SvMyDesign* design = player->designs.GetDesign(slot);
        if (hatType - SvMyDesign::PATTERN_TYPE_HORNED_HAT > 1) {
            hatType = design->GetHatType();
        }
        SvFgName::Name id;
        if (hatType == SvMyDesign::PATTERN_TYPE_HORNED_HAT) {
            id = SvFgName::NAME_CUSTOM_DESIGN_HORNED_HAT;
        } else if (hatType == SvMyDesign::PATTERN_TYPE_KNIT_HAT) {
            id = SvFgName::NAME_CUSTOM_DESIGN_KNIT_HAT;
        } else if (hatType == SvMyDesign::HAT_TYPE_OTHER) {
            id = SvFgName::NAME_CUSTOM_DESIGN_FEMALE_HAT;
        } else {
            id = SvFgName::NAME_CUSTOM_DESIGN_KNIT_HAT;
        }
        SvFgName hat(static_cast<SvFgName::ID>(id));
        hat.Func6BC46C(slot);
        item = hat;
    } else {
        item = SvFgName::s_Empty;
    }
    if (item.IsEmpty()) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    AcPlayer::ActionChangeOutfitItem items[1];
    items[0].item = item;
    items[0].slot = SvPlayerOutfit::SLOT_HAT;
    return actor->StartChangeOutfit(items, 1, false, true, false);
}

// 0x005C5FA8 (name is ours; a nop that falls into PlayerRequestAnnouncement)
bool PlayerRequestDownPaymentAnnouncement()
{
    return PlayerRequestAnnouncement(SYS_PLAYER_PAID_DOWN_PAYMENT, HumanAnimName::LOAN_COMPLETE_1);
}

// 0x005C5FB4 (name is ours)
bool PlayerRequestAnnouncement(u8 message, u16 anim)
{
    const PlayerAnnouncement announcement(AcPlayer::ANNOUNCEMENT_FILE_SYS_PLAYER, message, anim, 0, &SvFgName::s_Empty, 0, 0,
                                          0, 0, 1, 1, PLAYER_CONST_887ABC);
    if (g_PlayerWork.unkFlags.Test(PlayerWork::UNK_FLAG_0)) {
        return false;
    }
    g_PlayerWork.unkFlags.On(PlayerWork::UNK_FLAG_0);
    g_PlayerWork.own.announcement = announcement;
    return true;
}

// 0x005C6070 (name is ours)
bool PlayerChangeToPoseTalk()
{
    if (!g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_3)) {
        return false;
    }
    if (!Func5C6D08(netgame::PLAYER_NO_MAX)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    const PlayerActionInfo* info = actor->GetActionInfo();
    if (info == NULL) {
        return false;
    }
    if (IsTalkKind(info, PlayerActionInfo::TALK_POSE_SIT) && actor->ChangeAction(PlayerAction::SIT_TALK, NULL, false)) {
        return true;
    }
    if (IsTalkKind(info, PlayerActionInfo::TALK_POSE_LIE) && actor->ChangeAction(PlayerAction::LIE_TALK, NULL, false)) {
        return true;
    }
    if (IsTalkKind(info, PlayerActionInfo::TALK_POSE_SWIM) && actor->ChangeAction(PlayerAction::SWIM_TALK, NULL, false)) {
        return true;
    }
    return IsTalkKind(info, PlayerActionInfo::TALK_POSE_STAND) && actor->ChangeAction(PlayerAction::TALK, NULL, true);
}

// 0x005C61AC (name is ours)
bool PlayerMakeOrderDefaultTalk(DemoActor* actor)
{
    if (demo::MakeOrderDefaultTalk(actor)) {
        g_PlayerWork.flags.On(UnknownAAEAD4::FLAG_UNKNOWN_0);
    }
    return false;
}

// 0x005C61D8 (name is ours)
u32 PlayerStartSwimTalk()
{
    return PlayerStartPoseTalk(PLAYER_TALK_POSE_SWIM, true);
}

// 0x005C6264 (name is ours)
void PlayerSendMii(u32 playerNo)
{
    SvPlayer* player = GetSvPlayerOf(playerNo);
    if (player == NULL) {
        return;
    }
    // 0x00A853D4 (guard 0x00954F74)
    static SvPlayerMii s_Mii;
    memcpy(&s_Mii, &player->playerMii, sizeof(s_Mii));
    if (Func5836B4(&s_Mii) && netgame::IsMultiplePlayer()) {
        netgame::EnqueuePacket(netgame::PACKET_PLAYER_MII, netgame::PLAYER_NO_TARGET_ALL, &s_Mii, sizeof(s_Mii));
    }
}

// 0x005C63EC (name is ours)
bool PlayerSetOwnOutfit(const SvPlayerOutfit* outfit)
{
    if (IsSaveIoOnMainData()) {
        return false;
    }
    SvPlayer* player = g_PlayerWork.own.pPlayer;
    if (player == NULL) {
        return false;
    }
    SvPlayerOutfit copy(*outfit);
    copy.unk_0x20 = player->playerAppearance.playerOutfit.unk_0x20 != 0;
    player->playerAppearance.playerOutfit = copy;
    return true;
}

// 0x005C6578 (name is ours)
bool PlayerSetOwnOutfitItems(const SvFgName& hat, const SvFgName& accessory, const SvFgName& topWear,
                             const SvFgName& bottomWear, const SvFgName& socks, const SvFgName& shoes,
                             const SvFgName& heldItem)
{
    const SvPlayerOutfit outfit(hat, accessory, topWear, bottomWear, socks, shoes, heldItem);
    return PlayerSetOwnOutfit(&outfit);
}

// 0x001EDB70 (name is ours)
void PlayerPutOnPajamas()
{
    bool isBlue = true;
    if (PlayerGetOwnSvPlayer() != NULL) {
        isBlue = (PlayerGetOwnSvPlayer()->playerInfo.playerData.gender & 1) == 0;
    }
    const SvFgName hat(static_cast<SvFgName::ID>(isBlue ? SvFgName::NAME_BLUE_NIGHTCAP : SvFgName::NAME_PINK_NIGHTCAP));
    const SvFgName topWear(static_cast<SvFgName::ID>(isBlue ? SvFgName::NAME_BLUE_PJ_SHIRT : SvFgName::NAME_PINK_PJ_SHIRT));
    const SvFgName bottomWear(
        static_cast<SvFgName::ID>(isBlue ? SvFgName::NAME_BLUE_PJ_BOTTOMS : SvFgName::NAME_PINK_PJ_BOTTOMS));
    PlayerSetOwnOutfitItems(hat, SvFgName::s_Empty, topWear, bottomWear, SvFgName::s_Empty, SvFgName::s_Empty,
                            SvFgName::s_Empty);
}

// 0x005C660C (name is ours)
void PlayerCopySavedState(u32 from, u32 to)
{
    memcpy(&g_PlayerWork.savedStates[to & 3], &g_PlayerWork.savedStates[from & 3], sizeof(PlayerState));
}

// 0x005C664C (name after the address)
void Func5C664C(u32 from, u32 to)
{
    to &= 3;
    g_PlayerWork.own.unk_0x1C[0][to] = g_PlayerWork.own.unk_0x3C[from & 3];
    g_PlayerWork.own.unk_0x1C4[to].On(0);
}

namespace {

// the save data of player number no below 4 (else the own one, NULL while the save data is written)
inline SvPlayer* GetNetOrOwnPlayer(u32 no)
{
    if (no < netgame::PLAYER_NO_MAX) {
        return SvGetNetPlayer(static_cast<netgame::PlayerNo>(no));
    }
    if (IsSaveIoOnMainData()) {
        return NULL;
    }
    return PlayerGetOwnSvPlayer();
}

} // namespace

// 0x005C6688 (name is ours)
void PlayerRemoveRentalItems()
{
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        SvPlayer* player = GetNetOrOwnPlayer(static_cast<u8>(i));
        if (player == NULL) {
            continue;
        }
        SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
        if (IsRentalItem(outfit->GetHeldItem())) {
            outfit->heldItem = SvFgName::s_Empty;
        }
        if (IsRentalItem(outfit->GetTopWear())) {
            outfit->RestoreUnderTopWear();
        }
    }
}

extern g3d::ResourceLoader g_PlayerLegsTexLoader;

// 0x005C6794 (name is ours)
g3d::ResourceLoader* PlayerGetLegsTexLoader()
{
    return &g_PlayerLegsTexLoader;
}

// 0x005C67A0 (name after the address)
bool Func5C67A0()
{
    const UnknownAAEAD4* flags = &g_PlayerWork.flags;
    if (!flags->Test(UnknownAAEAD4::FLAG_UNKNOWN_3)) {
        return false;
    }
    return Func5C6D08(netgame::PLAYER_NO_MAX);
}

// 0x005C67C4 (name after the address)
bool Func5C67C4()
{
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_4)) {
        return false;
    }
    if (g_PlayerWork.unkFlags.Test(PlayerWork::UNK_FLAG_5)) {
        return false;
    }
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_3)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    const PlayerActionInfo* info = actor->GetActionInfo();
    if (info == NULL) {
        return false;
    }
    return IsTalkKind(info, PlayerActionInfo::TALK_POSE_STAND);
}

// 0x005C684C (name is ours)
bool PlayerCanStartSwimTalk()
{
    return PlayerCanStartPoseTalk(PLAYER_TALK_POSE_SWIM, true);
}

// 0x005C6858 (name is ours)
bool PlayerIsPostOpenDone()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_CurrentAction == PlayerAction::POST_OPEN_2 && !actor->m_Model.IsAnimFinished(0)) {
        return false;
    }
    return true;
}

// 0x005C6898 (name is ours)
bool PlayerIsNotFortuneSeiza2()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    bool isSeiza = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::FORTUNE_SEIZA_2) {
        isSeiza = true;
    }
    return !isSeiza;
}

// 0x005C68C8 (name after the address)
bool Func5C68C8()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor == NULL) {
        return true;
    }
    if (!actor->m_UtlFlags.Get(AcPlayer::UTL_FLAG_INITIALIZED)) {
        return false;
    }
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_11)) {
        return true;
    }
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_9)) {
        return false;
    }
    if (!actor->m_Unknown5BA[1].IsDone()) {
        return false;
    }
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_10) || !actor->m_Unknown5BA[2].IsDone()) {
        return false;
    }
    if (actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_IS_ARRIVED)) {
        return true;
    }
    return actor->m_CurrentAction == PlayerAction::HIDE;
}

// 0x005C6960 (name is ours)
bool PlayerIsTrainWalkPause(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), false);
    if (actor == NULL) {
        return false;
    }
    return actor->m_CurrentAction == PlayerAction::TRAIN_WALK_PAUSE;
}

// 0x005C69CC (name is ours)
bool PlayerWearDesignClothes(u32 slot, u32 clothesType)
{
    const SvFgName item = PlayerMakeDesignClothes(slot, clothesType);
    if (item.IsEmpty()) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    AcPlayer::ActionChangeOutfitItem items[1];
    items[0].item = item;
    items[0].slot = SvPlayerOutfit::SLOT_TOP_WEAR;
    return actor->StartChangeOutfit(items, 1, false, true, false);
}

// 0x005C6A90 (name is ours)
bool PlayerStartHalloweenChangeEmpty(u8 isRest)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartHalloweenChange(&SvFgName::s_Empty, SvPlayerOutfit::SLOT_NUM, isRest);
}

// 0x005C6AF4 (name is ours)
bool PlayerSendAnniversaryMail(SvPlayer* player)
{
    SvMail mail;
    if (player->playerFlags.playerSetNameAndTownName) {
        const SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_BIRTHDAY_CARD));
        if (!mail.LoadPlayer("Mail_SP_Secretary", 1, 3, 1, &player->playerInfo, &paper, 29, SetAnniversaryMailTagsMayor)) {
            return false;
        }
    } else {
        const SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_BIRTHDAY_CARD));
        if (!mail.LoadPlayer("Mail_SP_Secretary", 2, 4, 2, &player->playerInfo, &paper, 29, SetAnniversaryMailTags)) {
            return false;
        }
    }
    mail.Func769154(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_SAPLING_CLOCK)), 0);
    return mail.Func2FF418(7, 2, NULL);
}

// 0x005C69C4 (name is ours)
bool PlayerRestoreInventory0()
{
    return PlayerRestoreInventory(0);
}

// 0x005C6C4C (name after the address)
void Func5C6C4C()
{
    PlayerOwnWork& own = g_PlayerWork.own;
    for (u32 i = 0; i < 4; i++) {
        own.unk_0x3C[i] = own.unk_0x1C[0][i];
    }
    own.unk_0xEC = own.storedInventories[0];
}

// 0x005C6DEC (name is ours)
bool PlayerIsPostCloseDone()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_CurrentAction == PlayerAction::POST_CLOSE_2 && !actor->m_Model.IsAnimFinished(0)) {
        return false;
    }
    return true;
}

// 0x005C6E2C (name is ours)
bool PlayerIsFaintedByBite()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_CurrentAction != PlayerAction::FAINT) {
        return false;
    }
    actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    return actor->m_State.GetActionData<AcPlayer::ActionFaint>()->kind != AcPlayer::ActionFaint::KIND_NONE;
}

// 0x005C6E7C (name is ours)
bool PlayerIsPaymentAnnouncementDone()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor == NULL) {
        return false;
    }
    // 0x00954F60 (guard 0x00954F6C)
    static u16 s_Wait = 0;
    const u16 wait = PLAYER_CONST_887CE8;
    if (actor->m_CurrentAction != PlayerAction::ANNOUNCEMENT) {
        s_Wait = wait;
        return false;
    }
    const u8 message = actor->m_State.GetActionData<AcPlayer::ActionAnnouncement>()->lines[0].message;
    if (message != SYS_PLAYER_PAID_OFF_HOME_LOAN && message != SYS_PLAYER_PROJECT_DONATION_GOAL_MET &&
        message != SYS_PLAYER_HELPED_MEET_DONATION_GOAL) {
        return false;
    }
    if (!actor->m_Model.IsAnimFinished(0)) {
        s_Wait = wait;
        return false;
    }
    if (s_Wait != 0) {
        s_Wait = s_Wait >= 1 ? s_Wait - 1 : 0;
        if (s_Wait != 0) {
            return false;
        }
    }
    return true;
}

// 0x005C6F6C (name is ours; a nop that falls into PlayerRestoreInventory)
bool PlayerRestoreInventory1()
{
    return PlayerRestoreInventory(1);
}

// 0x005C6F74 (name is ours)
bool PlayerRestoreInventory(u32 slot)
{
    if (slot >= 2) {
        return false;
    }
    PlayerOwnWork& own = g_PlayerWork.own;
    if (!own.storedInventoryFlags.Test(slot)) {
        return false;
    }
    own.storedInventoryFlags.Clear(slot);
    if (IsSaveIoOnMainData()) {
        return false;
    }
    SvPlayer* player = own.pPlayer;
    if (player == NULL) {
        return false;
    }
    player->inventory = own.storedInventories[slot];
    own.storedInventories[slot].Clear();
    return true;
}

// 0x005C7050 (name is ours)
bool PlayerStoreInventory0()
{
    return PlayerStoreInventory(0);
}

// 0x005C73D0 (name is ours; a nop that falls into PlayerStoreInventory)
bool PlayerStoreInventory1()
{
    return PlayerStoreInventory(1);
}

// 0x005C73D8 (name is ours)
bool PlayerStoreInventory(u32 slot)
{
    if (slot >= 2) {
        return false;
    }
    if (IsSaveIoOnMainData()) {
        return false;
    }
    PlayerOwnWork& own = g_PlayerWork.own;
    SvPlayer* player = own.pPlayer;
    if (player == NULL) {
        return false;
    }
    if (own.storedInventoryFlags.Test(slot)) {
        return false;
    }
    own.storedInventoryFlags.On(slot);
    own.storedInventories[slot] = player->inventory;
    player->inventory.Clear();
    return true;
}

// 0x005C6988 (name is ours)
// the player is controlled and disappears (DISAPPEAR)
bool PlayerIsDisappearing(u8 player)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), true);
    if (actor == NULL) {
        return false;
    }
    return actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_IS_CONTROLLED) &&
           actor->m_CurrentAction == PlayerAction::DISAPPEAR;
}

// 0x005C4D98 (name is ours)
bool PlayerStartCook()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    return actor->DoAction(PlayerAction::COOK, NULL, false);
}

// 0x005C4DC8 (name is ours)
bool PlayerRestoreHeldItemsAndTool()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    PlayerRestoreHeldItems(0);
    actor->UpdateAppearance();
    actor->m_ActionFlags.On(AcPlayer::ACTION_FLAG_NEED_RETRIEVE_TOOL);
    actor->m_State.flags.On(PlayerState::FLAG_RETRIEVE_TOOL);
    return true;
}

// 0x005C4E10 (name after the address)
void Func5C4E10(u32 value)
{
    const bool isSet = g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_10);
    g_PlayerWork.flags.Clear(UnknownAAEAD4::FLAG_UNKNOWN_10);
    if (isSet && value != 0) {
        AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
        if (player != NULL) {
            player->m_Unknown5BA[2].Set(value);
        }
    }
}

// 0x005C2884 (name is ours)
void PlayerEndDemoOrder5()
{
    if (demo::IsOrder5Running()) {
        demo::EndOrder5();
    }
}

// 0x005C70F8 (name is ours)
void PlayerStartSlingshotShootEnd(u8 isTurn)
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player != NULL) {
        player->StartSlingshotShootEnd(isTurn);
    }
}

// 0x005C7058 (name is ours)
bool PlayerStartBarberChangeHair(s8 hairStyle, s8 hairColor, u8 unknown7)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartBarberChangeAppearance(hairStyle, hairColor, -1, &SvFgName::s_Empty, unknown7);
}

// 0x005C70B8 (name is ours)
bool PlayerStartChangeEquipSantaBag(u8 isEquip)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartChangeEquipSantaBag(isEquip);
}

// 0x005C7124 (name is ours)
void PlayerStartTalkOrRest(bool isTalk)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL) {
        return;
    }
    if (isTalk) {
        actor->DoAction(PlayerAction::TALK, NULL, false);
    } else {
        actor->StartRest(AcPlayer::GetInterruptIdleFrame());
    }
}

// 0x005C7174 (name is ours)
void PlayerStartTransactionPass(u8 kind, const SvFgName* item)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor != NULL) {
        actor->StartTransactionPass(kind, item);
    }
}

// 0x005C71A8 (name is ours)
bool PlayerStartLoanCompleteAnim()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    math::Angle16 angle;
    if (!actor->StartAnimation(HumanAnimName::LOAN_COMPLETE_1, AcPlayer::TALK_POSE_KEEP, &angle, 0.0f, 0, 0, -1)) {
        return false;
    }
    actor->SetFanfareCompleteDelay();
    return true;
}

// 0x005C7230 (name after the address)
void Func5C7230()
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL) {
        Func23DBA8(player);
        g_PlayerWork.own.date = *time::GetCurrentDate();
    }
}

// 0x005C7264 (name is ours)
void PlayerClearAllStates()
{
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        netgame::ClearPlayerStates(static_cast<netgame::PlayerNo>(i & 0xFF));
    }
}

// 0x005C7284 (name after the address)
void Func5C7284(u32 from, u32 to)
{
    g_PlayerWork.own.unk_0x3C[to & 3] = g_PlayerWork.own.unk_0x3C[from & 3];
}

// 0x005C72A8 (name is ours)
void PlayerClearHeightValues()
{
    g_PlayerWork.unk_0x2AA04 = 0.0f;
    g_PlayerWork.unk_0x2AA08 = 0.0f;
}

// 0x005C72C4 (name is ours)
bool PlayerIsRodFishShow(netgame::PlayerNo player)
{
    AcPlayer* actor = PlayerGetActor(player, false);
    bool isRodFishShow = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::ROD_FISH_SHOW) {
        isRodFishShow = true;
    }
    return isRodFishShow;
}

// 0x005C72F0 (name is ours)
bool PlayerIsResetCenterVoiceRecognition()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    bool isResetCenterVoiceRecognition = false;
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::RESET_CENTER_VOICE_RECOGNITION) {
        isResetCenterVoiceRecognition = true;
    }
    return isResetCenterVoiceRecognition;
}

// 0x005C7320 (name is ours)
bool PlayerIsChangeToolDone()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL) {
        return true;
    }
    return actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_UNKNOWN_51);
}

// 0x005C7348 (name is ours)
void PlayerMakeState(PlayerState* out, netgame::PlayerNo player, u8 stage, const nn::math::VEC3_* position, u16 rotation,
                     u8 actionName)
{
    std::memcpy(out, PlayerGetState(player), sizeof(PlayerState));
    out->stage = stage;
    out->position.x = static_cast<s16>(position->x * 4.0f);
    out->position.z = static_cast<s16>(position->z * 4.0f);
    out->rotation = rotation;
    out->actionName = actionName;
    out->flags = BitFlag<11>();
    out->flags2 = BitFlag<7>();
    out->chairDist = 0;
    out->counter = 0;
}

// 0x005C7580 (name is ours)
bool PlayerStartPostOpen2(const ssys::ma::Vec3* position, math::Angle16 angle)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartPostOpen2(position, angle);
}

// 0x005C75C8 (name is ours)
bool PlayerStartFortuneSeiza2(u8 unknown0)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL) {
        return false;
    }
    return actor->StartFortuneSeiza2(unknown0);
}

// 0x005C7830 (name is ours)
bool PlayerIsBoatSitting(netgame::PlayerNo player)
{
    AcPlayer* actor = PlayerGetActor(player, true);
    if (actor == NULL) {
        return false;
    }
    return actor->m_CurrentAction == PlayerAction::BOAT_SITTING;
}

// 0x005C7858 (name is ours)
bool PlayerStartPostClose2(const ssys::ma::Vec3* position, math::Angle16 angle, u8 unknown)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartPostClose2(position, angle, unknown);
}

// 0x005C78A8 (name is ours)
bool PlayerSetBrightness(f32 brightness)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL) {
        return false;
    }
    actor->m_Model.SetBrightness(brightness);
    actor->m_Brightness = brightness;
    return true;
}

// 0x005C78E8 (name after the address)
void Func5C78E8()
{
    if (!event::Func314104(*time::GetCurrentDate(), g_PlayerWork.own.date)) {
        Func5C7230();
    }
}

// 0x005C7948 (name is ours)
s32 PlayerCountInOwnHouse()
{
    const s32 house = GetHouseOfPlayer(GetPlayerNoOrOwn(netgame::GetMyPlayerNo()));
    if (house < 0) {
        return 0;
    }
    s32 count = 0;
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        if (house == GetHouseOfPlayer(GetPlayerNoOrOwn(i & 0xFF))) {
            count++;
        }
    }
    return count;
}

// 0x005C7A4C (name after the address)
bool Func5C7A4C()
{
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_3)) {
        g_PlayerWork.flags.Clear(UnknownAAEAD4::FLAG_UNKNOWN_3);
    }
    return true;
}

// 0x005C7A70 (name after the address)
void Func5C7A70()
{
    if (!PlayerIsDisappearing(netgame::PLAYER_NO_MY_NO)) {
        return;
    }
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MY_NO, true);
    if (actor == NULL || !actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_IS_CONTROLLED)) {
        return;
    }
    if (actor->DoAction(PlayerAction::DISAPPEAR, NULL, false)) {
        actor->StartIdleOrRetrieveTool(6.0f, false);
    }
}

// 0x005C7AE0 (name after the address)
void Func5C7AE0(u32 from, u32 to)
{
    netgame::UpdateState(netgame::s_PlayerStates[to & 3], &g_PlayerWork.savedStates[from & 3], false);
}

// 0x005C7B18 (name is ours)
u32 PlayerGetReturnPoint(nn::math::VEC3_* pPosition, math::Angle16Vec3* pRotation)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (pPosition != NULL) {
        AcPlayer* hidden = PlayerGetActor(netgame::PLAYER_NO_MY_NO, true);
        if (hidden != NULL) {
            *pPosition = hidden->m_Position;
        }
    }
    if (pRotation != NULL) {
        if (actor != NULL) {
            *pRotation = actor->m_Rotation;
        } else {
            const math::Angle16Vec3 zero(0, 0, 0);
            *pRotation = zero;
            return PlayerAction::IDLE;
        }
    }
    if (actor == NULL) {
        return PlayerAction::IDLE;
    }
    return actor->m_NextAction;
}

// 0x005C7BDC (name is ours)
SvPlayerHouse* PlayerGetOwnHouse2()
{
    const PlayerSaveNumber save = GetSaveNoOf(netgame::GetMyPlayerNo());
    if (!SvIsValidPlayerSaveNo(save)) {
        return NULL;
    }
    return GetGardenPlus()->data.GetPlayerHouse(save);
}

// 0x005C7CE0 (name is ours)
bool PlayerIsAnimationDone()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    return actor == NULL || actor->m_CurrentAction != PlayerAction::ANIMATION ||
        actor->m_Model.IsAnimFinished(actor->m_Model.IsArmAnimPlaying());
}

// 0x005C7D28 (name is ours)
bool PlayerTakeDesignUmbrella(u32 slot)
{
    if (PlayerGetOwnSvPlayer() == NULL) {
        return false;
    }
    SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_DESIGN_UMBRELLA));
    item.Func6BC46C(slot);
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartChangeTool(&item, 0);
}

// 0x005C7DB0 (name is ours)
bool PlayerStartBiteFaint()
{
    if (PlayerStartRodOut(AcPlayer::ActionRodOut::NEXT_FAINT_TARANTULA)) {
        return true;
    }
    if (!PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_NET, false) && !PlayerIsStandingNpcEmoticon()) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartFaint(AcPlayer::ActionFaint::KIND_SCORPION);
}

// 0x005C7FBC (name is ours)
bool PlayerStartBarberChangeEyes(u32 eyeColor, u8 unknown7)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING) || eyeColor >= SV_EYE_COLOR_NUM) {
        return false;
    }
    return actor->StartBarberChangeAppearance(-1, -1, eyeColor, &SvFgName::s_Empty, unknown7);
}

namespace {

// the hat of design slot of the own player (PlayerWearDesignHat; hatType as there)
inline SvFgName MakeDesignHat(u32 slot, u32 hatType)
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (slot >= 10 || player == NULL) {
        return SvFgName::s_Empty;
    }
    if (hatType - SvMyDesign::PATTERN_TYPE_HORNED_HAT > 1) {
        hatType = player->designs.GetDesign(slot)->GetHatType();
    }
    SvFgName::Name id;
    if (hatType == SvMyDesign::PATTERN_TYPE_HORNED_HAT) {
        id = SvFgName::NAME_CUSTOM_DESIGN_HORNED_HAT;
    } else if (hatType == SvMyDesign::PATTERN_TYPE_KNIT_HAT) {
        id = SvFgName::NAME_CUSTOM_DESIGN_KNIT_HAT;
    } else if (hatType == SvMyDesign::HAT_TYPE_OTHER) {
        id = SvFgName::NAME_CUSTOM_DESIGN_FEMALE_HAT;
    } else {
        id = SvFgName::NAME_CUSTOM_DESIGN_KNIT_HAT;
    }
    SvFgName hat(static_cast<SvFgName::ID>(id));
    hat.Func6BC46C(slot);
    return hat;
}

} // namespace

// 0x005C855C (name is ours; inline in PlayerWearDesign)
inline SvFgName PlayerMakeDesignItem(u32 slot)
{
    if (slot >= 10 || PlayerGetOwnSvPlayer() == NULL) {
        return SvFgName::s_Empty;
    }
    const u8 type = PlayerGetOwnSvPlayer()->designs.GetDesign(slot)->patternType;
    if (static_cast<u32>(type - SvMyDesign::PATTERN_TYPE_HORNED_HAT) <= 1u) {
        return MakeDesignHat(slot, SvMyDesign::PATTERN_TYPE_FROM_DESIGN);
    }
    if (type <= SvMyDesign::PATTERN_TYPE_SLEEVELESS_SHIRT) {
        return PlayerMakeDesignClothes(slot, SvMyDesign::PATTERN_TYPE_FROM_DESIGN);
    }
    return SvFgName::s_Empty;
}

// 0x005C8034 (name is ours)
bool PlayerWearDesign(u32 slot, bool isBottomOff)
{
    const SvFgName item = PlayerMakeDesignItem(slot);
    if (item.IsEmpty()) {
        return false;
    }
    const item::ClothesPart part = GetItemClothesPart(&item);
    if (part == item::CLOTHES_PART_HAT) {
        AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
        if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
            return false;
        }
        AcPlayer::ActionChangeOutfitItem items[1];
        items[0].item = item;
        items[0].slot = SvPlayerOutfit::SLOT_HAT;
        return actor->StartChangeOutfit(items, 1, false, true, false);
    }
    if (part == item::CLOTHES_PART_TOPS) {
        if (isBottomOff) {
            AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
            if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
                return false;
            }
            AcPlayer::ActionChangeOutfitItem items[2];
            items[0].item = item;
            items[0].slot = SvPlayerOutfit::SLOT_TOP_WEAR;
            items[1].item = SvFgName::s_Empty;
            items[1].slot = SvPlayerOutfit::SLOT_BOTTOM_WEAR;
            return actor->StartChangeOutfit(items, 2, false, true, false);
        }
        AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
        if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
            return false;
        }
        const SvFgName tops = item;
        AcPlayer::ActionChangeOutfitItem items[1];
        items[0].item = tops;
        items[0].slot = SvPlayerOutfit::SLOT_TOP_WEAR;
        return actor->StartChangeOutfit(items, 1, false, true, false);
    }
    return false;
}

// 0x005C82D0 (name is ours)
bool PlayerStartHalloweenChange(const SvFgName* item, u8 slot, u8 isRest)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartHalloweenChange(item, slot, isRest);
}

// 0x005C8324 (name is ours)
bool PlayerStartChangeOutfitIndoorThink(u8 mannequin, u8 unknown1)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartChangeOutfitIndoorThink(mannequin, unknown1);
}

// 0x005C836C (name is ours)
bool PlayerStartCockroachesGoneAnnouncement()
{
    if (!PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_NET, false)) {
        return false;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->StartAnnouncement(AcPlayer::ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_COCKROACHES_GONE,
                                    HumanAnimName::LOAN_COMPLETE_1, 0, &SvFgName::s_Empty, 0, 1, 1,
                                    static_cast<u8>(PLAYER_CONST_887ABC), 0)) {
        return true;
    }
    return false;
}

// 0x005C83F0 (name after the address)
bool Func5C83F0()
{
    if (!g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_3)) {
        if (!Func5C6D08(netgame::PLAYER_NO_MAX)) {
            return false;
        }
        g_PlayerWork.flags.On(UnknownAAEAD4::FLAG_UNKNOWN_3);
    }
    return true;
}

// 0x005C8430 (name is ours)
void PlayerStartTransactionReceive2(u8 kind)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor != NULL) {
        actor->StartTransactionReceive2(kind);
    }
}

// the state that PlayerUpdateStateAt builds for a player of another console
// 0x00A85768 (name is ours)
PlayerState g_PlayerSentState;

// 0x005C845C (name is ours)
PlayerState* PlayerUpdateStateAt(u32 player, u32 stage, const nn::math::VEC3_* position, u16 rotation, u8 actionName)
{
    if (player >= netgame::PLAYER_NO_MAX) {
        return NULL;
    }
    PlayerState* state = netgame::GetMyPlayerNo() == player ? &g_PlayerWork.states[player] : &g_PlayerSentState;
    PlayerMakeState(state, static_cast<netgame::PlayerNo>(player), stage, position, rotation, actionName);
    netgame::UpdateState(netgame::s_PlayerStates[player], state, false);
    return state;
}

// 0x005C8500 (name is ours)
bool PlayerAllowBoatGetUp()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_CurrentAction != PlayerAction::BOAT_SITTING) {
        return false;
    }
    actor->m_ActionFlags.Clear(AcPlayer::ACTION_FLAG_UNKNOWN_50);
    return true;
}

// 0x005C8544 (name after the address)
void Func5C8544()
{
    g_PlayerWork.flags.On(UnknownAAEAD4::FLAG_UNKNOWN_11);
}

// 0x005C8640 (name is ours)
bool PlayerIsConnectionWalk(netgame::PlayerNo player)
{
    AcPlayer* actor = PlayerGetActor(player, false);
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::EXIT_CONNECTION_WALK) {
        return true;
    }
    actor = PlayerGetActor(player, false);
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::ENTER_CONNECTION_WALK) {
        return true;
    }
    return false;
}

// 0x005C8698 (name is ours)
bool PlayerStartBarberRestoreOutfit(const SvFgName* hat, const SvFgName* accessory)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartBarberRestoreOutfit(hat, accessory);
}

// 0x005C86E0 (name is ours; a nop that falls into PlayerRequestItemAnnouncement)
bool PlayerRequestGotItemAnnouncement(const SvFgName* item)
{
    return PlayerRequestItemAnnouncement(AcPlayer::ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_GOT_ITEM,
                                         HumanAnimName::LOAN_COMPLETE_1, item);
}

// 0x005C86F4 (name is ours)
bool PlayerRequestItemAnnouncement(u8 file, u8 message, u16 anim, const SvFgName* item)
{
    const PlayerAnnouncement announcement(file, message, anim, 0, item, 0, 0, 0, 0, 1, 1, PLAYER_CONST_887ABC);
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_STAGE_ANNOUNCEMENT)) {
        return false;
    }
    g_PlayerWork.flags.On(UnknownAAEAD4::FLAG_STAGE_ANNOUNCEMENT);
    g_PlayerWork.stage.announcement = announcement;
    return true;
}

// 0x005C87AC (name is ours)
bool PlayerGetPositionAndAngle(ssys::ma::Vec3* position, math::Angle16* angle, u8 player, bool isAny)
{
    AcPlayer* actor = PlayerGetActor(static_cast<netgame::PlayerNo>(player), isAny);
    if (actor == NULL) {
        return false;
    }
    position->x = actor->m_Position.x;
    position->y = actor->m_Position.y;
    position->z = actor->m_Position.z;
    *angle = actor->m_Rotation.y;
    return true;
}

// 0x005C87F4 (name is ours)
bool PlayerIsTransactionReceive1Done()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor == NULL || actor->m_CurrentAction != PlayerAction::TRANSACTION_RECEIVE_1) {
        return false;
    }
    return actor->m_Model.IsAnimFinished(0);
}

// 0x005C8834 (name is ours)
bool PlayerStartShockedAfterShot()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING) ||
        actor->m_CurrentAction != PlayerAction::SLINGSHOT_SHOOT_END) {
        return false;
    }
    return actor->DoEmoticonAction(EMOTICON_SHOCKED, 1, PLAYER_CONST_887CB4, 5, 1, NULL, 2, 0);
}

// 0x005C88B8 (name is ours)
bool PlayerDisappearIfControlled()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor != NULL && actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_IS_CONTROLLED) &&
        !actor->ChangeAction(PlayerAction::DISAPPEAR, NULL, false)) {
        Func5C1344();
        return false;
    }
    Func5C1344();
    return true;
}

// 0x005C8A20 (name is ours)
bool PlayerIsTransactionPassItemShown()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_CurrentAction != PlayerAction::TRANSACTION_PASS) {
        return false;
    }
    if (actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_UNKNOWN_90)) {
        return true;
    }
    return false;
}

// 0x005C8A5C (name is ours)
bool PlayerIsTransactionReceive2Done()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_CurrentAction != PlayerAction::TRANSACTION_RECEIVE_2) {
        return false;
    }
    if (actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_UNKNOWN_89)) {
        return true;
    }
    return false;
}

// 0x005C8A98 (name is ours)
f32 PlayerGetCameraHeightRatio()
{
    // the camera heights of the ratios 1 and 0
    const f32 LOW = 48.1f;
    const f32 HIGH = 111.9f;
    const ssys::ma::Vec3* position = PlayerGetPositionForCamera();
    if (position == NULL) {
        return 0.0f;
    }
    const f32 y = position->y;
    if (y >= HIGH) {
        return 0.0f;
    }
    if (y <= LOW) {
        return 1.0f;
    }
    return (y - HIGH) * (1.0f / (LOW - HIGH));
}

// 0x005C8B84 (name is ours)
bool PlayerIsSittingOnChair(ssys::ma::Vec3* position, netgame::PlayerNo player)
{
    AcPlayer* actor = PlayerGetActor(player, true);
    if (actor == NULL || (actor->m_CurrentAction != PlayerAction::FTR_CHAIR_SITTING &&
                          actor->m_CurrentAction != PlayerAction::FTR_CHAIR_SIT_FAIL &&
                          actor->m_CurrentAction != PlayerAction::CHAIR_SIT_TURN)) {
        actor = PlayerGetActor(player, true);
        if (actor == NULL || actor->m_CurrentAction != PlayerAction::EMOTICON ||
            !actor->m_State.flags2.Test(PlayerState::FLAG2_SITTING) ||
            actor->m_State.flags.Test(PlayerState::FLAG_SITTING_BOAT) ||
            actor->m_State.flags2.Test(PlayerState::FLAG2_SITTING_OTHER)) {
            return false;
        }
    }
    if (position != NULL) {
        position->x = actor->m_Position.x;
        position->y = actor->m_Position.y;
        position->z = actor->m_Position.z;
    }
    return true;
}

// 0x005C8C84 (name is ours)
bool PlayerStartChangeOutfitWithoutItems(u8 isCameraAngle, u8 isCounted)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->StartChangeOutfitWithoutItems(isCameraAngle, true, false, isCounted)) {
        return true;
    }
    return false;
}

// 0x005C8CC4 (name is ours)
void PlayerUpdateCensusPicturesReceived()
{
    if (IsSaveIoOnMainData()) {
        return;
    }
    SvPlayer* player = g_PlayerWork.own.pPlayer;
    if (player == NULL) {
        return;
    }
    const u32 count = player->unlockedItems.CountOfKind(item::KIND_BROMIDE, false);
    GetCensus()->SetNpcPicturesReceived(count);
}

// 0x005C8D14 (name is ours)
bool PlayerIsStandingNpcEmoticon()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL || actor->m_CurrentAction != PlayerAction::EMOTICON ||
        actor->m_State.GetActionData<AcPlayer::ActionEmoticon>()->npcNotify != 1) {
        return false;
    }
    actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor != NULL && actor->m_State.flags2.Test(PlayerState::FLAG2_SITTING)) {
        return false;
    }
    actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor != NULL && actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    actor = PlayerGetActor(netgame::PLAYER_NO_MAX, true);
    if (actor != NULL && actor->m_State.flags2.Test(PlayerState::FLAG2_SLEEPING)) {
        return false;
    }
    return true;
}

// 0x005C8DC8 (name is ours)
bool PlayerIsConnectionStair(netgame::PlayerNo player)
{
    AcPlayer* actor = PlayerGetActor(player, false);
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::EXIT_CONNECTION_STAIR_UP) {
        return true;
    }
    actor = PlayerGetActor(player, false);
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::EXIT_CONNECTION_STAIR_DOWN) {
        return true;
    }
    actor = PlayerGetActor(player, false);
    if (actor != NULL && actor->m_CurrentAction == PlayerAction::ENTER_CONNECTION_STAIR) {
        return true;
    }
    return false;
}

// 0x005C8E44 (name is ours)
bool PlayerRequestResidentAnnouncement(bool isUnknown1)
{
    const PlayerAnnouncement announcement(AcPlayer::ANNOUNCEMENT_FILE_SYS_PLAYER,
                                          isUnknown1 ? SYS_PLAYER_UNKNOWN_1 : SYS_PLAYER_OFFICIAL_RESIDENT,
                                          HumanAnimName::LOAN_COMPLETE_1, 0, &SvFgName::s_Empty,
                                          SYS_PLAYER_CAN_NOW_SAVE_AND_QUIT, 12, 1, 0, 1, 1, PLAYER_CONST_887ABC);
    if (g_PlayerWork.unkFlags.Test(PlayerWork::UNK_FLAG_0)) {
        return false;
    }
    g_PlayerWork.unkFlags.On(PlayerWork::UNK_FLAG_0);
    g_PlayerWork.own.announcement = announcement;
    return true;
}

// 0x005C8F24 (name is ours)
bool PlayerRequestBirthdayAnnouncement()
{
    return PlayerRequestAnnouncement(SYS_PLAYER_HAPPY_BIRTHDAY_TO_ME, HumanAnimName::LOAN_COMPLETE_1);
}

// 0x005C8F30 (name is ours)
bool PlayerStartEmoticon(u8 emoticon, u32 endKind)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SITTING_BOAT) ||
        actor->m_State.flags2.Test(PlayerState::FLAG2_SLEEPING)) {
        return false;
    }
    return actor->DoEmoticonAction(static_cast<EmoticonId>(emoticon), endKind, 0, 0, 0, NULL, 0, 0);
}

// 0x005C8FB0 (name is ours)
const PlayerState* PlayerMakeStartState(netgame::PlayerNo player)
{
    if (player >= netgame::PLAYER_NO_MAX || !netgame::IsMultiplePlayer() || netgame::GetMyPlayerNo() == player ||
        !netgame::ExistsPlayer(player)) {
        return NULL;
    }
    const PlayerStartInfo& info = g_PlayerWork.own.startInfo;
    if (info.m_Stage >= stage::NAME_NONE || stage::GetCurrent() != info.m_Stage) {
        return NULL;
    }
    const PlayerStartPosition* position = &info.m_Positions[player];
    PlayerState current;
    std::memcpy(&current, PlayerGetState(player), sizeof(PlayerState));
    const u32 action = player == netgame::PLAYER_NO_0 ? info.m_HostAction : info.m_GuestAction;
    const bool isSameStage = info.m_Stage == current.stage;
    const PlayerActionInfo* actionInfo = GetPlayerActionInfo(static_cast<u8>(action));
    const bool isRemoteMoveTo = actionInfo != NULL && (actionInfo->flags & PlayerActionInfo::FLAG_UNKNOWN_7) != 0;
    if (isSameStage) {
        if (!isRemoteMoveTo) {
            return NULL;
        }
        PlayerMakeState(&g_PlayerSentState, player, info.m_Stage, &position->position, position->rotationY, action);
        return &g_PlayerSentState;
    }
    return PlayerUpdateStateAt(player, info.m_Stage, &position->position, position->rotationY, action);
}

// 0x005C913C (name after the address)
bool Func5C913C(PlayerStageUnknown18* value)
{
    if (g_PlayerWork.stage.unk_0x18 != NULL || value == NULL) {
        return false;
    }
    g_PlayerWork.stage.unk_0x18 = value;
    return true;
}

// 0x005C9164 (name is ours)
bool PlayerIsDanceDone()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    switch (actor->m_CurrentAction) {
    case PlayerAction::EMOTICON:
        if (actor->m_Unknown5BA[5].IsDone() &&
            actor->m_State.GetActionData<AcPlayer::ActionEmoticon>()->emoticon == EMOTICON_SHRUNK_FUNK_SHUFFLE) {
            return true;
        }
        break;
    case PlayerAction::UNKNOWN_227:
        if (actor->m_Unknown5BA[3].IsDone()) {
            return true;
        }
        break;
    }
    return false;
}

// 0x005C91D4 (name is ours)
bool PlayerRequestDiyGeniusAnnouncement()
{
    return PlayerRequestAnnouncement(SYS_PLAYER_DIY_GENIUS, HumanAnimName::LOAN_COMPLETE_1);
}

// 0x005C91E0 (name is ours)
bool PlayerRequestDonationGoalAnnouncement()
{
    PlayerSaveNumber save = g_PlayerWork.netPlayerList.saveNumbers[netgame::GetMyPlayerNo() & 3];
    if (!SvIsAnyPlayerSaveNo(save)) {
        save = static_cast<PlayerSaveNumber>(8);
    }
    return PlayerRequestItemAnnouncement(AcPlayer::ANNOUNCEMENT_FILE_SYS_PLAYER,
                                         SvIsValidPlayerSaveNo(save) ? SYS_PLAYER_PROJECT_DONATION_GOAL_MET
                                                                     : SYS_PLAYER_HELPED_MEET_DONATION_GOAL,
                                         HumanAnimName::LOAN_COMPLETE_1, &SvFgName::s_Empty);
}

// 0x005C923C (name is ours)
bool PlayerRequestDownPaymentItemAnnouncement()
{
    return PlayerRequestItemAnnouncement(AcPlayer::ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_PAID_DOWN_PAYMENT,
                                         HumanAnimName::LOAN_COMPLETE_1, &SvFgName::s_Empty);
}

// 0x005C9254 (name is ours)
bool PlayerRequestGoldenAxeAnnouncement()
{
    return PlayerRequestItemAnnouncement(AcPlayer::ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_GOT_GOLDEN_AXE,
                                         HumanAnimName::LOAN_COMPLETE_1, &SvFgName::s_Empty);
}

// 0x005C926C (name is ours)
bool PlayerRequestGoldenNetAnnouncement()
{
    return PlayerRequestItemAnnouncement(AcPlayer::ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_GOT_GOLDEN_NET,
                                         HumanAnimName::LOAN_COMPLETE_1, &SvFgName::s_Empty);
}

// 0x005C9284 (name is ours)
bool PlayerRequestBadgeAnnouncement(u8 message)
{
    return PlayerRequestItemAnnouncement(AcPlayer::ANNOUNCEMENT_FILE_SYS_GET_BADGE, message,
                                         HumanAnimName::LOAN_COMPLETE_1, &SvFgName::s_Empty);
}

// 0x005C929C (name is ours)
bool PlayerRequestGoldenShovelAnnouncement()
{
    return PlayerRequestItemAnnouncement(AcPlayer::ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_GOT_GOLDEN_SHOVEL,
                                         HumanAnimName::LOAN_COMPLETE_1, &SvFgName::s_Empty);
}

// 0x005C92B4 (name is ours)
bool PlayerRequestCockroachShock()
{
    if (IsSaveIoOnMainData()) {
        return false;
    }
    SvPlayer* player = g_PlayerWork.own.pPlayer;
    if (player == NULL) {
        return false;
    }
    if (!stage::IsOwnHouseRoom(stage::GetCurrent())) {
        return false;
    }
    if (!player->unk_0x8F77.unk_0x8_7) {
        player->unk_0x8F77.unk_0x8_7 = 1;
        g_PlayerWork.flags.On(UnknownAAEAD4::FLAG_SHOCKED);
    }
    return true;
}

// 0x005C933C (name after the address)
bool Func5C933C()
{
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_6)) {
        return false;
    }
    g_PlayerWork.flags.On(UnknownAAEAD4::FLAG_UNKNOWN_6);
    return true;
}

// 0x005C9364 (name is ours)
bool PlayerRequestHomeLoanPaidAnnouncement()
{
    return PlayerRequestItemAnnouncement(AcPlayer::ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_PAID_OFF_HOME_LOAN,
                                         HumanAnimName::LOAN_COMPLETE_1, &SvFgName::s_Empty);
}

// 0x005C937C (name is ours)
bool PlayerRequestGoldenWateringCanAnnouncement()
{
    return PlayerRequestItemAnnouncement(AcPlayer::ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_GOT_GOLDEN_WATERING_CAN,
                                         HumanAnimName::LOAN_COMPLETE_1, &SvFgName::s_Empty);
}

// 0x005C9394 (name is ours)
bool PlayerRequestGoldenFishingRodAnnouncement()
{
    return PlayerRequestItemAnnouncement(AcPlayer::ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_GOT_GOLDEN_FISHING_ROD,
                                         HumanAnimName::LOAN_COMPLETE_1, &SvFgName::s_Empty);
}

// 0x005C93AC (name is ours)
bool PlayerRequestJokeBookAnnouncement()
{
    return PlayerRequestItemAnnouncement(AcPlayer::ANNOUNCEMENT_FILE_SYS_PLAYER, SYS_PLAYER_JOKE_BOOK_FILLED,
                                         HumanAnimName::LOAN_COMPLETE_1, &SvFgName::s_Empty);
}

// the paths of the shared files that PlayerLoadCommonResources reads by a pointer (names are ours)
// 0x00954F64
const char* g_PlayerCommonModelPath = "Player/sklt_mdl/Common.bcres";
// 0x00954F68
const char* g_PlayerFaceMaterialName = "mt_FaceC00";

extern g3d::ResourceLoader g_PlayerMiiLoader;

namespace {
// (inline) loads a shared file into the heap of the allocator and sets it up (false: the request failed)
inline bool LoadCommonFile(g3d::ResourceLoader* loader, const char* path, g3d::ResourceLoader* additional)
{
    if (loader->m_SetupResult != g3d::ResourceSet::SETUP_RESULT_NONE && loader->m_GraphicsFile.IsValid()) {
        return true;
    }
    if (!loader->LoadAsync(sead::SafeStringBase<char>(path), sead::HeapMgr::s_pInstance->getCurrentHeap(), g3d::ResourceLoader::CGFX_ALIGNMENT)) {
        return false;
    }
    loader->InitializeCgfx(&g_PlayerWork.allocator, additional, true);
    return true;
}
} // namespace

// 0x005C93C4 (name is ours)
// resets the work of all players and loads the shared files of the player models into the heap "PlayerLUT": the body
// model, the textures of the legs, the lookup tables and the Mii file (against the lookup tables); when the Mii file
// is new, its face material gives the fragment shader of the Mii models (false: a heap or a request failed)
bool PlayerLoadCommonResources()
{
    PlayerResetAll();
    if (g_PlayerWork.allocator.m_pHeap == NULL &&
        !g_PlayerWork.allocator.CreateExpHeap(0xA00, sead::HeapMgr::s_pInstance->getCurrentHeap(), sead::SafeStringBase<char>("PlayerLUT"),
                                               sead::Heap::HEAP_DIRECTION_FORWARD, false)) {
        return false;
    }
    if (!LoadCommonFile(&g_PlayerCommonModelLoader, g_PlayerCommonModelPath, NULL)) {
        return false;
    }
    if (!LoadCommonFile(&g_PlayerLegsTexLoader, "Player/legs_tex/Common.bcres", NULL)) {
        return false;
    }
    if (!LoadCommonFile(&g_PlayerLutLoader, "Player/LUT/LUT.bcres", NULL)) {
        return false;
    }
    g3d::ResourceLoader* loader = &g_PlayerMiiLoader;
    if (loader->m_SetupResult != g3d::ResourceSet::SETUP_RESULT_NONE && loader->m_GraphicsFile.IsValid()) {
        return true;
    }
    if (!loader->LoadAsync(sead::SafeStringBase<char>("Player/Mii/Mii.bcres"), sead::HeapMgr::s_pInstance->getCurrentHeap(),
                           g3d::ResourceLoader::CGFX_ALIGNMENT)) {
        return false;
    }
    loader->InitializeCgfx(&g_PlayerWork.allocator, &g_PlayerLutLoader, true);
    nw::gfx::res::ResModel model(loader->m_GraphicsFile.GetModels(0));
    nw::gfx::res::ResMaterial material = model.FindMaterial(g_PlayerFaceMaterialName);
    cfl::SetFragmentShader(nw::gfx::res::ResFragmentShader(
        material.ptr()->fragmentShader.To<nw::gfx::res::ResFragmentShaderData>()));
    return true;
}

// 0x005C96F0 (name is ours)
s32 PlayerGetBusyKind(bool isGetOffBoat)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return PLAYER_BUSY_NONE;
    }
    const PlayerActionInfo* info = actor->GetActionInfo();
    if (info == NULL) {
        return PLAYER_BUSY_NONE;
    }
    if (stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent())) {
        return PLAYER_BUSY_NONE;
    }
    if (g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_NOT_BUSY)) {
        return PLAYER_BUSY_NONE;
    }
    const u32 kind = info->unknown6 >> 4;
    if (kind >= PLAYER_BUSY_NUM) {
        return PLAYER_BUSY_NONE;
    }
    switch (kind) {
    case PLAYER_BUSY_DEMO:
        if (demo::CheckOrder(demo::INTERACT, false) || demo::CheckOrder(demo::DEFAULT_TALK, false) ||
            demo::CheckOrder(demo::SAVE, false)) {
            DemoActor* talk = demo::GetTalkActor();
            if (stage::GetCurrent() != 0 && talk != NULL && talk->GetIndex() == PROC_AC_VERSATILE_FLOW) {
                return PLAYER_BUSY_WINDOW;
            }
            if (BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_ATM_FIRST + 4) ||
                BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_ATM_FIRST) ||
                BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_ATM_FIRST + 1) || BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_ATM_FIRST + 2) ||
                BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_ATM_FIRST + 3) || BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_TICKET_EXCHANGE) ||
                BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_CATALOG) || BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_MELODY_0) ||
                BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_BBS_MGR) || BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_BULLETIN_BOARD) ||
                BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_ITEM_SELECT_FIRST + 34) ||
                BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_AUDIO_PLAYER_MGR) || BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_AUDIO_PLAYER) ||
                BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_ITEM_SELECT_FIRST + 23) ||
                BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_EXPLAIN_PLATE_FISH) ||
                BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_EXPLAIN_PLATE_INSECT)) {
                return PLAYER_BUSY_WINDOW;
            }
            DemoActor* demoActor = demo::GetActor();
            if (demoActor == NULL) {
                return PLAYER_BUSY_TALK;
            }
            return demoActor->vf_0x44();
        }
        if (demo::CheckOrder(demo::PLAYER_THINK, false) || demo::CheckOrder(demo::ISLAND_FORCE_LEAVE_THINK, false) ||
            actor->PlayerSimpleMessage::IsActive()) {
            return PLAYER_BUSY_WINDOW;
        }
        return PLAYER_BUSY_NONE;
    case PLAYER_BUSY_BOAT:
        if (isGetOffBoat) {
            return PLAYER_BUSY_BOAT;
        }
        if (demo::CheckOrder(demo::INTERACT, false) || demo::CheckOrder(demo::DEFAULT_TALK, false)) {
            return PLAYER_BUSY_TALK;
        }
        return PLAYER_BUSY_NONE;
    default:
        return kind;
    }
}

// 0x005C61E4 (name is ours)
bool PlayerStartShockedAtHoneycomb(const ssys::ma::Vec3* position)
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    const math::Angle16 angle = Actor::CalcAngleY(&actor->m_Position, position);
    return actor->DoEmoticonAction(EMOTICON_SHOCKED, 1, PLAYER_CONST_887AC4, PLAYER_CONST_887AC8, 0, &angle, 2, 0);
}

// 0x005C74F0 (name is ours)
bool PlayerStartChangeTopAndBottom(const SvFgName* top, const SvFgName* bottom, u32 unused)
{
    (void)unused;
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    AcPlayer::ActionChangeOutfitItem items[2];
    items[0].item = *top;
    items[0].slot = SvPlayerOutfit::SLOT_TOP_WEAR;
    items[1].item = *bottom;
    items[1].slot = SvPlayerOutfit::SLOT_BOTTOM_WEAR;
    return actor->StartChangeOutfit(items, 2, false, true, false);
}

// 0x005C7568 (name after the address)
void Func5C7568()
{
    g_PlayerWork.flags.On(UnknownAAEAD4::FLAG_UNKNOWN_9);
}

// 0x005C7704 (name after the address)
bool Func5C7704()
{
    return g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_3);
}

// 0x005C777C (name is ours)
bool PlayerIsBusyForReaction()
{
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MAX, false);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_State.flags2.Test(PlayerState::FLAG2_SLEEPING) || PlayerIsFishing() ||
        actor->m_State.flags.Test(PlayerState::FLAG_SITTING_BOAT)) {
        return true;
    }
    switch (actor->m_CurrentAction) {
    case PlayerAction::DIVE_BEGIN:
    case PlayerAction::DIVE:
    case PlayerAction::DIVE_END:
    case PlayerAction::JELLY_STING_BEGIN:
    case PlayerAction::JELLY_STING:
    case PlayerAction::JELLY_STING_END:
    case PlayerAction::FALL_IN_HOLE:
    case PlayerAction::IN_HOLE:
    case PlayerAction::EXIT_HOLE:
    case PlayerAction::BOAT_GET_UP:
    case PlayerAction::SIGNBOARD_WAIT:
        return true;
    }
    return false;
}

// 0x005C7C38 (name is ours)
f32 GetDoorEnterBrightness(u32 kind, bool isUnknown7, f32 frame)
{
    if (kind == 4) {
        return 1.0f;
    }
    f32 start;
    f32 end;
    GetDoorEnterFrames(&start, &end, kind);
    if (isUnknown7) {
        start += 30.0f;
        end += 30.0f;
    }
    if (frame > end) {
        return 0.0f;
    }
    if (frame >= start) {
        return CalcClampedRatio(frame, end, start);
    }
    return 1.0f;
}

// 0x005C7F08 (name is ours)
f32 GetDoorExitBrightness(u32 kind, f32 frame)
{
    if (kind == 4) {
        return 1.0f;
    }
    f32 start;
    f32 end;
    GetDoorExitFrames(&start, &end, kind);
    if (frame > end) {
        return 1.0f;
    }
    if (frame >= start) {
        return CalcClampedRatio(frame, start, end);
    }
    return 0.0f;
}

// 0x005C7F80 (name is ours)
bool PlayerIsTransactionPassDone()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MY_NO, true);
    if (actor == NULL) {
        return false;
    }
    if (actor->m_CurrentAction != PlayerAction::TRANSACTION_PASS) {
        return false;
    }
    if (actor->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_UNKNOWN_89)) {
        return true;
    }
    return false;
}

// 0x005C7E24 (name is ours)
void PlayerStartTransactionPutaway(u8 kind, bool isTalkAfter)
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player != NULL) {
        player->StartTransactionPutaway(kind, isTalkAfter);
    }
}

// 0x005C7E58 (name is ours)
void PlayerStartTransactionReceive(u8 kind, const ssys::ma::Vec3* target)
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player != NULL) {
        player->StartTransactionReceive(kind, target);
    }
}

// 0x005C7E8C (name after the address)
void Func5C7E8C(u32 value)
{
    const bool isSet = g_PlayerWork.flags.Test(UnknownAAEAD4::FLAG_UNKNOWN_9);
    g_PlayerWork.flags.Clear(UnknownAAEAD4::FLAG_UNKNOWN_9);
    if (isSet && value != 0) {
        AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
        if (player != NULL) {
            player->m_Unknown5BA[1].Set(value);
        }
    }
}

// 0x005C8918 (name is ours)
SvFgName PlayerMakeDesignClothes(u32 slot, u32 clothesType)
{
    if (slot < 10) {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL) {
            const SvMyDesign* design = player->designs.GetDesign(slot);
            if (clothesType > SvMyDesign::PATTERN_TYPE_SLEEVELESS_SHIRT) {
                clothesType = design->GetClothesType();
            }
            SvFgName::Name id;
            switch (clothesType) {
            case SvMyDesign::PATTERN_TYPE_LONG_SLEEVE_DRESS:
                id = SvFgName::NAME_CUSTOM_DESIGN_LONG_SLEEVE_DRESS;
                break;
            case SvMyDesign::PATTERN_TYPE_SHORT_SLEEVE_DRESS:
                id = SvFgName::NAME_CUSTOM_DESIGN_SLEEVE_DRESS;
                break;
            case SvMyDesign::PATTERN_TYPE_SLEEVELESS_DRESS:
                id = SvFgName::NAME_CUSTOM_DESIGN_TANK_DRESS;
                break;
            case SvMyDesign::PATTERN_TYPE_LONG_SLEEVE_SHIRT:
                id = SvFgName::NAME_CUSTOM_DESIGN_LONG_SLEEVE_SHIRT;
                break;
            case SvMyDesign::PATTERN_TYPE_SHORT_SLEEVE_SHIRT:
                id = SvFgName::NAME_CUSTOM_DESIGN_T_SHIRT_DISTORTED_SLEEVES;
                break;
            case SvMyDesign::PATTERN_TYPE_SLEEVELESS_SHIRT:
                id = SvFgName::NAME_CUSTOM_DESIGN_TANK_SHIRT;
                break;
            default:
                id = SvFgName::NAME_CUSTOM_DESIGN_T_SHIRT;
                break;
            }
            SvFgName clothes(static_cast<SvFgName::ID>(id));
            clothes.Func6BC46C(slot);
            return clothes;
        }
        return SvFgName::s_Empty;
    }
    return SvFgName::s_Empty;
}

// 0x005C8C40 (name is ours)
bool PlayerStartUseMedicine(u8 isCured)
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    if (player->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    if (player->StartUseMedicine(isCured)) {
        return true;
    }
    return false;
}

// the actions of the player (values and names after libgarden's PlayerAction::Name)
// 0x00882B4C
extern const u32 PLAYER_ACTION_HIDE = 0;
// 0x00882B50
extern const u32 PLAYER_ACTION_IDLE = 6;
// 0x00882B60
extern const u32 PLAYER_ACTION_EXIT_CONNECTION_WALK = 47;
// 0x00882B64
extern const u32 PLAYER_ACTION_EXIT_CONNECTION_WALK_SLOW = 48;
// 0x00882B68
extern const u32 PLAYER_ACTION_EXIT_CONNECTION_RUN = 49;
// 0x00882B6C
extern const u32 PLAYER_ACTION_EXIT_AUTOCAMP = 50;
// 0x00882B70
extern const u32 PLAYER_ACTION_EXIT_CONNECTION_STAIR_UP = 52;
// 0x00882B74
extern const u32 PLAYER_ACTION_EXIT_CONNECTION_STAIR_DOWN = 53;
// 0x00882B78
extern const u32 PLAYER_ACTION_DOOR_EXIT_WAIT = 70;
// 0x00882B7C
extern const u32 PLAYER_ACTION_DOOR_EXIT_BEGIN = 71;
// 0x00882B84
extern const u32 PLAYER_ACTION_191 = 191;
// 0x00882B88
extern const u32 PLAYER_ACTION_GREET = 230;
// 0x00882B8C
extern const u32 PLAYER_ACTION_2 = 2;
// 0x00882B90
extern const u32 PLAYER_ACTION_3 = 3;
// 0x00882B80
extern const u32 PLAYER_ACTION_FTR_BED_SLEEP = 130;
// the Z offset of the player in bed (name is ours; read by AcPlayer and the entrance of Dream with FTR_BED_SLEEP)
// 0x00887A88
extern const f32 PLAYER_BED_SLEEP_OFFSET = 11.0f;

// the shared graphics files of the player models (Player/LUT/LUT.bcres, Player/legs_tex/Common.bcres,
// Player/Mii/Mii.bcres and a fourth; names are ours)
// 0x00AB01A0
g3d::ResourceLoader g_PlayerLutLoader;
// 0x00AB02A8
g3d::ResourceLoader g_PlayerLegsTexLoader;
// 0x00AB03B0
g3d::ResourceLoader g_PlayerMiiLoader;
// 0x00AB04B8
g3d::ResourceLoader g_PlayerCommonModelLoader;

// 0x005C0424 (name is ours)
void PlayerOwnWork::Reset()
{
    announcement = PlayerAnnouncement();
    unk_0x18 = 27000;
    savedStateFlags2 = BitFlag<7>();
    startInfo.Reset();
    date = time::GetFirstDate2();
    for (u32 i = 0; i < 2; i++) {
        storedInventories[i].Clear();
    }
    unk_0xEC.Clear();
    for (u32 bit = 0; bit < BitFlag<2>::BIT_NUM; bit++) {
        storedInventoryFlags.Clear(bit);
        for (u32 i = 0; i < 4; i++) {
            unk_0x1C4[i].Clear(bit);
        }
    }
    for (u32 i = 0; i < 4; i++) {
        outfits[i].Clear();
    }
    for (u8 bit = 0; bit < BitFlag<4>::BIT_NUM; bit++) {
        unk_0x1C9.Clear(bit);
    }
    for (u32 i = 0; i < 4; i++) {
        for (u32 j = 0; j < 2; j++) {
            unk_0x1C[j][i] = SvFgName::s_Empty;
        }
        unk_0x3C[i] = SvFgName::s_Empty;
    }
    pPlayer = NULL;
    arrivalType = PLAYER_ARRIVAL_NONE;
}

// 0x005C0640 (name is ours)
void PlayerResetOwnWork()
{
    g_PlayerWork.unkFlags = BitFlag<9>();
    g_PlayerWork.own.Reset();
    PlayerResetStageWork();
}

// 0x005C0664 (name is ours)
void PlayerResetStageWork()
{
    g_PlayerWork.flags = UnknownAAEAD4();
    g_PlayerWork.stage.Reset();
    *ftr::GetUnknown9539E8() = 0;
    g_PlayerWork.actors[1] = NULL;
    g_PlayerWork.actors[2] = NULL;
    g_PlayerWork.actors[3] = NULL;
    g_PlayerWork.actors[0] = NULL;
}

// 0x005C06A4 (name is ours)
// 0x005C9C9C (copy)
void PlayerResetAll()
{
    memset(g_PlayerWork.netPlayerList.saveNumbers, PLAYER_SAVE_NUMBER_INVALID, sizeof(g_PlayerWork.netPlayerList.saveNumbers));
    g_PlayerWork.actors[0] = NULL;
    g_PlayerWork.actors[1] = NULL;
    g_PlayerWork.actors[2] = NULL;
    g_PlayerWork.actors[3] = NULL;
    memset(static_cast<void*>(&g_PlayerWork.netPlayerList.players), 0, sizeof(g_PlayerWork.netPlayerList.players));
    for (u32 i = 0; i < 4; i++) {
        memset(static_cast<void*>(&g_PlayerWork.states[i]), 0, sizeof(g_PlayerWork.states[i]));
        g_PlayerWork.states[i].stage = stage::NAME_NONE;
        memcpy(&g_PlayerWork.savedStates[i], &g_PlayerWork.states[i], sizeof(g_PlayerWork.savedStates[i]));
    }
    g_PlayerWork.unkFlags = BitFlag<9>();
    g_PlayerWork.own.Reset();
    PlayerResetStageWork();
}

// 0x005C9B60 (name is ours)
void PlayerStageWork::Reset()
{
    announcement = PlayerAnnouncement();
    unk_0x18 = NULL;
    for (u32 i = 0; i < 3; i++) {
        memset(unitMarks[i].bits, 0, sizeof(unitMarks[i].bits));
        unitMarks[i].isSet = false;
    }
    for (u32 i = 0; i < BeanLandList::NUM; i++) {
        beanLandList.positions[i] = ssys::ma::Vec3(0.0f, 0.0f, 0.0f);
        beanLandList.frames[i] = 0;
    }
    unk_0x1430 = VEC3_ZERO;
}

// 0x005C9E50 (name is ours)
PlayerWork::PlayerWork() : unk_0x2AA04(0.0f), unk_0x2AA08(0.0f)
{
    memset(netPlayerList.saveNumbers, PLAYER_SAVE_NUMBER_INVALID, sizeof(netPlayerList.saveNumbers));
    for (u32 i = 0; i < 4; i++) {
        memset(static_cast<void*>(&states[i]), 0, sizeof(states[i]));
        states[i].stage = stage::NAME_NONE;
        memcpy(&savedStates[i], &states[i], sizeof(savedStates[i]));
    }
    actors[0] = NULL;
    actors[1] = NULL;
    actors[2] = NULL;
    actors[3] = NULL;
    memset(static_cast<void*>(&netPlayerList.players), 0, sizeof(netPlayerList.players));
}

// 0x005CA15C (name is ours)
PlayerWork::~PlayerWork()
{
    // (only the members are destroyed)
}

// 0x005C029C (name is ours)
PlayerStartPosition::PlayerStartPosition(const nn::math::VEC3_& position, const math::Angle16& rotation) : rotationY(0)
{
    this->position = position;
    rotationY = rotation.value;
    _10 = 0;
}

// 0x005C02CC (name is ours)
PlayerStartPosition::PlayerStartPosition() : rotationY(0)
{
    position = VEC3_ZERO;
    _10 = 0;
}

// 0x005C02FC (name is ours)
void PlayerStartInfo::Set(stage::Name name, u32 hostAction, u32 guestAction, const PlayerStartPosition& position0,
                          const PlayerStartPosition& position1, const PlayerStartPosition& position2,
                          const PlayerStartPosition& position3)
{
    m_Stage = name;
    m_HostAction = hostAction;
    m_GuestAction = guestAction;
    m_Positions[0] = position0;
    m_Positions[1] = position1;
    m_Positions[2] = position2;
    m_Positions[3] = position3;
}

// 0x002FEB28 (name is ours)
SvPlayer* SvGetNetPlayerEntry(netgame::PlayerNo player)
{
    return SvGetNetPlayer(player);
}

// 0x00669A9C (name is ours)
f32 AcPlayer::Func669AA0Entry()
{
    return Func669AA0();
}

// 0x006508A0 (name is ours)
f32 AcPlayer::Func6508A4Entry()
{
    return Func6508A4();
}

// 0x00651E90 (name is ours)
f32 AcPlayer::Func651E94Entry()
{
    return Func651E94();
}

// 0x00665C18 (name is ours)
bool PlayerStartScorpionBiteFaint()
{
    if (PlayerStartRodOut(AcPlayer::ActionRodOut::NEXT_FAINT_SCORPION)) {
        return true;
    }
    if (!PlayerCanStartPoseTalk(PLAYER_TALK_POSE_STAND | PLAYER_TALK_POSE_NET, false) && !PlayerIsStandingNpcEmoticon()) {
        return false;
    }
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING)) {
        return false;
    }
    return actor->StartFaint(AcPlayer::ActionFaint::KIND_SCORPION);
}

// 0x00665EAC (name is ours)
bool PlayerStartPutawayHeldItem(u32 arms, u8 next)
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL) {
        return false;
    }
    u32 armFlags = actor->m_Model.m_ToolArmFlags;
    if (armFlags == 0) {
        const SvFgName tool = *actor->GetHeldTool();
        if (tool.IsEmpty()) {
            return false;
        }
        armFlags = HumanModel::ARM_FLAG_RIGHT;
    }
    switch (actor->m_CurrentAction) {
    case PlayerAction::SIT_TALK:
    case PlayerAction::LIE_TALK:
    case PlayerAction::SWIM_TALK:
        return false;
    }
    if ((armFlags & arms) == 0) {
        return false;
    }
    const math::Angle16 angle(0);
    if (IsUmbrella(actor->m_Model.GetToolItem())) {
        return actor->StartUmbrellaPutaway(next, NULL, angle);
    }
    return actor->StartPutawayHeldItem(next, NULL, angle);
}

// 0x0067D0F8 (name is ours)
bool PlayerIdleAfterSlingshotShoot()
{
    AcPlayer* actor = PlayerGetActor(netgame::PLAYER_NO_MY_NO, false);
    if (actor == NULL || actor->m_State.flags.Test(PlayerState::FLAG_SWIMMING) ||
        actor->m_CurrentAction != PlayerAction::SLINGSHOT_SHOOT_END) {
        return false;
    }
    return actor->StartIdleOrRetrieveTool(AcPlayer::GetInterruptIdleFrame(), false);
}

// 0x002A7720 (name is ours)
SvMannequin* GetHostMannequin(u32 index)
{
    SvPlayer* player = netgame::IsMultiplePlayer() ? SvGetNetPlayer(netgame::PLAYER_NO_HOST) : SvGetCurrentPlayer();
    return player->mannequins.Get(index);
}

// 0x005C74B4 (name is ours)
void PlayerSetNetMii(netgame::PlayerNo no, const SvPlayerMii* mii)
{
    SvPlayer* player = SvGetNetPlayer(no);
    if (player != NULL) {
        SvPlayerMii& playerMii = player->playerMii;
        playerMii = *mii;
        Func583828(&playerMii);
    }
}
