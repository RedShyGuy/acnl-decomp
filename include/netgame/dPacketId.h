#pragma once

#include "decomp.h"

namespace netgame {
// The ids of the packets of the network game (names are ours, after what the packets carry and what their handlers do).
// Two separate ranges: the game packets (PacketQueue::EndPacket / EnqueuePacket; PacketQueue::s_PacketHandlers, PACKET_NUM
// handlers) and the system packets (NetGameMgr::SendPacketBatch; PacketQueue::s_SystemPacketHandlers, SYSTEM_PACKET_NUM
// handlers). Ids whose handler is not known yet are PACKET_UNKNOWN_<n>.
enum PacketId : u8
{
    PACKET_UNKNOWN_0 = 0,               // (the handler does nothing)
    // the stages of the players (StageMgr)
    PACKET_PLAYER_STAGE = 1,            // the stage of a player (StageMgr::PlayerStageUpdatePacket)
    PACKET_PLAYER_STAGE_ACK = 2,        // the answer to PACKET_PLAYER_STAGE with a receiver (StageMgr::m_LeaveConfirm)
    PACKET_TRANSITION = 3,              // a stage transition of the queue of the host
    PACKET_TRANSITIONS_DONE = 4,
    PACKET_TRANSITION_START = 5,
    PACKET_NEEDS_CONTROLLER = 6,        // a stage needs a player that controls it
    PACKET_NEEDS_CONTROLLER_ACK = 7,
    PACKET_LEAVE_WITHOUT_CONTROL = 8,
    PACKET_LEAVE_WITHOUT_CONTROL_ACK = 9,
    PACKET_ASK_CONTROLLER = 10,
    PACKET_ASK_HOST = 11,
    PACKET_PAYLOAD_B = 12,              // the answer to PACKET_ASK_HOST
    PACKET_TRANSITION_REQUEST = 13,
    PACKET_PAYLOAD_D = 14,              // the payloads A-E of the stage (StageMgr)
    PACKET_PAYLOAD_E = 15,
    PACKET_PAYLOAD_A = 16,
    PACKET_PAYLOAD_C = 17,
    // the lock (LockMgr)
    PACKET_LOCK_REQUEST = 18,
    PACKET_LOCK_ANSWER = 19,
    PACKET_LOCK_CMD = 20,
    PACKET_LOCK_CANCELED = 21,
    // the entry data of the frame (NetGameMgr::EntryData)
    PACKET_ENTRY_DATA = 22,
    PACKET_ENTRY_FLAG = 23,
    // LeaveMgr / SaveDemoMgr
    PACKET_SAVE_BLOCK = 24,
    PACKET_LEAVE_READY = 25,
    PACKET_LOCK_CANCEL = 26,
    PACKET_LOCK_RESULT = 27,
    PACKET_LOCK_EXEC = 28,
    PACKET_LOCK_DONE = 29,
    PACKET_ENTRY_FINISHED_HOST = 30,    // JoinMgr
    PACKET_ENTRY_FINISHED_GUEST = 31,
    PACKET_SESSION_OPEN = 32,           // the session is open again (SendSessionOpen; LeaveMgr::m_GuestConfirm)
    PACKET_LEAVE_CONFIRM = 33,          // a guest confirms the leaving of another player (ConfirmLeaving)
    PACKET_SESSION_OPEN_RANDOM_MATCH = 34, // the same in a random match (IslandMgr::m_Confirms[6])
    PACKET_LEAVE_CONFIRM_RANDOM_MATCH = 35,
    PACKET_SAVE_END = 36,               // a guest has saved (BsSvMgr::SaveStep::Step_SendSaveEndToHost)
    PACKET_SAVE_CONFIRMED = 37,         // all machines have saved (BsSvMgr::SaveStep::Step_WaitAllMachinesSaved)
    // the island and the tours (IslandMgr)
    PACKET_RETIRE = 38,
    PACKET_RETIRE_READY = 39,
    PACKET_NEW_HOST = 40,
    PACKET_REJOINED = 41,
    PACKET_TOUR_SPLIT = 42,
    PACKET_TOUR_GUEST_READY = 43,
    PACKET_TOUR_LEAVING = 44,
    PACKET_TOUR_RESULT = 45,
    PACKET_TOUR_PLAYER_LEFT = 46,
    PACKET_TOUR_ALL_STAY = 47,
    PACKET_GATE_RANDOM_MATCH = 48,      // a flag of the gate of a random match is opened / closed (GateMgr)
    PACKET_TOUR_START = 49,
    PACKET_SAVE_COMMIT_START = 50,      // the host starts committing the save (BsSvMgr::SaveStep::Step_SendCommitStart)
    // the game
    PACKET_PLAYER_STATE_0 = 51,         // the state of player 0..3 (PlayerSendState, s_PlayerStatePackets)
    PACKET_PLAYER_STATE_1 = 52,
    PACKET_PLAYER_STATE_2 = 53,
    PACKET_PLAYER_STATE_3 = 54,
    PACKET_PLAYER_MII = 55,             // the Mii of a player (PlayerSendMii, SvPlayerMii)
    PACKET_BOAT_SEAT = 56,              // a seat on the boat of Kapp'n (BoatSeatPacket)
    PACKET_DEMO = 57,                   // the requests of the demos between the players (demo)
    PACKET_FGOBJ = 58,                  // a request of the field objects (fgobj::Packet)
    PACKET_SHOW_INSECT = 59,            // a step of showing an insect of the field (BsShowMgr::InsectPacket)
    PACKET_FISH_OWNERSHIP = 60,         // the owner of a fish of BsFishFieldMgr (BsFishFieldMgr::OwnershipPacket)
    PACKET_SHOW = 61,                   // a fish or insect shown by a player (BsShowMgr::ShowPacket)
    PACKET_COCKROACH_GONE = 62,         // a cockroach of a room is gone (BsCockroachMgr::RemoveCockroach)
    PACKET_PIKO_HAN_TIME = 63,          // the start time of a phase of the hammer tour (BsPikoHanObjMgr::SendTime)
    PACKET_NPC_NET = 64,                // the records of the NPCs (NpcNetPacketMgr::Packet)
    PACKET_UNKNOWN_65 = 65,             // sub-packets with a kind in the first byte (NpcPacketKind)
    PACKET_SHOP_ITEM_BOUGHT = 66,     // ShopItemBoughtPacket (Other/dShopUnitMap.h)
    PACKET_TOUR_SCORE = 67,             // a change of the score of a player on a tour (TourResult::ChangeScore)
    PACKET_TOUR_FINISHED = 68,          // the finish time of a tour (TourResult::m_FinishTime; the host sends it)
    PACKET_TOUR_HUT_MARKED = 69,        // a hut of a Fossil Finder's Tour is marked (TourResult::MarkHutIfFtrSame)
    PACKET_LAMP = 70, // a lamp of a house is switched (env::LampPacket)
    PACKET_TRAMPLE = 71,                // fgobj::TramplePacket
    PACKET_BYTE_PAIR = 72,              // fgobj::BytePairPacket
    PACKET_WATER = 73,                  // fgobj::WaterPacket
    PACKET_TOWN_MAIL = 74,              // a letter of a guest for the letter pool of the host (OnTownMail)
    PACKET_TOWN_MAIL_RESULT = 75,       // the answer of the host (TownMailSendState::State, OnTownMailResult)
    PACKET_FISHING_CONVENTION = 76,     // a place of the Fishing Tourney (packet::ConventionPacket)
    PACKET_INSECT_CONVENTION = 77,      // a place of the Bug-Off (packet::ConventionPacket)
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
    PACKET_OCCUPANCY = 93,              // a player enters or leaves a building (packet::OccupancyPacket, g_Unknown998C70)
    PACKET_WEEDING = 94,                // the weeding of the town (BsTimeBelWindow::MODE_WEED; a u32 of bits)
    PACKET_UNKNOWN_95 = 95,             // (the handler does nothing)
    // the island and the tours (IslandMgr)
    PACKET_TOUR_DATA = 96,
    PACKET_TOUR_ARRIVE = 97,
    PACKET_TOUR_DATA_ACK = 98,          // the answer to PACKET_TOUR_DATA
    PACKET_DEPART_FOR_ISLAND = 99,
    PACKET_ISLAND_ARRIVE = 100,
    PACKET_ISLAND_ARRIVED = 101,
    PACKET_SEA_DEPARTURE_DONE = 102,
    PACKET_SEA_RETURN_DONE = 103,
    PACKET_TOUR_BALLOON = 104,          // the balloons of the Balloon-Hunt Tour (BsTourBalloonMgr::Packet)
    PACKET_MANNEQUIN_OUTFIT = 105,      // the outfit of a mannequin (AcFtrMannequin::OutfitPacket)
    PACKET_RETIRE_FROM_ISLAND = 106,
    PACKET_ISLAND_TO_SEA = 107,
    PACKET_ISLAND_RETURN = 108,
    PACKET_DESIGN = 109,                // a changed design (SvMyDesign; bit 15: swapped, bit 14: reset)
    PACKET_TRIP_REQUEST = 110,
    PACKET_TRIP_SELECTED = 111,
    PACKET_TRIP_GUEST_READY = 112,
    PACKET_TRIP_GUEST_NOT_READY = 113,
    PACKET_TRIP_CANCEL_REQUEST = 114,
    PACKET_TRIP_CANCEL = 115,
    PACKET_TRIP_CANCEL_ACK = 116,       // the answer to PACKET_TRIP_CANCEL
    PACKET_TOWN_RETURN = 117,
    PACKET_SESSION_CLOSED_FOR_ISLAND = 118, // the session is closed for the island (NetGameMgr::SendSessionClosed)
    PACKET_TRIP_LEAVE_ISLAND = 119,
    // the game
    PACKET_ROOM_WALLPAPER = 120,        // a new wallpaper / flooring (BsCharRoomViewMgr)
    PACKET_ROOM_FLOORING = 121,
    PACKET_UNKNOWN_122 = 122,
    PACKET_UNKNOWN_123 = 123,
    PACKET_UNKNOWN_124 = 124,
    PACKET_UNKNOWN_125 = 125,
    PACKET_UNKNOWN_126 = 126,
    PACKET_PROFILE = 127,               // the profile of a player (Mgr8B8)
    PACKET_UNKNOWN_128 = 128,
    PACKET_BOARD_MESSAGE = 129,         // a message / the index of a removed message of the bulletin board
    PACKET_BOARD_REMOVE = 130,
    PACKET_DIRECT_PLACE = 131,          // an item placed directly on a field (fgobj::DirectPlacePacket)
    PACKET_DONATION = 132,              // a donation at the ATM
};

enum SystemPacketId : u8
{
    SYSTEM_PACKET_UNKNOWN_0 = 0,        // (the handler does nothing)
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
    // the leaving of a player (LeaveMgr / IslandMgr; ConfirmLeaving, StartLeaveExchange)
    SYSTEM_PACKET_LEAVER_CONFIRMED = 17,                // from the leaving player to the host
    SYSTEM_PACKET_LEAVE_EXCHANGE = 18,                  // from the host to the guests
    SYSTEM_PACKET_LEAVER_CONFIRMED_RANDOM_MATCH = 19,
    SYSTEM_PACKET_TOUR_DATA_REQUEST = 20,               // from the host to the guests (IslandMgr::RequestTourData)
    SYSTEM_PACKET_LEAVE_CONFIRM_HOST_LEAVING = 21,      // a guest confirms that the host leaves the random match
    SYSTEM_PACKET_SAVE_READY = 22,      // SaveDemoMgr / LeaveMgr
    SYSTEM_PACKET_SAVE_DONE = 23,
    SYSTEM_PACKET_SAVE_BLOCK = 24,
    SYSTEM_PACKET_ISLAND_DATA = 25,     // the island and its map (IslandMgr)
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
