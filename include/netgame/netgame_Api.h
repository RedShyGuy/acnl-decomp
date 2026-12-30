#pragma once

#include "decomp.h"
#include "netgame/dStateId.h"
#include "netgame/dGateMgr.h"

class AcObjectBase;

namespace netgame {
// a player of the network game (names after libgarden)
enum PlayerNo
{
    PLAYER_NO_HOST = 0,
    PLAYER_NO_0 = 0,
    PLAYER_NO_1 = 1,
    PLAYER_NO_2 = 2,
    PLAYER_NO_3 = 3,
    PLAYER_NO_INVALID = 4,
    PLAYER_NO_MY_NO = 4,
    PLAYER_NO_TARGET_ALL = 4,
    PLAYER_NO_MAX = 4,
    PLAYER_NO_TARGET_STAGE_OWNER = 5, // (EnqueuePacket) the owner of the stage (the stage control)
};

// the kind of the network game (names after libgarden)
enum Type
{
    TYPE_NONE = 0,
    TYPE_FRIEND_MATCH = 1,
    TYPE_RANDOM_MATCH = 2,
    TYPE_DREAM = 3,
};

bool IsMultiplePlayer(); // 0x002FC990 | libgarden
bool IsMultiPlayer(); // 0x00300838 | libgarden
// a second entry into IsMultiPlayer (only a nop in front of it; name is ours); the fish and insects pass
// themselves, the object is not used
bool IsMultiPlayerEntry(const AcObjectBase* object); // 0x00300834
Type GetNetgameType(); // 0x00305ED8 | libgarden
bool IsHost(); // 0x0030B824 | libgarden
bool IsMyPlayerHost(); // 0x00625544
// clears the state of the player (name is ours)
void ClearPlayerStates(PlayerNo player); // 0x00627454
// the save number of the player of this console in the network game (name is ours)
u8 GetSaveNo(); // 0x0062644C
PlayerNo GetMyPlayerNo(); // 0x00305EF0 (name after libgarden)
bool InitNet(); // 0x00617BE8 | libgarden
// builds the NetGameMgr (SystemTask::enter; defined in netgame_Api.cpp)
void CreateNetGameMgr();
bool IsStageControl(); // 0x0061B278 | libgarden
bool IsStageControl(stage::Name stage); // 0x0061B260 (name after libgarden)
// a second entry into IsStageControl (only a nop in front of it; name is ours); the fish and insects pass
// themselves, the object is not used
bool IsStageControlEntry(const AcObjectBase* object); // 0x0061B274
bool RequestOpenGateRandomMatch(GateMgr::Flag flag); // 0x0061B2E8 | libgarden
bool StageTransitionTourResult(); // 0x0061F204 | libgarden
bool RequestCloseGateRandomMatch(GateMgr::Flag flag); // 0x00620840 | libgarden
void EnqueuePacket(u8 type, PlayerNo target, const void* data = NULL, size_t size = 0); // 0x00625488 | libgarden
// sends the outfit of a mannequin to all (AcFtrMannequin::OutfitPacket, from ModuleFtr; falls into EnqueuePacket;
// name is ours)
void SendMannequinOutfit(const void* packet); // 0x00625474
// the shared state id (a block of the PacketQueue that all players see) is set to value (shouldSend: sent to the
// others) / the state id (names are ours)
void UpdateState(u32 id, const void* value, bool shouldSend); // 0x00625C04 (name is ours)
void* GetState(u32 id); // 0x006273D0 (name is ours)
// the state ids of each player: the state (the first 13 bytes of a PlayerState) and the data of its action
extern const u8 s_PlayerStates[4];
extern const u8 s_PlayerStatePackets[4];
extern const u8 s_PlayerActionStates[4];
u8 GetMask(PlayerNo player); // 0x00625750 | libgarden
// the latency of player (AvatarMgr::GetLatency)
u32 GetLatency(PlayerNo player);
bool ExistsPlayer(PlayerNo player); // 0x006259D8 | libgarden
void SetNetGameType(Type type); // 0x00625B88 | libgarden
u8 GetPlayerCount(); // 0x00626168 | libgarden
bool IsConnectedBestFriend(); // 0x00626218 | libgarden
bool StopNet(); // 0x00627368 | libgarden
// the Mgr8 of NetGameMgr is done / the join is not finished (names are ours; netgame_Api.cpp)
bool IsMgr8Done();
bool IsJoinNotFinished();
PlayerNo GetLeavingPlayer();
bool IsLeavingPlayerGone();
bool ConfirmLeaving();
bool IsPastLeavingPoint();
bool IsJoinFlag15Set();
bool IsSaveConfirmed();
void ResetSaveDemo();
bool IsMySaveConfirmed();
bool StartLeaveExchange();
bool IsSaveDemoDone();
bool AreAllPlayersInSave();
void ConfirmSave();
void SendSessionOpen();
bool IsJoining();
void OnPlayerEntered();
bool IsSaveDemoWaiting();
bool StartConnectBestFriend(); // 0x0062739C | libgarden
bool StopConnectBestFriend(); // 0x00627408 (name is ours)
void* GetIslandMap(); // 0x006A7988 | libgarden
// copies a received island map (SYSTEM_PACKET_RANDOM_MATCH_DATA, SYSTEM_PACKET_ISLAND_DATA)
void SetIslandMap(const void* map); // 0x006A77A0 (name is ours)
} // namespace netgame
