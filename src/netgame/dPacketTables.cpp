// The tables of the packets and state packets. The handlers are game code that is not decompiled yet (they
// belong to the classes that they call); they are named after their address here.
// generated from the binary, see the notes in PacketQueue
#include "netgame/dPacketQueue.h"
#include "netgame/dPacketHandlers.h"
#include "netgame/dStateFunctions.h"
#include "Bs/dBsTourMgr.h"
#include "netgame/dIslandMgr.h"
#include "ftr/dFtrApi.h"
#include "Player/dPlayerApi.h"

namespace netgame {
namespace packet {
void PacketHandler1BB568(u32 sender, const void* data, u32 size, u32 target, u32 stage); // 0x001BB568
void PacketHandler1BB8A4(u32 sender, const void* data, u32 size, u32 target, u32 stage); // 0x001BB8A4
} // namespace packet

using namespace packet;

// 0x0087C104
const u32 PacketQueue::s_StateBufferSize = 0x813;
// 0x0087C110
const s8 PacketQueue::s_SystemPacketKinds[27] = {
    -1, -1, 0, -1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
};
// 0x0087C198
const u32 PacketQueue::s_StateSizes[150] = {
    0x2, 0xD, 0xD, 0xD, 0xD, 0x18, 0x18, 0x18, 0x18, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x6, 0x6, 0x6, 0x6, 0x6, 0x6, 0x6, 0x6,
    0x6, 0x6, 0x6, 0x6, 0x6, 0x6, 0x6, 0x6, 0x6, 0x6,
    0x6, 0x6, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4,
    0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4,
    0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4,
    0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4,
    0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4,
    0x90, 0x90, 0x90, 0x90, 0x10, 0x1, 0x1, 0x1, 0x1, 0x1,
};
// 0x0087C648
const u32 PacketQueue::s_StateOffsets[150] = {
    0x0, 0x2, 0xF, 0x1C, 0x29, 0x36, 0x4E, 0x66, 0x7E, 0x96,
    0xA6, 0xB6, 0xC6, 0xD6, 0xE6, 0xF6, 0x106, 0x116, 0x126, 0x136,
    0x146, 0x156, 0x166, 0x176, 0x186, 0x196, 0x1A6, 0x1B6, 0x1C6, 0x1D6,
    0x1E6, 0x1F6, 0x206, 0x216, 0x226, 0x236, 0x246, 0x256, 0x266, 0x276,
    0x286, 0x296, 0x2A6, 0x2B6, 0x2C6, 0x2D6, 0x2E6, 0x2F6, 0x306, 0x316,
    0x326, 0x336, 0x346, 0x356, 0x366, 0x376, 0x386, 0x396, 0x3A6, 0x3B6,
    0x3C6, 0x3D6, 0x3E6, 0x3F6, 0x406, 0x416, 0x426, 0x436, 0x446, 0x456,
    0x466, 0x476, 0x486, 0x48C, 0x492, 0x498, 0x49E, 0x4A4, 0x4AA, 0x4B0,
    0x4B6, 0x4BC, 0x4C2, 0x4C8, 0x4CE, 0x4D4, 0x4DA, 0x4E0, 0x4E6, 0x4EC,
    0x4F2, 0x4F8, 0x4FE, 0x502, 0x506, 0x50A, 0x50E, 0x512, 0x516, 0x51A,
    0x51E, 0x522, 0x526, 0x52A, 0x52E, 0x532, 0x536, 0x53A, 0x53E, 0x542,
    0x546, 0x54A, 0x54E, 0x552, 0x556, 0x55A, 0x55E, 0x562, 0x566, 0x56A,
    0x56E, 0x572, 0x576, 0x57A, 0x57E, 0x582, 0x586, 0x58A, 0x58E, 0x592,
    0x596, 0x59A, 0x59E, 0x5A2, 0x5A6, 0x5AA, 0x5AE, 0x5B2, 0x5B6, 0x5BA,
    0x5BE, 0x64E, 0x6DE, 0x76E, 0x7FE, 0x80E, 0x80F, 0x810, 0x811, 0x812,
};
// 0x0087C3F0
const PacketQueue::StateInitFunction PacketQueue::s_StateInitFunctions[150] = {
    InitStateUnknown0, InitPlayerState0, InitPlayerState1, InitPlayerState2,
    InitPlayerState3, InitPlayerActionState0, InitPlayerActionState1, InitPlayerActionState2,
    InitPlayerActionState3, InitNpcRecordState0, InitNpcRecordState1, InitNpcRecordState2,
    InitNpcRecordState3, InitNpcRecordState4, InitNpcRecordState5, InitNpcRecordState6,
    InitNpcRecordState7, InitNpcRecordState8, InitNpcRecordState9, InitNpcRecordState10,
    InitNpcRecordState11, InitNpcRecordState12, InitNpcRecordState13, InitNpcRecordState14,
    InitNpcRecordState15, InitNpcRecordState16, InitNpcRecordState17, InitNpcRecordState18,
    InitNpcRecordState19, InitNpcRecordState20, InitNpcRecordState21, InitNpcRecordState22,
    InitNpcRecordState23, InitNpcRecordState24, InitNpcRecordState25, InitNpcRecordState26,
    InitNpcRecordState27, InitNpcRecordState28, InitNpcRecordState29, InitNpcRecordState30,
    InitNpcRecordState31, InitNpcRecordState32, InitNpcRecordState33, InitNpcRecordState34,
    InitNpcRecordState35, InitNpcRecordState36, InitNpcRecordState37, InitNpcRecordState38,
    InitNpcRecordState39, InitNpcRecordState40, InitNpcRecordState41, InitNpcRecordState42,
    InitNpcRecordState43, InitNpcRecordState44, InitNpcRecordState45, InitNpcRecordState46,
    InitNpcRecordState47, InitNpcRecordState48, InitNpcRecordState49, InitNpcRecordState50,
    InitNpcRecordState51, InitNpcRecordState52, InitNpcRecordState53, InitNpcRecordState54,
    InitNpcRecordState55, InitNpcRecordState56, InitNpcRecordState57, InitNpcRecordState58,
    InitNpcRecordState59, InitNpcRecordState60, InitNpcRecordState61, InitNpcRecordState62,
    InitInsectState0, InitInsectState1, InitInsectState2, InitInsectState3,
    InitInsectState4, InitInsectState5, InitInsectState6, InitInsectState7,
    InitInsectState8, InitInsectState9, InitInsectState10, InitInsectState11,
    InitFishState0, InitFishState1, InitFishState2, InitFishState3,
    InitFishState4, InitFishState5, InitFishState6, InitFishState7,
    InitCockroachState0, InitCockroachState1, InitCockroachState2, InitCockroachState3,
    InitCockroachState4, InitCockroachState5, InitCockroachState6, InitCockroachState7,
    InitCockroachState8, InitCockroachState9, InitCockroachState10, InitCockroachState11,
    InitCockroachState12, InitCockroachState13, InitCockroachState14, InitCockroachState15,
    InitCockroachState16, InitCockroachState17, InitCockroachState18, InitCockroachState19,
    InitCockroachState20, InitCockroachState21, InitCockroachState22, InitCockroachState23,
    InitCockroachState24, InitCockroachState25, InitCockroachState26, InitCockroachState27,
    InitCockroachState28, InitCockroachState29, InitCockroachState30, InitCockroachState31,
    InitCockroachState32, InitCockroachState33, InitCockroachState34, InitCockroachState35,
    InitCockroachState36, InitCockroachState37, InitCockroachState38, InitCockroachState39,
    InitCockroachState40, InitCockroachState41, InitCockroachState42, InitCockroachState43,
    InitCockroachState44, InitCockroachState45, InitCockroachState46, InitCockroachState47,
    InitChatState0, InitChatState1, InitChatState2, InitChatState3,
    InitTimeBelWindowState, NULL, NULL, NULL,
    NULL, NULL,
};
// 0x0087C8A0
const PacketQueue::PacketHandler PacketQueue::s_PacketHandlers[133] = {
    OnUnknown0, OnPlayerStage, OnPlayerStageAck, OnTransition,
    OnTransitionsDone, OnTransitionStart, OnNeedsController, OnNeedsControllerAck,
    OnLeaveWithoutControl, OnLeaveWithoutControlAck, OnAskController, OnAskHost,
    OnPayloadB, OnTransitionRequest, OnPayloadD, OnPayloadE,
    OnPayloadA, OnPayloadC, OnLockRequest, OnLockAnswer,
    OnLockCmd, OnLockCanceled, OnEntryData, OnEntryFlag,
    OnSaveBlock, OnLeaveReady, OnLockCancel, OnLockResult,
    OnLockExec, OnLockDone, OnEntryFinishedHost, OnEntryFinishedGuest,
    OnSessionOpen, OnLeaveConfirm, OnSessionOpenRandomMatch, OnLeaveConfirmRandomMatch,
    OnSaveEnd, OnSaveConfirmed, OnRetire, OnRetireReady,
    OnNewHost, OnRejoined, OnTourSplit, OnTourGuestReady,
    OnTourLeaving, OnTourResult, OnTourPlayerLeft, OnTourAllStay,
    OnGateRandomMatch, OnTourStart, OnSaveCommitStart, OnPlayerState0,
    OnPlayerState1, OnPlayerState2, OnPlayerState3, OnPlayerMii,
    PlayerHandleBoatSeatPacket, OnDemo, OnFgobj, OnShowInsect,
    OnFishOwnership, OnShow, OnCockroachGone, OnPikoHanTime,
    OnNpcNet, OnUnknown65, OnUnknown66, OnTourScore,
    OnUnknown68, OnTourHutMarked, OnUnknown70, OnTrample,
    OnBytePair, OnWater, PacketHandler1BB568, PacketHandler1BB8A4,
    OnFishingConvention, OnInsectConvention, OnItemOnFtr, OnFtrPlace,
    OnFtrRemove, OnFtrMusicState, OnRoomMusicStart, OnRoomMusicTime,
    OnSongStop, OnRoomPlaylist, OnRoomMusic, OnOrgelSpot,
    OnSeatRequest, OnSeatAllowed, ftr::ReceiveSeatDenied, ftr::ReceiveSeatRelease,
    OnFtrSwitchOn, OnOccupancy, OnWeeding, OnUnknown95,
    OnTourData, OnTourArrive, OnTourDataAck, OnDepartForIsland,
    OnIslandArrive, OnIslandArrived, OnSeaDepartureDone, OnSeaReturnDone,
    OnTourBalloon, OnMannequinOutfit, OnRetireFromIsland, reinterpret_cast<PacketQueue::PacketHandler>(static_cast<void (*)()>(&IslandMgr::StartIslandReturn)),
    reinterpret_cast<PacketQueue::PacketHandler>(&BsTourMgr::Reset), OnDesign, OnTripRequest, OnTripSelected,
    OnTripGuestReady, OnTripGuestNotReady, OnTripCancelRequest, OnTripCancel,
    OnTripCancelAck, reinterpret_cast<PacketQueue::PacketHandler>(&IslandMgr::TransitionToTourDesk), OnSessionClosedForIsland, OnTripLeaveIsland,
    OnRoomWallpaper, OnRoomFlooring, OnUnknown122, OnUnknown123,
    OnUnknown124, OnUnknown125, OnUnknown126, OnProfile,
    OnUnknown128, OnBoardMessage, OnBoardRemove, OnDirectPlace,
    OnDonation,
};
// 0x0087CAB4
const PacketQueue::StateUpdateFunction PacketQueue::s_StateUpdateFunctions[150] = {
    UpdateStateUnknown0, UpdatePlayerState0, UpdatePlayerState1, UpdatePlayerState2,
    UpdatePlayerState3, UpdatePlayerActionState0, UpdatePlayerActionState1, UpdatePlayerActionState2,
    UpdatePlayerActionState3, UpdateNpcRecordState0, UpdateNpcRecordState1, UpdateNpcRecordState2,
    UpdateNpcRecordState3, UpdateNpcRecordState4, UpdateNpcRecordState5, UpdateNpcRecordState6,
    UpdateNpcRecordState7, UpdateNpcRecordState8, UpdateNpcRecordState9, UpdateNpcRecordState10,
    UpdateNpcRecordState11, UpdateNpcRecordState12, UpdateNpcRecordState13, UpdateNpcRecordState14,
    UpdateNpcRecordState15, UpdateNpcRecordState16, UpdateNpcRecordState17, UpdateNpcRecordState18,
    UpdateNpcRecordState19, UpdateNpcRecordState20, UpdateNpcRecordState21, UpdateNpcRecordState22,
    UpdateNpcRecordState23, UpdateNpcRecordState24, UpdateNpcRecordState25, UpdateNpcRecordState26,
    UpdateNpcRecordState27, UpdateNpcRecordState28, UpdateNpcRecordState29, UpdateNpcRecordState30,
    UpdateNpcRecordState31, UpdateNpcRecordState32, UpdateNpcRecordState33, UpdateNpcRecordState34,
    UpdateNpcRecordState35, UpdateNpcRecordState36, UpdateNpcRecordState37, UpdateNpcRecordState38,
    UpdateNpcRecordState39, UpdateNpcRecordState40, UpdateNpcRecordState41, UpdateNpcRecordState42,
    UpdateNpcRecordState43, UpdateNpcRecordState44, UpdateNpcRecordState45, UpdateNpcRecordState46,
    UpdateNpcRecordState47, UpdateNpcRecordState48, UpdateNpcRecordState49, UpdateNpcRecordState50,
    UpdateNpcRecordState51, UpdateNpcRecordState52, UpdateNpcRecordState53, UpdateNpcRecordState54,
    UpdateNpcRecordState55, UpdateNpcRecordState56, UpdateNpcRecordState57, UpdateNpcRecordState58,
    UpdateNpcRecordState59, UpdateNpcRecordState60, UpdateNpcRecordState61, UpdateNpcRecordState62,
    UpdateInsectState0, UpdateInsectState1, UpdateInsectState2, UpdateInsectState3,
    UpdateInsectState4, UpdateInsectState5, UpdateInsectState6, UpdateInsectState7,
    UpdateInsectState8, UpdateInsectState9, UpdateInsectState10, UpdateInsectState11,
    UpdateFishState0, UpdateFishState1, UpdateFishState2, UpdateFishState3,
    UpdateFishState4, UpdateFishState5, UpdateFishState6, UpdateFishState7,
    UpdateCockroachState0, UpdateCockroachState1, UpdateCockroachState2, UpdateCockroachState3,
    UpdateCockroachState4, UpdateCockroachState5, UpdateCockroachState6, UpdateCockroachState7,
    UpdateCockroachState8, UpdateCockroachState9, UpdateCockroachState10, UpdateCockroachState11,
    UpdateCockroachState12, UpdateCockroachState13, UpdateCockroachState14, UpdateCockroachState15,
    UpdateCockroachState16, UpdateCockroachState17, UpdateCockroachState18, UpdateCockroachState19,
    UpdateCockroachState20, UpdateCockroachState21, UpdateCockroachState22, UpdateCockroachState23,
    UpdateCockroachState24, UpdateCockroachState25, UpdateCockroachState26, UpdateCockroachState27,
    UpdateCockroachState28, UpdateCockroachState29, UpdateCockroachState30, UpdateCockroachState31,
    UpdateCockroachState32, UpdateCockroachState33, UpdateCockroachState34, UpdateCockroachState35,
    UpdateCockroachState36, UpdateCockroachState37, UpdateCockroachState38, UpdateCockroachState39,
    UpdateCockroachState40, UpdateCockroachState41, UpdateCockroachState42, UpdateCockroachState43,
    UpdateCockroachState44, UpdateCockroachState45, UpdateCockroachState46, UpdateCockroachState47,
    UpdateChatState0, UpdateChatState1, UpdateChatState2, UpdateChatState3,
    UpdateTimeBelWindowState, UpdateStateUnknown145, UpdateStateUnknown146, UpdateStateUnknown147,
    UpdateStateUnknown148, UpdateDonationBoxState,
};
// 0x0087C12C
const PacketQueue::SystemPacketHandler PacketQueue::s_SystemPacketHandlers[27] = {
    OnSystemUnknown0, OnSystemPlayersFull, OnSystemPlayers, OnSystemPlayerAdded,
    OnSystemPlayerRemoved, OnSystemEntryAck, OnSystemTownData, OnSystemLockRequestRandomMatch,
    OnSystemLockResultRandomMatch, OnSystemClock, OnSystemEntryDone, OnSystemPlayerData,
    OnSystemSaveData, OnSystemEntryStart, OnSystemRandomMatchData, OnSystemStages,
    OnSystemEntryReady, OnSystemLeaverConfirmed, OnSystemLeaveExchange, OnSystemLeaverConfirmedRandomMatch,
    OnSystemTourDataRequest, OnSystemLeaveConfirmHostLeaving, OnSystemSaveReady, OnSystemSaveDone,
    OnSystemSaveBlock, OnSystemIslandData, OnSystemLeaveDone,
};
} // namespace netgame
