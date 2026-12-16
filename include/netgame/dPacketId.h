#pragma once

#include "decomp.h"

namespace netgame {
// The ids of the packets of the network game (names are ours, after what the packets carry). Two separate ranges:
// the game packets (PacketQueue::EndPacket / EnqueuePacket; PacketQueue::s_PacketHandlers, PACKET_NUM handlers) and the
// system packets (NetGameMgr::SendPacketBatch; PacketQueue::s_SystemPacketHandlers, SYSTEM_PACKET_NUM handlers). Only
// the ids used by the decompiled code are named.
enum PacketId : u8
{
    PACKET_PLAYER_STAGE = 1,            // the stage of a player (StageMgr)
    PACKET_TRANSITION = 3,              // a stage transition of the queue of the host
    PACKET_TRANSITIONS_DONE = 4,
    PACKET_TRANSITION_START = 5,
    PACKET_NEEDS_CONTROLLER = 6,        // a stage needs a player that controls it
    PACKET_LEAVE_WITHOUT_CONTROL = 8,
    PACKET_ASK_CONTROLLER = 10,
    PACKET_ASK_HOST = 11,
    PACKET_TRANSITION_REQUEST = 13,
    PACKET_PAYLOAD_D = 14,              // the payloads A-E of the stage (StageMgr)
    PACKET_PAYLOAD_E = 15,
    PACKET_PAYLOAD_A = 16,
    PACKET_PAYLOAD_C = 17,
    PACKET_LOCK_REQUEST = 18,           // the lock (LockMgr)
    PACKET_LOCK_ANSWER = 19,
    PACKET_LOCK_CMD = 20,
    PACKET_LOCK_CANCELED = 21,
    PACKET_ENTRY_FLAG = 23,             // LeaveMgr / SaveDemoMgr
    PACKET_SAVE_BLOCK = 24,
    PACKET_LEAVE_READY = 25,
    PACKET_LOCK_CANCEL = 26,
    PACKET_LOCK_RESULT = 27,
    PACKET_LOCK_EXEC = 28,
    PACKET_LOCK_DONE = 29,
    PACKET_ENTRY_FINISHED_HOST = 30,    // JoinMgr
    PACKET_ENTRY_FINISHED_GUEST = 31,
    PACKET_PLAYER_STATE_0 = 51,         // the state of player 0..3 (PlayerSendState, s_PlayerStatePackets)
    PACKET_PLAYER_STATE_1 = 52,
    PACKET_PLAYER_STATE_2 = 53,
    PACKET_PLAYER_STATE_3 = 54,
    PACKET_PLAYER_MII = 55,             // the Mii of a player (PlayerSendMii, SvPlayerMii)
    PACKET_BOAT_SEAT = 56,              // a seat on the boat of Kapp'n (BoatSeatPacket)
    PACKET_DEMO = 57,                   // the requests of the demos between the players (demo)
    PACKET_SHOW = 61,                   // a fish or insect shown by a player (BsShowMgr::ShowPacket)
    PACKET_COCKROACH_GONE = 62,         // a cockroach of a room is gone (BsCockroachMgr::RemoveCockroach)
    PACKET_PIKO_HAN_TIME = 63,          // the start time of a phase of the hammer tour (BsPikoHanObjMgr::SendTime)
    PACKET_NPC_NET = 64,                // the records of the NPCs (NpcNetPacketMgr::Packet)
    PACKET_UNKNOWN_65 = 65,             // sub-packets with a kind in the first byte (NpcPacketKind)
    PACKET_SHOW_INSECT = 59,            // a step of showing an insect of the field (BsShowMgr::InsectPacket)
    PACKET_FISH_OWNERSHIP = 60,         // the owner of a fish of BsFishFieldMgr (BsFishFieldMgr::OwnershipPacket)
    PACKET_TRAMPLE = 0x47,              // fgobj::TramplePacket
    PACKET_BYTE_PAIR = 0x48,            // fgobj::BytePairPacket
    PACKET_WATER = 0x49,                // fgobj::WaterPacket
    PACKET_ITEM_ON_FTR = 78,            // an item placed on top of furniture (ftr::ItemOnFtrPacket)
    PACKET_FTR_PLACE = 79,              // the item of a furniture actor placed on a field (ftr::FtrPlacePacket)
    PACKET_FTR_REMOVE = 80,             // the item of a furniture actor removed from a field (ftr::FtrRemovePacket)
    PACKET_FTR_MUSIC_STATE = 81,        // the music state of a furniture actor (ftr::FtrMusicStatePacket)
    PACKET_ROOM_MUSIC_START = 82,       // the room music of a stage starts (ftr::RoomMusicStartPacket)
    PACKET_ROOM_MUSIC_TIME = 83,        // the start time of the room music of a stage (ftr::RoomMusicTimePacket)
    PACKET_SONG_STOP = 84,              // the stereos of the rooms of a player stop a song (ftr::SongStopPacket)
    PACKET_ROOM_PLAYLIST = 85,          // a playlist of the room music of a stage (ftr::RoomPlaylistPacket)
    PACKET_ROOM_MUSIC = 86,             // the songs of a room with a stereo (stage, song, next song; ftr::StartStereoMusic)
    PACKET_ORGEL_SPOT = 87,             // the music box of a stage (ftr::OrgelSpotPacket)
    PACKET_SEAT_REQUEST = 88,           // a guest asks the host for a place to lie down / sit down (ftr::SeatRequestPacket)
    PACKET_SEAT_ALLOWED = 89,           // the answers of the host (ftr::ReceiveSeatRequest, no data)
    PACKET_SEAT_DENIED = 90,
    PACKET_SEAT_RELEASE = 91,           // a guest gives its place up (ftr::ReleaseSeat, no data)
    PACKET_FTR_SWITCH_ON = 92,          // a gyroid or a theremin is switched on (ftr::FtrSwitchOnPacket)
    PACKET_DESIGN = 109,                // a changed design (SvMyDesign; bit 15: swapped, bit 14: reset)
    PACKET_ROOM_WALLPAPER = 120,        // a new wallpaper / flooring (BsCharRoomViewMgr)
    PACKET_ROOM_FLOORING = 121,
    PACKET_PROFILE = 127,               // the profile of a player (Mgr8B8)
    PACKET_BOARD_MESSAGE = 129,         // a message / the index of a removed message of the bulletin board
    PACKET_BOARD_REMOVE = 130,
    PACKET_DONATION = 132,              // a donation at the ATM
};

enum SystemPacketId : u8
{
    SYSTEM_PACKET_PLAYERS_FULL = 1,     // the players (PacketQueue)
    SYSTEM_PACKET_PLAYERS = 2,
    SYSTEM_PACKET_PLAYER_ADDED = 3,
    SYSTEM_PACKET_PLAYER_REMOVED = 4,
    SYSTEM_PACKET_ENTRY_ACK = 5,        // the entry of a player (JoinMgr)
    SYSTEM_PACKET_TOWN_DATA = 6,
    SYSTEM_PACKET_LOCK_REQUEST_RANDOM_MATCH = 7,  // the lock of the random match (LockMgr)
    SYSTEM_PACKET_LOCK_RESULT_RANDOM_MATCH = 8,
    SYSTEM_PACKET_CLOCK = 9,
    SYSTEM_PACKET_ENTRY_DONE = 10,
    SYSTEM_PACKET_PLAYER_DATA = 11,
    SYSTEM_PACKET_SAVE_DATA = 12,
    SYSTEM_PACKET_ENTRY_START = 13,
    SYSTEM_PACKET_RANDOM_MATCH_DATA = 14,
    SYSTEM_PACKET_STAGES = 15,
    SYSTEM_PACKET_ENTRY_READY = 16,
    SYSTEM_PACKET_SAVE_READY = 22,      // SaveDemoMgr / LeaveMgr
    SYSTEM_PACKET_ENTRY_FLAG = 23,
    SYSTEM_PACKET_SAVE_BLOCK = 24,
    SYSTEM_PACKET_LEAVE_DONE = 26,
    // the kind of the head of the packets of a frame (NetGameMgr::WritePacketHead; behind the handled system packets)
    SYSTEM_PACKET_FRAME = 27,
};

// the kinds of the sub-packets of PACKET_UNKNOWN_65 (the first byte; names are ours)
enum NpcPacketKind : u8
{
    NPC_PACKET_LOCK = 0,       // NpcLockPlayerPermitBit::LockPacket
    NPC_PACKET_TOUR_DESK = 28, // AcNpcSpTourDesk::SendAssistPacket
};
} // namespace netgame
