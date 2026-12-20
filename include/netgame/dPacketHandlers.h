#pragma once

#include "decomp.h"
#include "Bs/dBsFishFieldMgr.h"
#include "netgame/netgame_Api.h"
#include "Player/dPlayerState.h"

// The handlers of the packets of the network game (src/netgame/dPacketHandlers.cpp; PacketQueue::s_PacketHandlers and
// s_SystemPacketHandlers; names are ours, after the packet ids of netgame/dPacketId.h).
namespace netgame {
namespace packet {
// the game packets: (sender, data, size, target, stage of the sender)
void OnUnknown0(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnPlayerStage(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnPlayerStageAck(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTransition(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTransitionsDone(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTransitionStart(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnNeedsController(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnNeedsControllerAck(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLeaveWithoutControl(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLeaveWithoutControlAck(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnAskController(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnAskHost(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnPayloadB(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTransitionRequest(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnPayloadD(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnPayloadE(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnPayloadA(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnPayloadC(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLockRequest(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLockAnswer(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLockCmd(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLockCanceled(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnEntryData(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnEntryFlag(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnSaveBlock(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLeaveReady(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLockCancel(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLockResult(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLockExec(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLockDone(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnEntryFinishedHost(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnEntryFinishedGuest(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnSessionOpen(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLeaveConfirm(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnSessionOpenRandomMatch(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLeaveConfirmRandomMatch(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnSaveEnd(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnSaveConfirmed(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnRetire(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnRetireReady(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnNewHost(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnRejoined(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTourSplit(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTourGuestReady(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTourLeaving(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTourResult(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTourPlayerLeft(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTourAllStay(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnGateRandomMatch(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTourStart(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnSaveCommitStart(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnUnknown95(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTourData(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTourArrive(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTourDataAck(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnDepartForIsland(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnIslandArrive(u32 sender, const void* data, u32 size, u32 target, u32 stage);
// (src/netgame/dIslandMgr.cpp)
void OnIslandArrived(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnSeaDepartureDone(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnSeaReturnDone(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnRetireFromIsland(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTripRequest(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTripSelected(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTripGuestReady(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTripGuestNotReady(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTripCancelRequest(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTripCancel(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTripCancelAck(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnSessionClosedForIsland(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTripLeaveIsland(u32 sender, const void* data, u32 size, u32 target, u32 stage);

// the game packets of the other systems
void OnPlayerState0(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnPlayerState1(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnPlayerState2(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnPlayerState3(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnDemo(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnFgobj(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnShowInsect(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnFishOwnership(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnShow(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnCockroachGone(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnPikoHanTime(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnNpcNet(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnUnknown65(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnShopItemBought(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTourScore(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTourFinished(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTourHutMarked(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnTrample(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnBytePair(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnWater(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnItemOnFtr(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnFtrPlace(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnFtrRemove(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnFtrMusicState(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnRoomMusicStart(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnRoomMusicTime(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnSongStop(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnRoomPlaylist(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnRoomMusic(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnOrgelSpot(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnSeatRequest(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnSeatAllowed(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnFtrSwitchOn(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnRoomWallpaper(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnRoomFlooring(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnUnknown122(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnUnknown123(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnUnknown124(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnUnknown125(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnUnknown126(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnProfile(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnUnknown128(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnBoardMessage(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnBoardRemove(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnDirectPlace(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnPlayerMii(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnLamp(u32 sender, const void* data, u32 size, u32 target, u32 stage);
void OnDonation(u32 sender, const void* data, u32 size, u32 target, u32 stage);
// 76/77: a player or a villager takes a place of the Fishing Tourney / the Bug-Off
void OnFishingConvention(u32 sender, const void* data, u32 size, u32 target, u32 stage); // 0x0018675C (name is ours)
void OnInsectConvention(u32 sender, const void* data, u32 size, u32 target, u32 stage); // 0x001862F0 (name is ours)
// 93: a player enters or leaves a building; the host gives a building with one visitor at a time to one player
void OnOccupancy(u32 sender, const void* data, u32 size, u32 target, u32 stage); // 0x001833C8 (name is ours)
// 94: the weeding of the town starts or ends (BsTimeBelWindow::MODE_WEED)
void OnWeeding(u32 sender, const void* data, u32 size, u32 target, u32 stage); // 0x00184DCC (name is ours)
// 104: the balloons of the Balloon-Hunt Tour (BsTourBalloonMgr::Packet)
void OnTourBalloon(u32 sender, const void* data, u32 size, u32 target, u32 stage); // 0x00184668 (name is ours)
// 105: the outfit of a mannequin (AcFtrMannequin::OutfitPacket)
void OnMannequinOutfit(u32 sender, const void* data, u32 size, u32 target, u32 stage); // 0x00183EE4 (name is ours)
// (src/Sv/dSvMyDesignId.cpp)
void OnDesign(u32 sender, const void* data, u32 size, u32 target, u32 stage);

// the fish of BsFishFieldMgr: a request of the host when all players have the release of a fish
// (BsFishFieldMgr::OwnershipPacket::TYPE_FINISH_RELEASE)
void RequestFishReleaseFinish(BsFishFieldMgr::OwnershipPacket* packet); // 0x00178564
// (the save data in memory) the answers of the fish are cleared
void ResetFishOwnership(); // 0x001BB258
// the answers of the players to a request for a fish (one row per fish)
union FishAnswers
{
    u8 players[PLAYER_NO_MAX];
    u32 all;
};
extern PlayerState s_ReceivedPlayerState;
extern FishAnswers s_FishAnswers[BsFishFieldMgr::MAX_ENTRY];
extern s8 s_FishReleaseResults[BsFishFieldMgr::MAX_ENTRY][PLAYER_NO_MAX];

// the blocks of the entry data (NetGameMgr::EntryData; names are ours)
// the two sections (one byte each): nothing to build or apply
bool EntryBuildSection0(void* data, u32 no, const void* param, u32 size);
bool EntryBuildSection1(void* data, u32 no, const void* param, u32 size);
void EntryApplySection0(const void* param, const void* data, u32 size);
void EntryApplySection1(const void* param, const void* data, u32 size);
// the flag of a player (one byte): nothing
void EntryBuildFlag(void* data, u32 no, u32 size);
void EntryApplyFlag(u32 no, void* data, u32 size);
// the data blocks: 0 (one byte) nothing, 1 NpcNetShareInfo, 2 g_UnknownA83000
void EntrySaveUnknown(void* data, u32 no, u32 size);
void EntrySaveNpcShareInfo(void* data, u32 no, u32 size);
void EntrySaveUnknownA83000(void* data, u32 no, u32 size);
void EntryLoadUnknown(u32 no, void* data, u32 size);
void EntryLoadNpcShareInfo(u32 no, void* data, u32 size);
void EntryLoadUnknownA83000(u32 no, void* data, u32 size);

// the system packets: (sender, data, size, kind)
void OnSystemUnknown0(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemPlayersFull(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemPlayers(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemPlayerAdded(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemPlayerRemoved(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemEntryAck(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemTownData(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemLockRequestRandomMatch(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemLockResultRandomMatch(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemClock(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemEntryDone(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemPlayerData(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemSaveData(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemEntryStart(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemRandomMatchData(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemStages(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemEntryReady(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemIslandData(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemLeaverConfirmed(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemLeaveExchange(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemLeaverConfirmedRandomMatch(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemTourDataRequest(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemLeaveConfirmHostLeaving(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemSaveReady(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemSaveDone(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemSaveBlock(u32 sender, const void* data, u32 size, u32 kind);
void OnSystemLeaveDone(u32 sender, const void* data, u32 size, u32 kind);
} // namespace packet
} // namespace netgame
