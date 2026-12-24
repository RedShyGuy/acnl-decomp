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
void OnUnknown0(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnPlayerStage(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnPlayerStageAck(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTransition(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTransitionsDone(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTransitionStart(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnNeedsController(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnNeedsControllerAck(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLeaveWithoutControl(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLeaveWithoutControlAck(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnAskController(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnAskHost(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnPayloadB(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTransitionRequest(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnPayloadD(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnPayloadE(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnPayloadA(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnPayloadC(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLockRequest(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLockAnswer(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLockCmd(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLockCanceled(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnEntryData(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnEntryFlag(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnSaveBlock(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLeaveReady(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLockCancel(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLockResult(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLockExec(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLockDone(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnEntryFinishedHost(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnEntryFinishedGuest(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnSessionOpen(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLeaveConfirm(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnSessionOpenRandomMatch(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLeaveConfirmRandomMatch(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnSaveEnd(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnSaveConfirmed(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnRetire(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnRetireReady(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnNewHost(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnRejoined(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTourSplit(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTourGuestReady(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTourLeaving(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTourResult(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTourPlayerLeft(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTourAllStay(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnGateRandomMatch(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTourStart(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnSaveCommitStart(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnUnknown95(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTourData(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTourArrive(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTourDataAck(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnDepartForIsland(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnIslandArrive(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
// (src/netgame/dIslandMgr.cpp)
void OnIslandArrived(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnSeaDepartureDone(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnSeaReturnDone(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnRetireFromIsland(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTripRequest(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTripSelected(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTripGuestReady(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTripGuestNotReady(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTripCancelRequest(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTripCancel(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTripCancelAck(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnSessionClosedForIsland(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTripLeaveIsland(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);

// the game packets of the other systems
void OnPlayerState0(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnPlayerState1(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnPlayerState2(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnPlayerState3(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnDemo(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnFgobj(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnShowInsect(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnFishOwnership(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnShow(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnCockroachGone(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnPikoHanTime(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnNpcNet(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnUnknown65(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnShopItemBought(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTourScore(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTourFinished(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTourHutMarked(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnTrample(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnBytePair(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnWater(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnItemOnFtr(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnFtrPlace(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnFtrRemove(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnFtrMusicState(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnRoomMusicStart(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnRoomMusicTime(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnSongStop(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnRoomPlaylist(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnRoomMusic(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnOrgelSpot(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnSeatRequest(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnSeatAllowed(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnFtrSwitchOn(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnRoomWallpaper(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnRoomFlooring(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnUnknown122(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnUnknown123(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnUnknown124(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnUnknown125(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnUnknown126(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnProfile(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnUnknown128(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnBoardMessage(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnBoardRemove(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnDirectPlace(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnPlayerMii(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnLamp(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
void OnDonation(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);
// 76/77: a player or a villager takes a place of the Fishing Tourney / the Bug-Off
void OnFishingConvention(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage); // 0x0018675C (name is ours)
void OnInsectConvention(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage); // 0x001862F0 (name is ours)
// 93: a player enters or leaves a building; the host gives a building with one visitor at a time to one player
void OnOccupancy(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage); // 0x001833C8 (name is ours)
// 94: the weeding of the town starts or ends (BsTimeBelWindow::MODE_WEED)
void OnWeeding(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage); // 0x00184DCC (name is ours)
// 104: the balloons of the Balloon-Hunt Tour (BsTourBalloonMgr::Packet)
void OnTourBalloon(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage); // 0x00184668 (name is ours)
// 105: the outfit of a mannequin (AcFtrMannequin::OutfitPacket)
void OnMannequinOutfit(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage); // 0x00183EE4 (name is ours)
// (src/Sv/dSvMyDesignId.cpp)
void OnDesign(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage);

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
void OnSystemUnknown0(PlayerNo sender, const void* data, u32 size);
void OnSystemPlayersFull(PlayerNo sender, const void* data, u32 size);
void OnSystemPlayers(PlayerNo sender, const void* data, u32 size);
void OnSystemPlayerAdded(PlayerNo sender, const void* data, u32 size);
void OnSystemPlayerRemoved(PlayerNo sender, const void* data, u32 size);
void OnSystemEntryAck(PlayerNo sender, const void* data, u32 size);
void OnSystemTownData(PlayerNo sender, const void* data, u32 size);
void OnSystemLockRequestRandomMatch(PlayerNo sender, const void* data, u32 size);
void OnSystemLockResultRandomMatch(PlayerNo sender, const void* data, u32 size);
void OnSystemClock(PlayerNo sender, const void* data, u32 size);
void OnSystemEntryDone(PlayerNo sender, const void* data, u32 size);
void OnSystemPlayerData(PlayerNo sender, const void* data, u32 size);
void OnSystemSaveData(PlayerNo sender, const void* data, u32 size);
void OnSystemEntryStart(PlayerNo sender, const void* data, u32 size);
void OnSystemRandomMatchData(PlayerNo sender, const void* data, u32 size);
void OnSystemStages(PlayerNo sender, const void* data, u32 size);
void OnSystemEntryReady(PlayerNo sender, const void* data, u32 size);
void OnSystemIslandData(PlayerNo sender, const void* data, u32 size);
void OnSystemLeaverConfirmed(PlayerNo sender, const void* data, u32 size);
void OnSystemLeaveExchange(PlayerNo sender, const void* data, u32 size);
void OnSystemLeaverConfirmedRandomMatch(PlayerNo sender, const void* data, u32 size);
void OnSystemTourDataRequest(PlayerNo sender, const void* data, u32 size);
void OnSystemLeaveConfirmHostLeaving(PlayerNo sender, const void* data, u32 size);
void OnSystemSaveReady(PlayerNo sender, const void* data, u32 size);
void OnSystemSaveDone(PlayerNo sender, const void* data, u32 size);
void OnSystemSaveBlock(PlayerNo sender, const void* data, u32 size);
void OnSystemLeaveDone(PlayerNo sender, const void* data, u32 size);
} // namespace packet
} // namespace netgame
