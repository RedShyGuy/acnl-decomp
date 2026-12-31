// The handlers of the packets of the network game (PacketQueue::s_PacketHandlers / s_SystemPacketHandlers; names are ours,
// after the packet ids of netgame/dPacketId.h).
#include "netgame/dPacketHandlers.h"

#include <string.h>

#include "Ac/dAcFtrExtern.h"
#include "time/time_Extern.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvGardenPlus.h"
#include "event/event_Extern.h"
#include "Other/dVisitorLocalInfo.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Bs/dBsStrcMgr.h"
#include "Bs/dBsTourBalloonMgr.h"
#include "Ac/dAcFtrMannequin.h"
#include "Ac/dAcPlayer.h"
#include "bg/bg_Extern.h"
#include "Bs/dBsCockroachMgr.h"
#include "Bs/dBsCockroachMgrExtern.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsPikoHanObjMgr.h"
#include "Bs/dBsShowMgr.h"
#include "Bs/dBsSnowBallMgr.h"
#include "Bs/dBsSnowBallMgrExtern.h"
#include "demo/demo_Api.h"
#include "fgobj/dBytePairPacket.h"
#include "fgobj/dDirectPlacePacket.h"
#include "fgobj/dPacket.h"
#include "fgobj/dTramplePacket.h"
#include "fgobj/dWaterPacket.h"
#include "ftr/dFtrApi.h"
#include "nn/nstd/nstd_String.h"
#include "Npc/dNpcNetPacketMgr.h"
#include "Npc/dNpcNetShareInfo.h"
#include "Other/dAtmWindow.h"
#include "Other/dShopUnitMap.h"
#include "Other/dTourResult.h"
#include "script/dWordCPtrSv.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvTown.h"
#include "Player/player_Extern.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/dAvatarId.h"
#include "Ac/dAcNpcSpMaikoExtern.h"
#include "sead/seadNew.h"
#include "sead/seadExpHeap.h"
#include "time/time_Api.h"
#include "net/dNet.h"
#include "Player/dPlayerApi.h"
#include "Other/dHeapInit.h"
#include "netgame/dGameGlobals.h"
#include "netgame/dSaveBlock.h"
#include "netgame/dJoinMgr.h"
#include "netgame/dPacketId.h"
#include "netgame/netgame_Api.h"
#include "Other/dTourData.h"
#include "stage/dTransitionMgr.h"

namespace netgame {
namespace packet {
// the game packets of the network game itself

// 0x00181494 (name is ours)
void OnUnknown0(PlayerNo, const void*, u32, u32, u8)
{
    // empty (in the original too)
}

// 0x0018610C (name is ours)
void OnPlayerStage(PlayerNo, const void* data, u32, u32, u8)
{
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    const StageMgr::PlayerStageUpdatePacket packet = *static_cast<const StageMgr::PlayerStageUpdatePacket*>(data);
    const u16 value = packet.value;
    const PlayerNo player = static_cast<PlayerNo>(value & 3);
    const PlayerNo receiver = static_cast<PlayerNo>(value >> 13);
    if (value & (1 << 2)) {
        (*instance)->m_StageMgr.SetStage(player, static_cast<stage::Name>((value >> 3) & 0xFF));
    }
    if (value & (1 << 11)) {
        (*instance)->m_StageMgr.UpdateStageControl(player, (value >> 12) & 1);
    }
    if (receiver < PLAYER_NO_MAX) {
        PacketQueue& queue = (*instance)->m_PacketQueue;
        queue.BeginPacket();
        queue.EndPacket(PACKET_PLAYER_STAGE_ACK, receiver);
    }
}

// 0x001876B4 (name is ours)
void OnPlayerStageAck(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_StageMgr.m_LeaveConfirm.Add(sender);
}

// 0x00187624 (name is ours)
void OnTransition(PlayerNo, const void* data, u32, u32, u8)
{
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    const StageMgr::CurrentTransition received = *static_cast<const StageMgr::CurrentTransition*>(data);
    (*instance)->m_StageMgr.SetCurrentTransition(received);
    StageMgr::CurrentTransition transition;
    transition.Assign(received);
    const PlayerNo player = transition.player;
    const PlayerNo myNo = (*instance)->GetMyPlayerNo();
    if (player == myNo) {
        (*instance)->m_StageMgr.m_ArriveConfirm.Add(myNo);
    } else {
        PacketQueue& queue = (*instance)->m_PacketQueue;
        queue.BeginPacket();
        queue.EndPacket(PACKET_TRANSITION_START, player);
    }
}

// 0x00187814 (name is ours)
void OnTransitionsDone(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_StageMgr.ClearCurrentTransition();
}

// 0x00187E30 (name is ours)
void OnTransitionStart(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_StageMgr.m_ArriveConfirm.Add(sender);
}

// 0x00187938 (name is ours)
void OnNeedsController(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    PacketQueue& queue = mgr->m_PacketQueue;
    mgr->m_TransitionMgr.m_ExitingPlayer = sender;
    mgr->m_TransitionMgr.m_State = 0;
    queue.BeginPacket();
    queue.EndPacket(PACKET_NEEDS_CONTROLLER_ACK, sender);
}

// 0x00187828 (name is ours)
void OnNeedsControllerAck(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_StageMgr.m_Players.Add(sender);
}

// 0x00187B88 (name is ours)
void OnLeaveWithoutControl(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    PacketQueue& queue = mgr->m_PacketQueue;
    mgr->m_StageMgr.unk_0x20 = sender;
    queue.BeginPacket();
    queue.EndPacket(PACKET_LEAVE_WITHOUT_CONTROL_ACK, sender);
}

// 0x00187B54 (name is ours)
void OnLeaveWithoutControlAck(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_StageMgr.unk_0x23 = true;
}

// 0x00187B6C (name is ours)
void OnAskController(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_PayloadC.m_Player = sender;
}

// 0x001878C4 (name is ours)
void OnAskHost(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    const stage::Name stage = (*instance)->m_StageMgr.GetNextStage();
    PayloadB& payload = (*instance)->m_PayloadB;
    payload.Build(sender, stage);
    PacketQueue& queue = (*instance)->m_PacketQueue;
    queue.BeginPacket();
    if (payload.m_Size != 0) {
        queue.AddPacketData(payload.m_pBuffer, payload.m_Size);
    }
    queue.EndPacket(PACKET_PAYLOAD_B, sender);
}

// 0x001874B0 (name is ours)
void OnPayloadB(PlayerNo, const void* data, u32 size, u32, u8)
{
    PayloadB& payload = NetGameMgr::s_pInstance->m_PayloadB;
    payload.Set(data, size);
    payload.unk_0x8 = true;
}

// 0x00187578 (name is ours)
void OnTransitionRequest(PlayerNo sender, const void* data, u32, u32, u8)
{
    const StageMgr::TransitionRequest request = *static_cast<const StageMgr::TransitionRequest*>(data);
    StageMgr& stageMgr = NetGameMgr::s_pInstance->m_StageMgr;
    if (request.isDone) {
        stageMgr.FinishTransition(sender);
    } else {
        stageMgr.RequestTransition(sender, static_cast<stage::Name>(request.stage));
    }
}

// 0x001874DC (name is ours)
void OnPayloadD(PlayerNo sender, const void* data, u32 size, u32, u8)
{
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    PayloadD& payload = (*instance)->m_PayloadD;
    payload.Set(data, size);
    payload.Apply(sender, (*instance)->m_StageMgr.m_Stages.GetStage(sender));
    payload.Reset();
}

// 0x00187870 (name is ours)
void OnPayloadE(PlayerNo sender, const void* data, u32 size, u32, u8)
{
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    PayloadE& payload = (*instance)->m_PayloadE;
    payload.Set(data, size);
    payload.Apply(sender, (*instance)->m_StageMgr.m_Stages.GetStage(sender));
    payload.Reset();
}

// 0x0018743C (name is ours)
void OnPayloadA(PlayerNo sender, const void* data, u32 size, u32, u8)
{
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    const PlayerNo myNo = (*instance)->GetMyPlayerNo();
    PayloadA& payload = (*instance)->m_PayloadA;
    payload.Set(data, size);
    payload.Apply(myNo, sender, (*instance)->m_StageMgr.m_Stages.GetStage(myNo));
    payload.Reset();
}

// 0x00187844 (name is ours)
void OnPayloadC(PlayerNo, const void* data, u32 size, u32, u8)
{
    PayloadC& payload = NetGameMgr::s_pInstance->m_PayloadC;
    payload.Set(data, size);
    payload.unk_0x9 = true;
}

// 0x00185B78 (name is ours)
void OnLockRequest(PlayerNo sender, const void* data, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    const LockMgr::Cmd cmd = *static_cast<const LockMgr::Cmd*>(data);
    LockMgr& lock = mgr->m_LockMgr;
    lock.m_ReqCmdBit.Add(sender);
    lock.SetNextCmd(sender, cmd);
}

// 0x00187064 (name is ours)
void OnLockAnswer(PlayerNo sender, const void* data, u32, u32, u8)
{
    const LockMgr::RequestHandleState state = *static_cast<const LockMgr::RequestHandleState*>(data);
    NetGameMgr::s_pInstance->m_LockMgr.SetRequestHandleState(sender, state);
}

// 0x0018463C (name is ours)
void OnLockCmd(PlayerNo, const void* data, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    // the command (bits 0-4) and its issuer (bits 5-7)
    const u8 value = *static_cast<const u8*>(data);
    LockMgr& lock = mgr->m_LockMgr;
    lock.m_Action = LockMgr::ACTION_BEGIN;
    lock.m_Cmd = static_cast<LockMgr::Cmd>(value & 0x1F);
    lock.m_CmdIssuePlayer = static_cast<PlayerNo>(value >> 5);
}

// 0x00184F20 (name is ours)
void OnLockCanceled(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_LockMgr.SetRequestHandleState(sender, LockMgr::REQUEST_HANDLE_STATE_NONE);
}

// 0x00186E60 (name is ours)
void OnEntryData(PlayerNo, const void* data, u32 size, u32, u8)
{
    // the players the host sent it to (EntryData::SendToGuests), then the sections
    MachineBitTable targets;
    targets = *static_cast<const MachineBitTable*>(data);
    NetGameMgr::s_pInstance->m_EntryData.Receive(&targets, static_cast<const u8*>(data) + sizeof(MachineBitTable),
                                                 size - sizeof(MachineBitTable));
}

// 0x001879E4 (name is ours)
void OnEntryFlag(PlayerNo sender, const void* data, u32, u32, u8)
{
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    NetGameMgr::EntryData& entry = (*instance)->m_EntryData;
    u8* flag = entry.GetFlag(sender);
    if (flag != NULL) {
        std::memcpy(flag, data, NetGameMgr::EntryData::s_PlayerFlagSize);
    }
    entry.ApplyFlag(sender);
    if (GetNetgameType() == TYPE_RANDOM_MATCH) {
        IslandMgr& island = (*instance)->m_IslandMgr;
        if (island.m_State == 51) {
            island.m_Confirms[1].Add(sender);
        }
    } else {
        NetGameMgr::SaveDemoMgr& save = (*instance)->m_SaveDemoMgr;
        if (save.m_State == NetGameMgr::SaveDemoMgr::STATE_WAIT_GUESTS) {
            save.m_Confirm.Add(sender);
        }
    }
}

// 0x00187550 (name is ours)
void OnSaveBlock(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    const PlayerNo myNo = (*instance)->GetMyPlayerNo();
    (*instance)->m_LeaveMgr.m_Confirm.Add(myNo);
}

// 0x00185248 (name is ours)
void OnLeaveReady(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_LeaveMgr.m_Confirm.Add(sender);
}

// 0x001842E8 (name is ours)
void OnLockCancel(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_LockMgr.m_Action = LockMgr::ACTION_CANCEL;
}

// 0x00186C6C (name is ours)
void OnLockResult(PlayerNo, const void* data, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_LockMgr.m_State = *static_cast<const LockMgr::State*>(data);
}

// 0x001862A4 (name is ours)
void OnLockExec(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    LockMgr& lock = mgr->m_LockMgr;
    const LockMgr::Cmd cmd = lock.m_Cmd;
    const PlayerNo issuer = lock.m_CmdIssuePlayer;
    if (cmd == LockMgr::CMD_FRIEND_MATCH_ENTRY || cmd == LockMgr::CMD_RANDOM_MATCH_ENTRY) {
        mgr->m_Bits[0].Add(issuer);
    }
    lock.m_SuccessfulCmd = cmd;
    lock.m_Action = LockMgr::ACTION_WAIT_DELAY;
    lock.m_SourcePlayer = issuer;
}

// 0x001851F4 (name is ours)
void OnLockDone(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_LockMgr.m_HandleCmdBit.Remove(sender);
}

// 0x00184B68 (name is ours)
void OnEntryFinishedHost(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_Mgr8.m_Flag = true;
}

// 0x001842C8 (name is ours)
void OnEntryFinishedGuest(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_Mgr8.SetData(sender, true);
}

// 0x00185DA0 (name is ours)
void OnSessionOpen(PlayerNo, const void*, u32, u32, u8)
{
    const PlayerNo myNo = GetMyPlayerNo();
    NetGameMgr::s_pInstance->m_LeaveMgr.m_GuestConfirm.Add(myNo);
}

// 0x00185DC4 (name is ours)
void OnLeaveConfirm(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_LeaveMgr.m_GuestConfirm.Add(sender);
}

// 0x001879A0 (name is ours)
void OnSessionOpenRandomMatch(PlayerNo, const void*, u32, u32, u8)
{
    const PlayerNo myNo = GetMyPlayerNo();
    NetGameMgr::s_pInstance->m_IslandMgr.m_Confirms[6].Add(myNo);
}

// 0x001879C8 (name is ours)
void OnLeaveConfirmRandomMatch(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_IslandMgr.m_Confirms[6].Add(sender);
}

// 0x00182544 (name is ours)
void OnSaveEnd(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_SaveDemoMgr.m_Confirm.Add(sender);
}

// 0x00185ED0 (name is ours)
void OnSaveConfirmed(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    const PlayerNo myNo = (*instance)->GetMyPlayerNo();
    (*instance)->m_SaveDemoMgr.m_Confirm.Add(myNo);
}

// 0x00188090 (name is ours)
void OnRetire(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    const PlayerNo myNo = (*instance)->GetMyPlayerNo();
    (*instance)->m_IslandMgr.m_Confirms[5].Add(myNo);
}

// 0x001877E0 (name is ours)
void OnRetireReady(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_IslandMgr.m_Confirms[5].Add(sender);
}

// 0x0018829C (name is ours)
void OnNewHost(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_IslandMgr.unk_0x13E = true;
}

// 0x00187E78 (name is ours)
void OnRejoined(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_IslandMgr.m_Confirms[1].Add(sender);
}

// 0x0018668C (name is ours)
void OnTourSplit(PlayerNo, const void* data, u32, u32, u8)
{
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    // the players that stay (bits 0-7), that depart (bits 8-15) and the tour (bits 16-23; IslandMgr state 9)
    u32 split = *static_cast<const u32*>(data);
    IslandMgr& island = (*instance)->m_IslandMgr;
    island.UpdatePlayerTourSplit(split >> 8, split);
    if (!IsHost()) {
        island.m_TourName = static_cast<s32>(split) >> 16;
    }
    if (IsHost()) {
        NetGameMgr* mgr = *instance;
        PacketQueue& queue = mgr->m_PacketQueue;
        const PlayerNo requester = mgr->m_IslandMgr.m_TripRequestPlayer;
        for (s32 i = 0; i < PLAYER_NO_MAX; i++) {
            const PlayerNo no = static_cast<PlayerNo>(i);
            if (no != PLAYER_NO_HOST && no != requester && ExistsPlayer(no)) {
                queue.BeginPacket();
                queue.AddPacketData(&split, sizeof(split));
                queue.EndPacket(PACKET_TOUR_SPLIT, no);
            }
        }
    }
}

// 0x001870A4 (name is ours)
void OnTourGuestReady(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_IslandMgr.m_Confirms[1].Add(sender);
}

// 0x00187F98 (name is ours)
void OnTourLeaving(PlayerNo, const void* data, u32, u32, u8)
{
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    IslandMgr& island = (*instance)->m_IslandMgr;
    island.unk_0x143 = true;
    const PlayerNo leaving = *static_cast<const PlayerNo*>(data);
    island.m_LeavingPlayer = leaving;
    const PlayerNo myNo = GetMyPlayerNo();
    if (leaving != myNo) {
        (*instance)->m_IslandMgr.m_Confirms[5].Update(myNo, false);
    }
}

// 0x00187084 (name is ours)
void OnTourResult(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_IslandMgr.unk_0x147 = true;
}

// 0x00187530 (name is ours)
void OnTourPlayerLeft(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_IslandMgr.unk_0x145 = true;
}

// 0x00188310 (name is ours)
void OnTourAllStay(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_StageMgr.SetStages(mgr->m_Bits[0], stage::NAME_PREPARE_TOUR);
    ClearLockSource();
    SetLockUnlocked();
}

// 0x001860C4 (name is ours)
void OnGateRandomMatch(PlayerNo, const void* data, u32, u32, u8)
{
    // the flag (bits 8-15) and whether it closes (bits 0-7; RequestOpen/CloseGateRandomMatch)
    const u16 value = *static_cast<const u16*>(data);
    GateMgr& gate = NetGameMgr::s_pInstance->m_GateMgr;
    const GateMgr::Flag flag = static_cast<GateMgr::Flag>(value >> 8);
    if (value & 0xFF) {
        gate.Close(flag);
    } else {
        gate.Open(flag);
    }
}

// 0x001880DC (name is ours)
void OnTourStart(PlayerNo, const void*, u32, u32, u8)
{
    IslandMgr& island = NetGameMgr::s_pInstance->m_IslandMgr;
    island.StartTelopTimer();
    island.m_State = 11;
}

// 0x00186BFC (name is ours)
void OnSaveCommitStart(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_SaveDemoMgr.m_IsDone = true;
}

// 0x00186E5C (name is ours)
void OnUnknown95(PlayerNo, const void*, u32, u32, u8)
{
    // empty (in the original too)
}

// 0x001869C0 (name is ours)
void OnTourData(PlayerNo, const void* data, u32, u32, u8)
{
    TourData::Params params;
    std::memcpy(&params, data, sizeof(params));
    TourData::s_pInstance->SetParams(params);
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    IslandMgr& island = (*instance)->m_IslandMgr;
    IslandMgr::ApplyTourData();
    PacketQueue& queue = (*instance)->m_PacketQueue;
    queue.BeginPacket();
    queue.EndPacket(PACKET_TOUR_DATA_ACK, PLAYER_NO_HOST);
    if (GetNetgameType() == TYPE_RANDOM_MATCH) {
        island.m_State = 85;
    }
}

// 0x0018666C (name is ours)
void OnTourArrive(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_IslandMgr.unk_0x147 = true;
}

// 0x00187DEC (name is ours)
void OnTourDataAck(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_IslandMgr.m_Confirms[1].Add(sender);
}

// 0x00187FEC (name is ours)
void OnDepartForIsland(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_IslandMgr.m_State = 2;
}

// 0x001875C4 (name is ours)
void OnIslandArrive(PlayerNo, const void*, u32, u32, u8)
{
    stage::GetTransitionMgr()->Transition(stage::NAME_SEA_DEPARTURE, 0, 0, 1, 1);
    NetGameMgr::s_pInstance->m_IslandMgr.m_State = 1;
}

// 0x0018760C (name is ours)
void OnSeaDepartureDone(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_IslandMgr.m_Confirms[2].Add(sender);
}

// 0x00187E48 (name is ours)
void OnSeaReturnDone(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_IslandMgr.m_Confirms[2].Add(sender);
}

// 0x001880BC (name is ours)
void OnRetireFromIsland(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_IslandMgr.m_State = 6;
}

// 0x00188124 (name is ours)
void OnTripRequest(PlayerNo sender, const void* data, u32, u32, u8)
{
    // the tour (bits 0-7) and the choice (bits 8-15; IslandMgr::ChooseTour / ChooseLeaveIsland)
    const u16 value = *static_cast<const u16*>(data);
    IslandMgr& island = NetGameMgr::s_pInstance->m_IslandMgr;
    island.m_TourName = value;
    island.m_ChosenTrip = static_cast<IslandMgr::TourDeskSelection>(value >> 8);
    island.m_State = 8;
    island.m_TripRequestPlayer = sender;
}

// 0x00187A94 (name is ours)
void OnTripSelected(PlayerNo, const void* data, u32, u32, u8)
{
    // the choice (bits 0-7) and the player that asked for it (bits 8-15)
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    const u16 value = *static_cast<const u16*>(data);
    IslandMgr& island = mgr->m_IslandMgr;
    island.m_ChosenTrip = static_cast<IslandMgr::TourDeskSelection>(value);
    island.m_State = 9;
    island.m_TripRequestPlayer = static_cast<PlayerNo>(value >> 8);
}

// 0x00188170 (name is ours)
void OnTripGuestReady(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_IslandMgr.m_Confirms[3].Add(sender);
}

// 0x00188108 (name is ours)
void OnTripGuestNotReady(PlayerNo sender, const void*, u32, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_IslandMgr.m_Confirms[3].Remove(sender);
}

// 0x001882F0 (name is ours)
void OnTripCancelRequest(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr::s_pInstance->m_IslandMgr.m_State = 12;
}

// 0x00188028 (name is ours)
void OnTripCancel(PlayerNo, const void*, u32, u32, u8)
{
    NetGameMgr* const* instance = &NetGameMgr::s_pInstance;
    IslandMgr& island = (*instance)->m_IslandMgr;
    if (demo::CheckOrder(demo::NETGAME_LOCK)) {
        demo::RevokeNetgameLockOrder();
    }
    island.m_ChosenTrip = IslandMgr::TOUR_DESK_SELECTION_NONE;
    island.m_TripRequestPlayer = PLAYER_NO_INVALID;
    island.m_State = 0;
    PacketQueue& queue = (*instance)->m_PacketQueue;
    queue.BeginPacket();
    queue.EndPacket(PACKET_TRIP_CANCEL_ACK, PLAYER_NO_HOST);
}

// 0x00188340 (name is ours)
void OnTripCancelAck(PlayerNo sender, const void*, u32, u32, u8)
{
    IslandMgr& island = NetGameMgr::s_pInstance->m_IslandMgr;
    island.m_Confirms[4].Add(sender);
    island.m_Confirms[3].Remove(sender);
}

// 0x00186C84 (name is ours)
void OnSessionClosedForIsland(PlayerNo sender, const void* data, u32, u32, u8)
{
    u8 isClosed = 0;
    isClosed = *static_cast<const u8*>(data);
    // the host passes it on to all guests
    if (sender != PLAYER_NO_HOST) {
        EnqueuePacket(PACKET_SESSION_CLOSED_FOR_ISLAND, PLAYER_NO_TARGET_ALL, &isClosed, sizeof(isClosed));
    }
    NetGameMgr::s_pInstance->m_IsSessionClosedForIsland = isClosed;
}

// 0x00187E08 (name is ours)
void OnTripLeaveIsland(PlayerNo, const void*, u32, u32, u8)
{
    IslandMgr& island = NetGameMgr::s_pInstance->m_IslandMgr;
    island.m_ChosenTrip = IslandMgr::TOUR_DESK_SELECTION_NONE;
    island.m_State = 0;
}

// the blocks of the entry data

// 0x001849A4 (name is ours)
bool EntryBuildSection0(void*, u32, const void*, u32)
{
    return false;
}

// 0x00185CB8 (name is ours)
bool EntryBuildSection1(void*, u32, const void*, u32)
{
    return true;
}

// 0x00185CB4 (name is ours)
void EntryApplySection0(const void*, const void*, u32)
{
    // empty (in the original too)
}

// 0x00186AD0 (name is ours)
void EntryApplySection1(const void*, const void*, u32)
{
    // empty (in the original too)
}

// 0x00186228 (name is ours)
void EntryBuildFlag(void*, u32, u32)
{
    // empty (in the original too)
}

// 0x00186EA4 (name is ours)
void EntryApplyFlag(u32, void*, u32)
{
    // empty (in the original too)
}

// 0x00184374 (name is ours)
void EntrySaveUnknown(void*, u32, u32)
{
    // empty (in the original too)
}

// 0x00185000 (name is ours)
void EntrySaveNpcShareInfo(void* data, u32 no, u32 size)
{
    NpcNetShareInfo* info = NpcNetShareInfo::s_pInstance;
    if (info != NULL && size == NpcNetShareInfo::SHARED_SIZE) {
        if (no < NpcNetShareInfo::PLAYER_NUM) {
            info->weedPullerPids[no] = INVALID_PLAYER_ID;
        }
        nnnstdMemCpy(data, info, NpcNetShareInfo::SHARED_SIZE);
    }
    u8 values[24];
    Func342FA8(values);
    Func7D22A4(PLAYER_NO_TARGET_ALL, values);
}

// 0x00185C00 (name is ours)
void EntrySaveUnknownA83000(void* data, u32, u32 size)
{
    if (size == sizeof(g_UnknownA83000)) {
        std::memcpy(data, &g_UnknownA83000, sizeof(g_UnknownA83000));
    }
}

// 0x001852B4 (name is ours)
void EntryLoadUnknown(u32, void*, u32)
{
    // empty (in the original too)
}

// 0x0018619C (name is ours)
void EntryLoadNpcShareInfo(u32, void* data, u32 size)
{
    NpcNetShareInfo* info = NpcNetShareInfo::s_pInstance;
    if (info != NULL && size == NpcNetShareInfo::SHARED_SIZE) {
        nnnstdMemCpy(info, data, NpcNetShareInfo::SHARED_SIZE);
    }
}

// 0x00186A50 (name is ours)
void EntryLoadUnknownA83000(u32, void* data, u32 size)
{
    if (size == sizeof(g_UnknownA83000)) {
        std::memcpy(&g_UnknownA83000, data, sizeof(g_UnknownA83000));
    }
}

// the system packets of the network game itself
// the stage entries of the other players (JoinMgr::MakeStageEntry); the own player keeps its current stage
inline void ApplyStageEntries(NetGameMgr* mgr, PlayerNo myNo, const u8*& p, u32& rest)
{
    StageMgr& stages = mgr->m_StageMgr;
    for (s32 i = 0; i < PLAYER_NO_MAX; i++) {
        const PlayerNo no = static_cast<PlayerNo>(i);
        if (no == myNo) {
            stages.SetStage(no, static_cast<stage::Name>(stage::GetCurrent()));
            stages.UpdateStageControl(no, true);
        } else {
            u16 entry = 0;
            std::memcpy(&entry, p, sizeof(entry));
            const bool control = (entry & JoinMgr::STAGE_ENTRY_CONTROL) >> JoinMgr::STAGE_ENTRY_CONTROL_SHIFT;
            stages.SetStage(no, static_cast<stage::Name>(entry & JoinMgr::STAGE_ENTRY_STAGE_MASK));
            stages.UpdateStageControl(no, control);
            p += sizeof(entry);
            rest -= sizeof(entry);
        }
    }
}

// 0x00181410 (name is ours)
void OnSystemUnknown0(PlayerNo, const void*, u32)
{
    // empty (in the original too)
}

// 0x00187E94 (name is ours)
void OnSystemPlayersFull(PlayerNo sender, const void* data, u32 size)
{
    if (sender != PLAYER_NO_HOST || data == NULL || size == 0) {
        return;
    }
    u32 stations[8];
    std::memcpy(stations, data, sizeof(stations));
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    u32 newNum = 0;
    if (!mgr->m_AvatarMgr.SetStations(&newNum, stations)) {
        return;
    }
    mgr->m_CriticalSection.lock();
    if (newNum != 0) {
        mgr->AssignPlayer(mgr->m_IslandMgr.m_IsRejoining);
        mgr->m_Bits[5].Add(sender);
        mgr->m_ExistingPlayers.Add(sender);
    } else if (mgr->m_Bits[5].IsSet(sender)) {
        mgr->m_ExistingPlayers.Add(sender);
    }
    mgr->m_CriticalSection.unlock();
}

// 0x00188200 (name is ours)
void OnSystemPlayers(PlayerNo sender, const void* data, u32 size)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    if (mgr->GetMyPlayerNo() != PLAYER_NO_HOST || sender >= PLAYER_NO_MAX || data == NULL || size == 0) {
        return;
    }
    u32 stations[8];
    std::memcpy(stations, data, sizeof(stations));
    mgr->m_CriticalSection.lock();
    if (mgr->m_AvatarMgr.HasSameStations(stations)) {
        mgr->m_Entry.Remove(sender);
    }
    mgr->m_CriticalSection.unlock();
}

// 0x00185CC0 (name is ours)
void OnSystemPlayerAdded(PlayerNo sender, const void*, u32 size)
{
    if (sender >= PLAYER_NO_MAX || size != 0) {
        return;
    }
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_CriticalSection.lock();
    if (mgr->m_Bits[5].IsSet(sender)) {
        mgr->m_CriticalSection.unlock();
        return;
    }
    mgr->m_Bits[5].Add(sender);
    mgr->m_Bits[6].Add(sender);
    mgr->m_CriticalSection.unlock();
}

// 0x001876CC (name is ours)
void OnSystemPlayerRemoved(PlayerNo sender, const void*, u32 size)
{
    if (sender >= PLAYER_NO_MAX || size != 0) {
        return;
    }
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_CriticalSection.lock();
    mgr->m_Bits[4].Remove(sender);
    mgr->m_CriticalSection.unlock();
}

// 0x001877FC (name is ours)
void OnSystemEntryAck(PlayerNo, const void*, u32)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_JoinMgr.m_IsEntryAcked = true;
}

// 0x00186EA8 (name is ours)
void OnSystemTownData(PlayerNo sender, const void* data, u32 size)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    const PlayerNo no = sender;
    const PlayerNo myNo = mgr->m_MyPlayerNo;
    const u8* p = static_cast<const u8*>(data);
    PlayerSetSaveNo(sender, static_cast<u8>(sender + 3), NULL);
    SvPlayer* player = SvGetPlayer(SvGetPlayerSaveNo(no));
    if (player != NULL && size >= JoinMgr::PLAYER_DATA_SIZE) {
        std::memcpy(player, p, JoinMgr::PLAYER_DATA_SIZE);
        player->FinishSend();
        p += JoinMgr::PLAYER_DATA_SIZE;
        size -= JoinMgr::PLAYER_DATA_SIZE;
        mgr->m_JoinMgr.m_IsTownDataReceived = true;
    }
    if (mgr->GetMyPlayerNo() == PLAYER_NO_HOST) {
        g_Unknown951305 = *p;
    }
    p++;
    size--;
    if (mgr->GetMyPlayerNo() == PLAYER_NO_HOST && GetNetgameType() != TYPE_RANDOM_MATCH) {
        SaveBlock* block = new (HeapInit::s_pNetGameHeap, 4) SaveBlock();
        if (block != NULL) {
            std::memcpy(block, p, sizeof(SaveBlock));
            block->Apply(no);
            delete block;
        }
    }
    NpcInfo info;
    std::memcpy(&info, p + sizeof(SaveBlock), JoinMgr::NPC_INFO_SIZE);
    LoadNpcInfo(&info, no);
    p += sizeof(SaveBlock) + JoinMgr::NPC_INFO_SIZE;
    if (size - sizeof(SaveBlock) - JoinMgr::NPC_INFO_SIZE != 0) {
        mgr->m_JoinMgr.m_Stage = static_cast<stage::Name>(*p);
    }
    if (myNo != PLAYER_NO_HOST) {
        mgr->m_Bits[2].Add(no);
    }
}

// 0x00185574 (name is ours)
void OnSystemLockRequestRandomMatch(PlayerNo sender, const void* data, u32)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    LockMgr& lock = mgr->m_LockMgr;
    const PlayerNo no = sender;
    if (*static_cast<const u8*>(data) != 0) {
        lock.SetNextCmd(no, LockMgr::CMD_RANDOM_MATCH_ENTRY);
        lock.m_ReqCmdBit.Add(no);
        NetGameMgr::s_pInstance->m_IsConnectRandomMatch = true;
    } else {
        lock.SetNextCmd(no, LockMgr::CMD_FRIEND_MATCH_ENTRY);
        lock.m_ReqCmdBit.Add(no);
    }
}

// 0x00186AF4 (name is ours)
void OnSystemLockResultRandomMatch(PlayerNo sender, const void* data, u32)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    const PlayerNo myNo = mgr->m_MyPlayerNo;
    LockMgr& lock = mgr->m_LockMgr;
    lock.m_RequestFailGateClosed = false;
    u16 result = 0;
    std::memcpy(&result, data, sizeof(result));
    if ((result & LockMgr::RESULT_SUCCESS) != 0) {
        u32 players = result & LockMgr::RESULT_PLAYERS_MASK;
        lock.m_State = LockMgr::STATE_LOCKED;
        for (s32 i = 0; i < PLAYER_NO_MAX; i++) {
            const PlayerNo no = static_cast<PlayerNo>(i);
            if ((players & 1) != 0 || no == myNo) {
                NetGameMgr::s_pInstance->m_Bits[0].Add(no);
            }
            players >>= 1;
        }
        lock.m_SuccessfulCmd = LockMgr::CMD_FRIEND_MATCH_ENTRY;
        lock.m_SourcePlayer = myNo;
        NetGameMgr::s_pInstance->m_Bits[2].Add(sender);
        return;
    }
    if ((result & LockMgr::RESULT_GATE_CLOSED) != 0) {
        lock.m_RequestFailGateClosed = true;
    }
    if ((result & LockMgr::RESULT_NOT_BEST_FRIENDS) != 0) {
        lock.m_RequestFailNotBestFriends = true;
    }
    lock.m_State = LockMgr::STATE_UNLOCKED;
}

// 0x00187ADC (name is ours)
void OnSystemClock(PlayerNo, const void* data, u32)
{
    s64 clock;
    std::memcpy(&clock, data, sizeof(clock));
    s64 sentTime = 0;
    std::memcpy(&sentTime, static_cast<const u8*>(data) + sizeof(clock), sizeof(sentTime));
    time::SetPendingOffset(clock, net::Net::s_Instance.GetSessionTime() - sentTime);
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->unk_0x132AF = true;
    mgr->m_JoinMgr.m_IsClockReceived = true;
}

// 0x00186D94 (name is ours)
void OnSystemEntryDone(PlayerNo sender, const void*, u32)
{
    NetGameMgr::s_pInstance->m_Mgr8.SetData(sender, 1);
}

// 0x00186DB4 (name is ours)
void OnSystemPlayerData(PlayerNo sender, const void* data, u32)
{
    const PlayerNo no = sender;
    const u8* p = static_cast<const u8*>(data);
    PlayerSetSaveNo(sender, static_cast<u8>(sender + 3), NULL);
    SvPlayer* player = SvGetNetPlayer(no);
    if (player != NULL) {
        std::memcpy(player, p, JoinMgr::PLAYER_DATA_SIZE);
        player->FinishSend();
        p += JoinMgr::PLAYER_DATA_SIZE;
    }
    NpcInfo info;
    std::memcpy(&info, p, JoinMgr::NPC_INFO_SIZE);
    LoadNpcInfo(&info, no);
    NetGameMgr::s_pInstance->m_JoinMgr.SetPlayerFlag(no, true);
}

// 0x001870C0 (name is ours)
void OnSystemSaveData(PlayerNo, const void* data, u32 size)
{
    u32 offset = *static_cast<const u32*>(data);
    const u8* p = static_cast<const u8*>(data) + sizeof(offset);
    u32 rest = size - sizeof(offset);
    const PlayerNo myNo = NetGameMgr::s_pInstance->m_MyPlayerNo;
    if (offset < s_SaveHeaderSize) {
        PlayerSetSaveNo(PLAYER_NO_HOST, p[0], NULL);
        g_Unknown951304 = p[1];
        p += 2;
        rest -= 2;
        NpcInfo info;
        std::memcpy(&info, p, JoinMgr::NPC_INFO_SIZE);
        LoadNpcInfo(&info, PLAYER_NO_HOST);
        p += JoinMgr::NPC_INFO_SIZE;
        rest -= JoinMgr::NPC_INFO_SIZE;
        NetGameMgr* mgr = NetGameMgr::s_pInstance;
        if (mgr->m_EntryData.m_pBuffer != NULL) {
            std::memcpy(mgr->m_EntryData.m_pBuffer, p, NetGameMgr::EntryData::s_BufferSize);
            p += NetGameMgr::EntryData::s_BufferSize;
            rest -= NetGameMgr::EntryData::s_BufferSize;
        }
        if (NetGameMgr::s_pInstance->m_PacketQueue.m_pReceiveStateBuffer != NULL) {
            std::memcpy(NetGameMgr::s_pInstance->m_PacketQueue.m_pReceiveStateBuffer, p, PacketQueue::s_StateBufferSize);
            NetGameMgr::s_pInstance->m_PacketQueue.ClearStateRequests();
            p += PacketQueue::s_StateBufferSize;
            rest -= PacketQueue::s_StateBufferSize;
        }
        ApplyStageEntries(NetGameMgr::s_pInstance, myNo, p, rest);
    }
    if (offset >= s_SaveHeaderSize) {
        offset -= s_SaveHeaderSize;
    }
    SvGardenData* garden = GetGardenData();
    std::memcpy(reinterpret_cast<u8*>(garden) + offset, p, rest);
    if (offset + rest < JoinMgr::SAVE_DATA_SIZE) {
        return;
    }
    FinishSendGarden(garden);
    NetGameMgr::s_pInstance->m_JoinMgr.SetPlayerFlag(PLAYER_NO_HOST, true);
    NetGameMgr::s_pInstance->m_JoinMgr.m_IsHostDataReceived = true;
    SetNetGameType(TYPE_FRIEND_MATCH);
}

// 0x00182518 (name is ours)
void OnSystemEntryStart(PlayerNo, const void*, u32)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_JoinMgr.m_IsEntryStarted = true;
}

// 0x00187BE4 (name is ours)
void OnSystemRandomMatchData(PlayerNo, const void* data, u32)
{
    const u8* p = static_cast<const u8*>(data);
    const u32 saveNo = *p++;
    u32 rest = 0;
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    const PlayerNo myNo = mgr->m_MyPlayerNo;
    if (mgr->m_EntryData.m_pBuffer != NULL) {
        std::memcpy(mgr->m_EntryData.m_pBuffer, p, NetGameMgr::EntryData::s_BufferSize);
        p += NetGameMgr::EntryData::s_BufferSize;
    }
    if (NetGameMgr::s_pInstance->m_PacketQueue.m_pReceiveStateBuffer != NULL) {
        std::memcpy(NetGameMgr::s_pInstance->m_PacketQueue.m_pReceiveStateBuffer, p, PacketQueue::s_StateBufferSize);
        NetGameMgr::s_pInstance->m_PacketQueue.ClearStateRequests();
        p += PacketQueue::s_StateBufferSize;
    }
    ApplyStageEntries(NetGameMgr::s_pInstance, myNo, p, rest);
    if (g_pUnknown954238 != NULL) {
        g_pUnknown954238->items = *reinterpret_cast<const Unknown954238::Items*>(p);
        p += sizeof(Unknown954238::Items);
    }
    PlayerSetSaveNo(PLAYER_NO_HOST, saveNo, reinterpret_cast<const SvPlayer*>(p));
    p += JoinMgr::PLAYER_DATA_SIZE;
    SvPlayer* player = SvGetNetPlayer(PLAYER_NO_HOST);
    if (player != NULL) {
        player->FinishSend();
    }
    SetIslandMap(p);
    p += JoinMgr::ISLAND_MAP_SIZE;
    NpcInfo info;
    std::memcpy(&info, p, JoinMgr::NPC_INFO_SIZE);
    LoadNpcInfo(&info, PLAYER_NO_HOST);
    p += JoinMgr::NPC_INFO_SIZE;
    NetGameMgr::s_pInstance->m_IslandMgr.m_Timestamp = *reinterpret_cast<const u32*>(p);
    NetGameMgr::s_pInstance->m_JoinMgr.SetPlayerFlag(PLAYER_NO_HOST, true);
}

// 0x00187720 (name is ours)
void OnSystemStages(PlayerNo, const void* data, u32)
{
    const u8* p = static_cast<const u8*>(data);
    u32 rest = 0;
    ApplyStageEntries(NetGameMgr::s_pInstance, NetGameMgr::s_pInstance->m_MyPlayerNo, p, rest);
    NetGameMgr::s_pInstance->m_JoinMgr.m_IsHostDataReceived = true;
}

// 0x00187E60 (name is ours)
void OnSystemEntryReady(PlayerNo, const void*, u32)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_JoinMgr.m_IsEntryReady = true;
}

// 0x0018818C (name is ours)
void OnSystemIslandData(PlayerNo, const void* data, u32)
{
    const u8* p = static_cast<const u8*>(data);
    if (g_pUnknown954238 != NULL) {
        g_pUnknown954238->items = *reinterpret_cast<const Unknown954238::Items*>(p);
        p += sizeof(Unknown954238::Items);
    }
    SetIslandMap(p);
    PacketQueue& queue = NetGameMgr::s_pInstance->m_PacketQueue;
    queue.BeginPacket();
    queue.EndPacket(PACKET_TOUR_GUEST_READY, PLAYER_NO_HOST);
}


// 0x00185D48 (name is ours)
void OnSystemLeaverConfirmed(PlayerNo, const void*, u32)
{
    NetGameMgr::s_pInstance->m_LeaveMgr.unk_0x253E = true;
}

// 0x0018622C (name is ours)
void OnSystemLeaveExchange(PlayerNo, const void*, u32)
{
    NetGameMgr::s_pInstance->m_LeaveMgr.unk_0x253D = true;
}

// 0x00187980 (name is ours)
void OnSystemLeaverConfirmedRandomMatch(PlayerNo, const void*, u32)
{
    NetGameMgr::s_pInstance->m_IslandMgr.unk_0x142 = true;
}

// 0x00186AD4 (name is ours)
void OnSystemTourDataRequest(PlayerNo, const void*, u32)
{
    NetGameMgr::s_pInstance->m_IslandMgr.unk_0x141 = true;
}

// 0x0018800C (name is ours)
void OnSystemLeaveConfirmHostLeaving(PlayerNo sender, const void*, u32)
{
    NetGameMgr::s_pInstance->m_IslandMgr.m_Confirms[6].Add(sender);
}

// 0x001865FC (name is ours)
void OnSystemSaveReady(PlayerNo sender, const void*, u32)
{
    NetGameMgr::s_pInstance->m_SaveDemoMgr.m_Confirm.Add(sender);
}

// 0x00186D7C (name is ours)
void OnSystemSaveDone(PlayerNo, const void*, u32)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    mgr->m_SaveDemoMgr.m_IsDone = true;
}

// 0x001850F8 (name is ours)
void OnSystemSaveBlock(PlayerNo, const void* data, u32)
{
    std::memcpy(&NetGameMgr::s_pInstance->m_SaveBlock, data, sizeof(SaveBlock));
    NetGameMgr::s_pInstance->unk_0x132B2 = true;
}

// 0x00187BC0 (name is ours)
void OnSystemLeaveDone(PlayerNo sender, const void*, u32)
{
    if (sender < PLAYER_NO_MAX) {
        NetGameMgr::s_pInstance->m_LeaveMgr.m_HostConfirm.Add(sender);
    }
}
} // namespace packet
} // namespace netgame

// the game packets of the other systems

namespace netgame {
namespace packet {
namespace {
// the bits of the second id of network packet 109
const u16 PACKET_FLAG_SWAP = 0x8000;
const u16 PACKET_FLAG_RESET = 0x4000;
// (inline) the players of a stage show what they have caught there (BsShowMgr) and share the fish of BsFishFieldMgr: the
// town, the island and a tour that is not at its result
inline bool IsCatchStage()
{
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        return true;
    }
    if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
        return true;
    }
    return stage::IsKind(stage::KIND_TOUR, stage::GetCurrent()) && !stage::IsIslandGameResult(stage::GetCurrent());
}

// (inline) the host sends a received packet on to the other players (not to itself and the sender)
inline void ForwardToGuests(PacketId id, u32 sender, const void* data, u32 size)
{
    if (NetGameMgr::s_pInstance->GetMyPlayerNo() != PLAYER_NO_HOST) {
        return;
    }
    for (u32 i = 0; i < PLAYER_NO_MAX; i++) {
        const PlayerNo player = static_cast<PlayerNo>(i);
        if (player == PLAYER_NO_HOST || player == sender) {
            continue;
        }
        if (ExistsPlayer(player)) {
            EnqueuePacket(id, player, data, size);
        }
    }
}
} // namespace

// the player that a PlayerState packet is about (copied before AcPlayer::ReceiveState)
// 0x00A22F8C
PlayerState s_ReceivedPlayerState;

// the answers to a request for a fish of BsFishFieldMgr: one byte per player for each fish (TYPE_REQUEST_CONFIRM;
// TYPE_RELEASE_HOST on the host), a row is cleared when all players have answered
// 0x00A22F6C
FishAnswers s_FishAnswers[BsFishFieldMgr::MAX_ENTRY];
// the answers to TYPE_FINISH_RELEASE on the host (BsFishFieldMgr::OwnershipPacket::Type; -1: none yet)
// 0x0095461E
s8 s_FishReleaseResults[BsFishFieldMgr::MAX_ENTRY][PLAYER_NO_MAX] = {
    {-1, -1, -1, -1}, {-1, -1, -1, -1}, {-1, -1, -1, -1}, {-1, -1, -1, -1},
    {-1, -1, -1, -1}, {-1, -1, -1, -1}, {-1, -1, -1, -1}, {-1, -1, -1, -1},
};

// 0x001BB258 (name is ours)
void ResetFishOwnership()
{
    std::memset(s_FishAnswers, 0, sizeof(s_FishAnswers));
    std::memset(s_FishReleaseResults, -1, sizeof(s_FishReleaseResults));
}

// 0x00178564 (name is ours)
void RequestFishReleaseFinish(BsFishFieldMgr::OwnershipPacket* packet)
{
    s8 (*results)[PLAYER_NO_MAX] = s_FishReleaseResults;
    if (IsCatchStage()) {
        BsFishFieldMgr* mgr = BsFishFieldMgr::s_pInstance;
        if (mgr != NULL && IsStageControl()) {
            mgr->FinishRelease(packet->index, packet->player);
            return;
        }
        results[packet->index][GetMyPlayerNo()] = BsFishFieldMgr::OwnershipPacket::TYPE_NOT_STAGE_CONTROL;
    } else {
        results[packet->index][GetMyPlayerNo()] = BsFishFieldMgr::OwnershipPacket::TYPE_NOT_IN_STAGE;
    }
    packet->type = BsFishFieldMgr::OwnershipPacket::TYPE_FINISH_RELEASE;
    EnqueuePacket(PACKET_FISH_OWNERSHIP, PLAYER_NO_TARGET_ALL, packet, sizeof(*packet));
}

// 0x00185EF8 (name is ours)
void OnPlayerState0(PlayerNo sender, const void* data, u32, u32, u8 stage)
{
    std::memcpy(&s_ReceivedPlayerState, data, sizeof(PlayerState));
    AcPlayer::ReceiveState(sender, stage, &s_ReceivedPlayerState);
}

// 0x00185F28 (name is ours)
void OnPlayerState1(PlayerNo sender, const void* data, u32, u32, u8 stage)
{
    std::memcpy(&s_ReceivedPlayerState, data, sizeof(PlayerState));
    AcPlayer::ReceiveState(sender, stage, &s_ReceivedPlayerState);
}

// 0x00185F58 (name is ours)
void OnPlayerState2(PlayerNo sender, const void* data, u32, u32, u8 stage)
{
    std::memcpy(&s_ReceivedPlayerState, data, sizeof(PlayerState));
    AcPlayer::ReceiveState(sender, stage, &s_ReceivedPlayerState);
}

// 0x00185F88 (name is ours)
void OnPlayerState3(PlayerNo sender, const void* data, u32, u32, u8 stage)
{
    std::memcpy(&s_ReceivedPlayerState, data, sizeof(PlayerState));
    AcPlayer::ReceiveState(sender, stage, &s_ReceivedPlayerState);
}

// 0x00182530 (name is ours)
void OnDemo(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage)
{
    demo::ProcessPacket(sender, static_cast<const u8*>(data), size, target, stage);
}

// 0x001832D8 (name is ours)
void OnFgobj(PlayerNo, const void* data, u32, u32, u8)
{
    fgobj::Packet packet;
    nnnstdMemCpy(&packet, data, sizeof(packet));
    packet.Process();
}

// 0x00185E4C (name is ours)
void OnShowInsect(PlayerNo sender, const void* data, u32, u32, u8)
{
    if (BsShowMgr::s_pInstance != NULL && BsInsectFieldMgr::s_pInstance != NULL) {
        BsShowMgr::s_pInstance->OnInsectPacket(sender, static_cast<const BsShowMgr::InsectPacket*>(data));
        return;
    }
    // (no insects here: a request is answered at once)
    BsShowMgr::InsectPacket packet;
    *reinterpret_cast<u16*>(&packet) = *static_cast<const u16*>(data);
    if (packet.step == BsShowMgr::InsectPacket::STEP_REQUEST) {
        packet.step = BsShowMgr::InsectPacket::STEP_REQUEST_LOCAL;
        EnqueuePacket(PACKET_SHOW_INSECT, sender, &packet, sizeof(packet));
    }
}

// 0x001855E8 (name is ours)
void OnFishOwnership(PlayerNo sender, const void* data, u32, u32, u8)
{
    BsFishFieldMgr::OwnershipPacket packet;
    *reinterpret_cast<u16*>(&packet) = *static_cast<const u16*>(data);
    BsFishFieldMgr* const* mgr = &BsFishFieldMgr::s_pInstance;
    FishAnswers* answers = s_FishAnswers;
    switch (packet.type) {
    case BsFishFieldMgr::OwnershipPacket::TYPE_REQUEST:
        if (GetMyPlayerNo() != packet.player) {
            // (the others confirm it to the player)
            packet.type = BsFishFieldMgr::OwnershipPacket::TYPE_REQUEST_CONFIRM;
            EnqueuePacket(PACKET_FISH_OWNERSHIP, static_cast<PlayerNo>(packet.player), &packet, sizeof(packet));
            if (*mgr != NULL) {
                BsFishFieldMgr::NetFishState* state = (*mgr)->GetNetState(packet.index);
                if (state != NULL) {
                    (*mgr)->GetSharedNetState(state, packet.index);
                }
            }
        } else if (*mgr != NULL) {
            BsFishFieldMgr::NetFishState* state = (*mgr)->GetNetState(packet.index);
            if (state != NULL) {
                answers[packet.index].players[GetMyPlayerNo()] = true;
                (*mgr)->GetSharedNetState(state, packet.index);
            }
        }
        break;
    case BsFishFieldMgr::OwnershipPacket::TYPE_REQUEST_CONFIRM: {
        answers[packet.index].players[sender] = true;
        for (u32 i = 0; i < PLAYER_NO_MAX; i++) {
            if (GetMyPlayerNo() == i) {
                continue;
            }
            if (ExistsPlayer(static_cast<PlayerNo>(i)) && !answers[packet.index].players[i]) {
                return;
            }
        }
        if (answers[packet.index].players[GetMyPlayerNo()] && *mgr != NULL) {
            (*mgr)->TakeOwnershipOfNetState(packet.index);
        } else {
            // (the fish is not wanted any more: it goes back)
            packet.type = BsFishFieldMgr::OwnershipPacket::TYPE_RELEASE;
            EnqueuePacket(PACKET_FISH_OWNERSHIP, PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
            if (GetMyPlayerNo() != PLAYER_NO_HOST) {
                packet.type = BsFishFieldMgr::OwnershipPacket::TYPE_RELEASE_HOST;
                EnqueuePacket(PACKET_FISH_OWNERSHIP, PLAYER_NO_HOST, &packet, sizeof(packet));
            }
        }
        answers[packet.index].all = 0;
        break;
    }
    case BsFishFieldMgr::OwnershipPacket::TYPE_RELEASE:
        if (GetMyPlayerNo() != PLAYER_NO_HOST) {
            packet.type = BsFishFieldMgr::OwnershipPacket::TYPE_RELEASE_HOST;
            EnqueuePacket(PACKET_FISH_OWNERSHIP, PLAYER_NO_HOST, &packet, sizeof(packet));
        }
        if (*mgr != NULL) {
            BsFishFieldMgr::NetFishState* state = (*mgr)->GetNetState(packet.index);
            if (state != NULL) {
                (*mgr)->GetSharedNetState(state, packet.index);
            }
        }
        break;
    case BsFishFieldMgr::OwnershipPacket::TYPE_RELEASE_HOST:
        answers[packet.index].players[sender] = true;
        for (u32 i = 1; i < PLAYER_NO_MAX; i++) {
            if (ExistsPlayer(static_cast<PlayerNo>(i)) && !answers[packet.index].players[i]) {
                return;
            }
        }
        answers[packet.index].all = 0;
        RequestFishReleaseFinish(&packet);
        break;
    case BsFishFieldMgr::OwnershipPacket::TYPE_FINISH_RELEASE:
        if (!IsCatchStage()) {
            packet.type = BsFishFieldMgr::OwnershipPacket::TYPE_NOT_IN_STAGE;
            EnqueuePacket(PACKET_FISH_OWNERSHIP, PLAYER_NO_HOST, &packet, sizeof(packet));
        } else if (*mgr != NULL && IsStageControl()) {
            (*mgr)->FinishRelease(packet.index, packet.player);
            packet.type = BsFishFieldMgr::OwnershipPacket::TYPE_RELEASE_FINISHED;
            EnqueuePacket(PACKET_FISH_OWNERSHIP, PLAYER_NO_HOST, &packet, sizeof(packet));
        } else {
            packet.type = BsFishFieldMgr::OwnershipPacket::TYPE_NOT_STAGE_CONTROL;
            EnqueuePacket(PACKET_FISH_OWNERSHIP, PLAYER_NO_HOST, &packet, sizeof(packet));
        }
        break;
    case BsFishFieldMgr::OwnershipPacket::TYPE_RELEASE_FINISHED:
    case BsFishFieldMgr::OwnershipPacket::TYPE_NOT_STAGE_CONTROL:
    case BsFishFieldMgr::OwnershipPacket::TYPE_NOT_IN_STAGE: {
        s8 (*results)[PLAYER_NO_MAX] = s_FishReleaseResults;
        results[packet.index][sender] = packet.type;
        s32 finished = 0;
        s32 notInStage = 0;
        s32 players = PLAYER_NO_MAX;
        for (u32 i = 0; i < PLAYER_NO_MAX; i++) {
            if (!ExistsPlayer(static_cast<PlayerNo>(i))) {
                players--;
                continue;
            }
            const s8 result = results[packet.index][i];
            if (result == -1) {
                return;
            }
            if (result == BsFishFieldMgr::OwnershipPacket::TYPE_RELEASE_FINISHED) {
                finished++;
            } else if (result == BsFishFieldMgr::OwnershipPacket::TYPE_NOT_IN_STAGE) {
                notInStage++;
            }
        }
        std::memset(results[packet.index], -1, sizeof(results[packet.index]));
        // (no stage control has done it yet while players are in a stage of the fish: asked again)
        if (finished == 0 && notInStage != players) {
            RequestFishReleaseFinish(&packet);
        }
        break;
    }
    default:
        break;
    }
}

// 0x00184A50 (name is ours)
void OnShow(PlayerNo sender, const void* data, u32, u32, u8)
{
    if (BsShowMgr::s_pInstance == NULL || !IsCatchStage()) {
        return;
    }
    BsShowMgr::ShowPacket packet;
    u8* bytes = reinterpret_cast<u8*>(&packet);
    bytes[0] = 0;
    bytes[1] = 0;
    bytes[2] = 0;
    bytes[3] = 0;
    packet = *static_cast<const BsShowMgr::ShowPacket*>(data);
    switch (packet.cmd) {
    case 0:
        BsShowMgr::Hide(sender);
        break;
    case 1:
        BsShowMgr::InitializeFromPacket(sender, packet);
        break;
    }
}

// 0x00185AD0 (name is ours)
void OnCockroachGone(PlayerNo sender, const void* data, u32, u32, u8 stage)
{
    const u8 index = *static_cast<const u8*>(data);
    BsCockroachMgr* mgr = BsCockroachMgr::s_pInstance;
    if (mgr != NULL && stage::GetCurrent() == stage) {
        AcCockroach* cockroach = mgr->m_Cockroaches[index].pCockroach;
        if (cockroach != NULL) {
            Func14FD68(cockroach);
        }
    }
    u32 total = 0;
    BsCockroachMgr::RemoveCockroach(&total, sender, stage, index);
}

// 0x00186614 (name is ours)
void OnPikoHanTime(PlayerNo, const void* data, u32, u32, u8)
{
    const u32 word = *static_cast<const u32*>(data);
    const u8 bytes0 = word;
    const u32 time = (bytes0 >> 2) + (((word >> 8) & 0xFF) << 6) + (((word >> 16) & 0xFF) << 14) + ((word >> 24) << 22);
    if (BsPikoHanObjMgr::s_pInstance != NULL) {
        BsPikoHanObjMgr::s_pInstance->ReceiveTime(bytes0 & 3, time);
    }
}

// 0x00185B64 (name is ours)
void OnNpcNet(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage)
{
    NpcNetPacketMgr::OnPacket(sender, static_cast<const NpcNetPacketMgr::Packet*>(data), size, target, stage);
}

// 0x00186058 (name is ours)
void OnUnknown65(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage)
{
    ReceiveNpcSubPacket(sender, static_cast<const u8*>(data), size, target, stage);
}

// 0x0018333C (name is ours)
void OnShopItemBought(PlayerNo, const void* data, u32, u32, u8)
{
    ShopItemBoughtPacket packet;
    std::memcpy(&packet, data, sizeof(packet));
    ApplyShopItemBought(packet.stage, packet.index, packet.x, packet.z, packet.bells, &packet.item, packet.saveNo, false);
}

// 0x001849AC (name is ours)
void OnTourScore(PlayerNo, const void* data, u32, u32, u8)
{
    const TourResult::ScorePacket* packet = static_cast<const TourResult::ScorePacket*>(data);
    TourResult::s_pInstance->ChangeScore(static_cast<PlayerNo>(packet->player), packet->score, packet->item);
}

// 0x00184300 (name is ours)
void OnTourFinished(PlayerNo, const void* data, u32, u32, u8)
{
    const s32 value = *static_cast<const s32*>(data);
    TourResult::s_pInstance->m_FinishTime = value <= 0 ? 1 : value + 1;
}

// 0x0018624C (name is ours)
void OnTourHutMarked(PlayerNo, const void*, u32, u32, u8 stage)
{
    TourResult* result = TourResult::s_pInstance;
    if (TourData::s_pInstance != NULL && GetTourType(TourData::s_pInstance->m_Tour) == isfactory::TOUR_TYPE_FOSSIL_DIG) {
        const s32 hut = (static_cast<s32>(stage) - stage::NAME_ISLAND_HUT_0) / 2;
        result->m_HutsMarked[hut] = true;
        result->m_HutsScored[hut] = true;
    }
}

// 0x0018520C (name is ours)
void OnTrample(PlayerNo, const void* data, u32, u32, u8)
{
    fgobj::TramplePacket packet;
    nnnstdMemCpy(&packet, data, sizeof(packet));
    packet.Process();
}

// 0x00186024 (name is ours)
void OnBytePair(PlayerNo, const void* data, u32, u32, u8)
{
    fgobj::BytePairPacket packet;
    nnnstdMemCpy(&packet, data, sizeof(packet));
    packet.Process();
}

// 0x00185DDC (name is ours)
void OnWater(PlayerNo, const void* data, u32, u32, u8)
{
    fgobj::WaterPacket packet;
    nnnstdMemCpy(&packet, data, sizeof(packet));
    packet.Process();
}

// 0x00185BB8 (name is ours)
void OnItemOnFtr(PlayerNo, const void* data, u32, u32, u8 stage)
{
    ftr::ItemOnFtrPacket packet;
    std::memcpy(&packet, data, sizeof(packet));
    ftr::ReceiveItemOnFtr(static_cast<stage::Name>(stage), &packet);
}

// 0x00183314 (name is ours)
void OnFtrPlace(PlayerNo, const void* data, u32, u32, u8 stage)
{
    ftr::FtrPlacePacket packet;
    std::memcpy(&packet, data, sizeof(packet));
    ftr::ReceiveFtrPlace(static_cast<stage::Name>(stage), &packet);
}

// 0x00184324 (name is ours)
void OnFtrRemove(PlayerNo, const void* data, u32, u32, u8 stage)
{
    ftr::FtrRemovePacket packet;
    std::memcpy(&packet, data, sizeof(packet));
    ftr::ReceiveFtrRemove(static_cast<stage::Name>(stage), &packet);
}

// 0x0018527C (name is ours)
void OnFtrMusicState(PlayerNo, const void* data, u32, u32, u8)
{
    const ftr::FtrMusicStatePacket packet = *static_cast<const ftr::FtrMusicStatePacket*>(data);
    ftr::ReceiveFtrMusicState(&packet);
}

// 0x00181414 (name is ours)
void OnRoomMusicStart(PlayerNo, const void* data, u32, u32, u8)
{
    const ftr::RoomMusicStartPacket packet = *static_cast<const ftr::RoomMusicStartPacket*>(data);
    ftr::ReceiveRoomMusicStart(&packet);
}

// 0x00185D68 (name is ours)
void OnRoomMusicTime(PlayerNo, const void* data, u32, u32, u8)
{
    const ftr::RoomMusicTimePacket packet = *static_cast<const ftr::RoomMusicTimePacket*>(data);
    ftr::ReceiveRoomMusicTime(&packet);
}

// 0x001842A8 (name is ours)
void OnSongStop(PlayerNo, const void* data, u32, u32, u8)
{
    const ftr::SongStopPacket packet = *static_cast<const ftr::SongStopPacket*>(data);
    ftr::ReceiveSongStop(&packet);
}

// 0x00184B88 (name is ours)
void OnRoomPlaylist(PlayerNo sender, const void* data, u32, u32, u8)
{
    const ftr::RoomPlaylistPacket packet = *static_cast<const ftr::RoomPlaylistPacket*>(data);
    ftr::ReceiveRoomPlaylist(&packet, sender);
}

// 0x00185BE0 (name is ours)
void OnRoomMusic(PlayerNo, const void* data, u32, u32, u8)
{
    const ftr::RoomMusicPacket packet = *static_cast<const ftr::RoomMusicPacket*>(data);
    ftr::ReceiveRoomMusic(&packet);
}

// 0x0018145C (name is ours)
void OnOrgelSpot(PlayerNo, const void* data, u32, u32, u8)
{
    const ftr::OrgelSpotPacket packet = *static_cast<const ftr::OrgelSpotPacket*>(data);
    ftr::ReceiveOrgelSpot(&packet);
}

// 0x00185260 (name is ours)
void OnSeatRequest(PlayerNo sender, const void* data, u32, u32, u8)
{
    const ftr::SeatRequestPacket packet = *static_cast<const ftr::SeatRequestPacket*>(data);
    ftr::ReceiveSeatRequest(&packet, sender);
}

// 0x00187978 (name is ours)
void OnSeatAllowed(PlayerNo, const void*, u32, u32, u8)
{
    ftr::SetSeatAnswer(true);
}

// 0x00184B14 (name is ours)
void OnFtrSwitchOn(PlayerNo, const void* data, u32, u32, u8)
{
    const ftr::FtrSwitchOnPacket packet = *static_cast<const ftr::FtrSwitchOnPacket*>(data);
    ftr::ReceiveFtrSwitchOn(&packet);
}

// 0x00186C14 (name is ours)
void OnRoomWallpaper(PlayerNo, const void* data, u32, u32, u8 stage)
{
    RoomCovering covering;
    std::memcpy(&covering, data, sizeof(covering));
    SvRoom* room = Func6FA758(stage);
    if (room != NULL) {
        room->SetWallpaper(covering.item);
        room->SetWallpaperParam(covering.param);
    }
}

// 0x0018606C (name is ours)
void OnRoomFlooring(PlayerNo, const void* data, u32, u32, u8 stage)
{
    RoomCovering covering;
    std::memcpy(&covering, data, sizeof(covering));
    SvRoom* room = Func6FA758(stage);
    if (room != NULL) {
        room->SetFlooring(covering.item);
        room->SetFlooringParam(covering.param);
    }
}

// 0x00185B30 (name is ours)
void OnUnknown122(PlayerNo, const void* data, u32, u32, u8 stage)
{
    SvFgName item;
    item.SetWord(*static_cast<const u32*>(data));
    Func2856D8(&item, stage);
}

// 0x00184B34 (name is ours)
void OnUnknown123(PlayerNo, const void* data, u32, u32, u8 stage)
{
    SvFgName item;
    item.SetWord(*static_cast<const u32*>(data));
    Func28550C(&item, stage);
}

// 0x00185E18 (name is ours)
void OnUnknown124(PlayerNo, const void* data, u32, u32, u8 stage)
{
    SvFgName item;
    item.SetWord(*static_cast<const u32*>(data));
    Func285700(&item, stage);
}

// 0x00184EEC (name is ours)
void OnUnknown125(PlayerNo, const void* data, u32, u32, u8 stage)
{
    SvFgName item;
    item.SetWord(*static_cast<const u32*>(data));
    Func285534(&item, stage);
}

// 0x001845F0 (name is ours)
void OnUnknown126(PlayerNo, const void* data, u32, u32 target, u8)
{
    if (data == NULL || target != PLAYER_NO_TARGET_ALL) {
        return;
    }
    u8 bytes[2];
    bytes[0] = 0;
    bytes[1] = 0;
    *reinterpret_cast<u16*>(bytes) = *static_cast<const u16*>(data);
    NpcNetShareInfo* info = NpcNetShareInfo::s_pInstance;
    info->unk_0x64 = bytes[0];
    info->unk_0x65 = bytes[1];
}

// 0x00183E2C (name is ours)
void OnProfile(PlayerNo sender, const void* data, u32 size, u32, u8)
{
    NetGameMgr* mgr = NetGameMgr::s_pInstance;
    if (mgr == NULL) {
        return;
    }
    NetGameMgr::Mgr8B8& profiles = mgr->m_Mgr8B8;
    if (sender >= PLAYER_NO_MAX) {
        return;
    }
    NetGameMgr::Mgr8B8::Player& player = profiles.m_Players[sender];
    if ((player.flags & NetGameMgr::Mgr8B8::PLAYER_FLAG_RECEIVED) != 0 || size != NetGameMgr::Mgr8B8::PROFILE_SIZE) {
        return;
    }
    std::memcpy(profiles.m_Profiles[sender], data, size);
    script::WordCPtrSv name(GetSvPlayer(sender)->playerInfo.playerData.playerName, 9);
    static_cast<script::IWord&>(profiles.m_Names[sender]).Copy(name);
    player.flags |= NetGameMgr::Mgr8B8::PLAYER_FLAG_RECEIVED;
}

// 0x00184F3C (name is ours)
void OnUnknown128(PlayerNo, const void* data, u32, u32 target, u8)
{
    if (data == NULL || target != PLAYER_NO_TARGET_ALL) {
        return;
    }
    const u8 byte = *static_cast<const u8*>(data);
    const u32 value = (byte & 0xFC) >> 2;
    const u32 index = byte & 3;
    SvSnowman* snowman = &GetGardenData()->townData.snowmen[index >= BsSnowBallMgr::SNOWMAN_NUM ? 0 : index];
    if ((snowman->topSnowBallSize & 1) == 0 || (snowman->topSnowBallSize & 4) != 0) {
        return;
    }
    snowman->bottomSnowBallSize = value;
    snowman->topSnowBallSize |= 4;
    if (BsSnowBallMgr::s_pInstance == NULL || index + BsSnowBallMgr::INDEX_SNOWMAN_0 >= BsSnowBallMgr::INDEX_NUM) {
        return;
    }
    Actor* snowBall = g_SnowBalls[index + BsSnowBallMgr::INDEX_SNOWMAN_0];
    if (snowBall == NULL) {
        return;
    }
    Func14FD60(snowBall);
    SnowBallFields* fields = reinterpret_cast<SnowBallFields*>(snowBall);
    fields->flags5AD |= 4;
    fields->unknown444 = value;
}

// 0x00184544 (name is ours)
void OnBoardMessage(PlayerNo sender, const void* data, u32 size, u32, u8)
{
    SvBulletinBoardMessage message;
    std::memcpy(&message, data, size);
    GetGardenData()->townData.bulletinBoard.Func302120(&message);
    ForwardToGuests(PACKET_BOARD_MESSAGE, sender, &message, size);
}

// 0x001849C8 (name is ours)
void OnBoardRemove(PlayerNo sender, const void* data, u32 size, u32, u8)
{
    u32 index = *static_cast<const u32*>(data);
    GetGardenData()->townData.bulletinBoard.RemoveMessage(index);
    ForwardToGuests(PACKET_BOARD_REMOVE, sender, &index, size);
}

// 0x00184EB0 (name is ours)
void OnDirectPlace(PlayerNo, const void* data, u32, u32, u8)
{
    fgobj::DirectPlacePacket packet;
    nnnstdMemCpy(&packet, data, sizeof(packet));
    packet.Place();
}
// 0x005C74B0 (name is ours)
void OnPlayerMii(PlayerNo sender, const void* data, u32, u32, u8)
{
    SvPlayer* player = SvGetNetPlayer(sender);
    if (player != NULL) {
        std::memcpy(&player->playerMii, data, sizeof(SvPlayerMii));
        Func583828(&player->playerMii);
    }
}

// (the lamps of the houses) bit 15: on, bits 8..14: the index (below 10: a counter of the room of the stage)
// 0x001E72D4 (name is ours)
void OnLamp(PlayerNo, const void* data, u32, u32, u8 stage)
{
    const u16 value = *static_cast<const u16*>(data);
    const u32 index = (value >> 8) & 0x7F;
    if (value & 0x8000) {
        if (index < 10) {
            if (stage::IsKind(stage::KIND_PLAYER_HOUSE, static_cast<stage::Name>(stage))) {
                SvRoom* room = Func6FA758(stage);
                if (room != NULL) {
                    room->TurnOnLamp(index);
                }
            }
        } else {
            env::TurnOnLamp(index, false, static_cast<stage::Name>(stage), false, index == 10);
        }
    } else if (index < 10) {
        if (stage::IsKind(stage::KIND_PLAYER_HOUSE, static_cast<stage::Name>(stage))) {
            SvRoom* room = Func6FA758(stage);
            if (room != NULL) {
                room->TurnOffLamp(index);
            }
        }
    } else {
        env::TurnOffLamp(index, false, static_cast<stage::Name>(stage), false);
    }
}

// 0x006A5CA4 (name is ours)
void OnDonation(PlayerNo, const void* data, u32, u32, u8)
{
    if (data != NULL) {
        NextPwpAccessor::Get()->Pay(*static_cast<const u32*>(data));
    }
}
namespace {
// a place of the Fishing Tourney or the Bug-Off (PACKET_FISHING_CONVENTION / PACKET_INSECT_CONVENTION, 8 bytes; names
// are ours): the time of the progress of the tourney, who has the place (a player by its save number or a villager by
// its index) with the points and the item
#pragma pack(push, 1)
struct ConventionPacket
{
    enum Flag
    {
        FLAG_ENTRY = 0x01,      // a place is entered (else only the time and FLAG_UNKNOWN_10 are taken)
        FLAG_PLAYER = 0x02,     // a player (else a villager)
        FLAG_UNKNOWN_10 = 0x10, // NpcNetShareInfo::unk_0xAB
    };
    // the save number of the player / the index of the villager: flags >> INDEX_SHIFT
    static const u32 INDEX_SHIFT = 2;

    ConventionPacket() : hour(0), minute(0), second(0), points(0), item(0) {}

    u8 hour;    // 0x0 the progress time (SvTimeSetClock)
    u8 minute;  // 0x1
    u8 second;  // 0x2
    u8 flags;   // 0x3 Flag
    u16 points; // 0x4
    u16 item;   // 0x6 SvFgName::ID
};
#pragma pack(pop)
ASSERT_SIZE(ConventionPacket, 8);

// (inline) two towns / villager references are the same
inline bool IsSameTown(const SvTownId& a, const SvTownId& b)
{
    return a.tid == b.tid && a.region == b.region && std::memcmp(a.dataTownName, b.dataTownName, 18) == 0;
}

inline bool IsSameNpc(const SvNpcRef& a, const SvNpcRef& b)
{
    return a.villagerId == b.villagerId && IsSameTown(a.townData1, b.townData1) && IsSameTown(a.townData2, b.townData2);
}
} // namespace

// 0x0018675C (name is ours)
void OnFishingConvention(PlayerNo, const void* data, u32, u32 target, u8)
{
    if (data == NULL || target != PLAYER_NO_TARGET_ALL) {
        return;
    }
    ConventionPacket packet;
    std::memcpy(&packet, data, sizeof(packet));
    SvFishingConvention& convention = GetGardenData()->townData.unk_0x1C7A8.fishingConvention;
    time::SvTimeSetClock(&convention.progressTime, packet.hour, packet.minute, packet.second);
    NpcNetShareInfo::s_pInstance->unk_0xAB = (packet.flags & ConventionPacket::FLAG_UNKNOWN_10) != 0;
    if ((packet.flags & ConventionPacket::FLAG_ENTRY) == 0) {
        return;
    }
    if ((packet.flags & ConventionPacket::FLAG_PLAYER) != 0) {
        SvPlayer* player = Func3038EC(packet.flags >> ConventionPacket::INDEX_SHIFT);
        if (player == NULL) {
            return;
        }
        for (s32 i = 0; i < 3; i++) {
            if (player->playerInfo.IsSamePersonalId(convention.GetPlacePlayer(i))) {
                convention.RemovePlace(i);
            }
        }
        const SvFgName fish(static_cast<SvFgName::ID>(packet.item));
        convention.EnterPlayer(&player->playerInfo, &fish, packet.points);
    } else {
        SvNpc* npc = static_cast<SvNpc*>(
            event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, packet.flags >> ConventionPacket::INDEX_SHIFT));
        if (npc == NULL) {
            return;
        }
        for (s32 i = 0; i < 3; i++) {
            if (IsSameNpc(npc->npc, *convention.GetPlaceVillager(i))) {
                convention.RemovePlace(i);
            }
        }
        const SvFgName fish(static_cast<SvFgName::ID>(packet.item));
        convention.EnterVillager(&npc->npc, &fish, packet.points);
    }
}

// 0x001862F0 (name is ours)
void OnInsectConvention(PlayerNo, const void* data, u32, u32 target, u8)
{
    if (data == NULL || target != PLAYER_NO_TARGET_ALL) {
        return;
    }
    ConventionPacket packet;
    SvInsectConvention& convention = GetGardenData()->townData.insectConvention;
    std::memcpy(&packet, data, sizeof(packet));
    time::SvTimeSetClock(&convention.progressTime, packet.hour, packet.minute, packet.second);
    NpcNetShareInfo::s_pInstance->unk_0xAB = (packet.flags & ConventionPacket::FLAG_UNKNOWN_10) != 0;
    if ((packet.flags & ConventionPacket::FLAG_ENTRY) == 0) {
        return;
    }
    if ((packet.flags & ConventionPacket::FLAG_PLAYER) != 0) {
        SvPlayer* player = Func3038EC(packet.flags >> ConventionPacket::INDEX_SHIFT);
        if (player == NULL) {
            return;
        }
        for (s32 i = 0; i < 3; i++) {
            if (player->playerInfo.IsSamePersonalId(convention.GetPlacePlayer(i))) {
                convention.RemovePlace(i);
            }
        }
        const SvFgName insect(static_cast<SvFgName::ID>(packet.item));
        convention.EnterPlayer(&player->playerInfo, &insect, packet.points);
    } else {
        SvNpc* npc = static_cast<SvNpc*>(
            event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, packet.flags >> ConventionPacket::INDEX_SHIFT));
        if (npc == NULL) {
            return;
        }
        for (s32 i = 0; i < 3; i++) {
            if (IsSameNpc(npc->npc, *convention.GetPlaceVillager(i))) {
                convention.RemovePlace(i);
            }
        }
        const SvFgName insect(static_cast<SvFgName::ID>(packet.item));
        convention.EnterVillager(&npc->npc, &insect, packet.points);
    }
}

namespace {
// a player enters or leaves a building (PACKET_OCCUPANCY; names are ours): the building has a byte in
// g_Unknown998C70 (BsStrcMgr), the low 4 bits the state of the building, the bits 4.. the players in it
struct OccupancyPacket
{
    enum Kind
    {
        KIND_FREE = 0,    // (the answer to KIND_LEAVE) the building is free
        KIND_REQUEST = 1, // a guest asks the host for the building
        KIND_GRANTED = 2, // (the answer) the building is the guest's
        KIND_IN_USE = 3,  // (the answer) another player is in it (the host notes a given building so)
        KIND_LEAVE = 4,   // a guest leaves the building
    };

    OccupancyPacket() : structure(0xFF), kind(KIND_FREE), player(0) {}

    u8 structure; // 0x0 StructureId
    u8 kind : 4;  // 0x1 Kind
    u8 player : 4;
};
ASSERT_SIZE(OccupancyPacket, 2);

// (inline) the index of a building in g_Unknown998C70: the tour huts 0..9, the player houses 10..13, the museum 14,
// Shampoodle 15, Redd's tent 16, Katrina 17 (her tent and the Fortune Shop), else 18 (none)
inline u32 GetOccupancyIndex(u8 structure)
{
    switch (structure) {
    case STRUCTURE_PLAYER_1_HOUSE:
        return 10;
    case STRUCTURE_PLAYER_2_HOUSE:
        return 11;
    case STRUCTURE_PLAYER_3_HOUSE:
        return 12;
    case STRUCTURE_PLAYER_4_HOUSE:
        return 13;
    case STRUCTURE_TOUR_HUT_0:
    case STRUCTURE_TOUR_HUT_1:
    case STRUCTURE_TOUR_HUT_2:
    case STRUCTURE_TOUR_HUT_3:
    case STRUCTURE_TOUR_HUT_4:
    case STRUCTURE_TOUR_HUT_5:
    case STRUCTURE_TOUR_HUT_6:
    case STRUCTURE_TOUR_HUT_7:
    case STRUCTURE_TOUR_HUT_8:
    case STRUCTURE_TOUR_HUT_9:
        return static_cast<u8>(structure - STRUCTURE_TOUR_HUT_0);
    case STRUCTURE_KATRINAS_TENT:
    case STRUCTURE_FORTUNE_SHOP:
        return 17;
    case STRUCTURE_REDDS_TENT:
        return 16;
    case STRUCTURE_MUSEUM:
        return 14;
    case STRUCTURE_SHAMPOODLE:
        return 15;
    default:
        return 18;
    }
}
} // namespace

// 0x001833C8 (name is ours)
void OnOccupancy(PlayerNo sender, const void* data, u32, u32 target, u8)
{
    if (data == NULL) {
        return;
    }
    OccupancyPacket packet;
    packet = *static_cast<const OccupancyPacket*>(data);
    if (target != PLAYER_NO_HOST) {
        BsStrcMgr::SetUnknown998C70(GetOccupancyIndex(packet.structure), packet.player, packet.kind);
        return;
    }
    // the host
    const u8 state = BsStrcMgr::GetUnknown998C70(GetOccupancyIndex(packet.structure));
    OccupancyPacket answer;
    if (packet.kind == OccupancyPacket::KIND_REQUEST && state == OccupancyPacket::KIND_FREE) {
        BsStrcMgr::SetUnknown998C70(GetOccupancyIndex(packet.structure), packet.player, OccupancyPacket::KIND_IN_USE);
        answer.structure = packet.structure;
        answer.kind = OccupancyPacket::KIND_GRANTED;
        answer.player = packet.player;
        EnqueuePacket(PACKET_OCCUPANCY, sender, &answer, sizeof(answer));
    } else if (packet.kind == OccupancyPacket::KIND_LEAVE) {
        BsStrcMgr::SetUnknown998C70(GetOccupancyIndex(packet.structure), packet.player, OccupancyPacket::KIND_FREE);
        answer.structure = packet.structure;
        answer.kind = OccupancyPacket::KIND_FREE;
        answer.player = packet.player;
        EnqueuePacket(PACKET_OCCUPANCY, sender, &answer, sizeof(answer));
    } else {
        answer.structure = packet.structure;
        answer.kind = OccupancyPacket::KIND_IN_USE;
        answer.player = packet.player;
        EnqueuePacket(PACKET_OCCUPANCY, sender, &answer, sizeof(answer));
    }
}

// 0x00184DCC (name is ours)
void OnWeeding(PlayerNo, const void* data, u32, u32 target, u8)
{
    if (data == NULL || target != PLAYER_NO_TARGET_ALL) {
        return;
    }
    // bit 0: the weeding has started; bits 0-3 (of the low byte): the players it is shown to; bit 4: it was stopped;
    // bit 5: it ends
    const u32 bits = *static_cast<const u32*>(data);
    u8& flags = GetGardenData()->townData.weedingFlags;
    if ((bits & 1) != 0) {
        flags = (flags & ~0x40) | 0x08;
    }
    if ((static_cast<u8>(bits) & (1 << GetMyPlayerNo())) != 0) {
        const BsTimeBelWindow::State& state = BsTimeBelWindow::s_State;
        if (!(state.mode == BsTimeBelWindow::MODE_WEED && !state.isEnded) && (bits & 16) == 0) {
            VisitorLocalInfo* info = VisitorLocalInfo::s_pInstance;
            if (info != NULL && info->m_HasFlags) {
                info->GetFlags()->bit28 = 1;
            }
        }
    }
    if ((bits & 16) != 0) {
        BsTimeBelWindow::EndWeeding();
        flags |= 0x40;
    }
    if ((bits & 32) != 0) {
        BsTimeBelWindow::EndWeeding();
    }
}

// 0x00184668 (name is ours)
void OnTourBalloon(PlayerNo, const void* data, u32, u32 target, u8)
{
    if (data == NULL || target != PLAYER_NO_TARGET_ALL) {
        return;
    }
    BsTourBalloonMgr::Packet packet;
    std::memcpy(&packet, data, sizeof(packet));
    BsTourBalloonMgr* mgr = BsTourBalloonMgr::s_pInstance;
    const u32 player = (packet.flags >> BsTourBalloonMgr::Packet::PLAYER_SHIFT) & BsTourBalloonMgr::Packet::PLAYER_MASK;
    if (mgr == NULL) {
        const u32 mode = packet.flags >> 1;
        if (mode != 0) {
            BsTourBalloonMgr::s_ReceivedMode = mode;
        }
        return;
    }
    if ((packet.flags & BsTourBalloonMgr::Packet::FLAG_MODE) != 0) {
        mgr->m_Unknown750 = true;
        mgr->m_Mode = packet.flags >> 1;
        return;
    }
    if ((packet.flags & BsTourBalloonMgr::Packet::FLAG_PLACED) != 0) {
        for (s32 i = 0; i < BsTourBalloonMgr::BALLOON_NUM; i++) {
            if ((packet.balloons & (1 << i)) == 0) {
                continue;
            }
            mgr->m_PlacedBits[player].Set(i);
            if ((packet.flags & BsTourBalloonMgr::Packet::FLAG_UNKNOWN_10) != 0) {
                mgr->m_Unknown74C[player] = true;
            }
            mgr->m_Unknown62C[player][i] = packet.value;
            mgr->m_BalloonX[player][i] = packet.x;
            mgr->m_BalloonZ[player][i] = packet.z;
        }
    } else {
        for (s32 i = 0; i < BsTourBalloonMgr::BALLOON_NUM; i++) {
            if ((packet.balloons & (1 << i)) == 0) {
                continue;
            }
            if (mgr->GetBalloon(player, i) == NULL) {
                continue;
            }
            mgr->m_PoppedBits[player].Set(i);
            mgr->m_Unknown6AC[player][i] = packet.value;
        }
    }
}

// 0x00183EE4 (name is ours)
void OnMannequinOutfit(PlayerNo, const void* data, u32, u32, u8)
{
    AcFtrMannequin::OutfitPacket packet;
    nnnstdMemCpy(&packet, data, sizeof(packet));
    AcFtrMannequin::ReceiveOutfit(&packet);
}

} // namespace packet
} // namespace netgame

namespace netgame {
namespace packet {

// network packet 109: a design was copied, swapped (bit 15 of the second id) or made new (bit 14)
// 0x006AB9BC (name is ours)
void OnDesign(u32 /* sender */, const void* data, u32 /* size */, u32 /* target */, u32 /* stage */)
{
    if (data == NULL) {
        return;
    }
    const u32 value = *static_cast<const u32*>(data);
    const u16 first = value & 0xFFFF;
    const u16 second = value >> 16;
    if (second & PACKET_FLAG_SWAP) {
        SwapDesigns(GetDesign(first), GetDesign(second & 0xFFF));
    } else if (second & PACKET_FLAG_RESET) {
        SvMyDesign* design = GetDesign(second & 0xFFF);
        if (design != NULL) {
            design->InitNewForNetwork();
        }
    } else {
        AssignDesign(GetDesign(first), GetDesign(second & 0xFFF));
        OnDesignChanged(first, true);
        return;
    }
    OnDesignChanged(first, true);
    OnDesignChanged(second & 0xFFF, true);
}

} // namespace packet
} // namespace netgame
