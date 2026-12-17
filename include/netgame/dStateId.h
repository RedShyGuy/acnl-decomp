#pragma once

#include "decomp.h"

namespace netgame {

// The ids of the netgame states (PacketQueue::s_StateSizes; the init and update functions of each state are in
// src/netgame/dStateFunctions.cpp). Names are ours, after the owners of the values.
enum StateId
{
    STATE_UNKNOWN_0 = 0,             // 2 bytes (empty init and update functions)
    STATE_PLAYER_FIRST = 1,          // PlayerNetState of player 0..3 (s_PlayerStates)
    STATE_PLAYER_ACTION_FIRST = 5,   // PlayerState::action of player 0..3 (s_PlayerActionStates)
    STATE_NPC_RECORD_FIRST = 9,      // NpcNetPacketMgr::Record 0..62
    STATE_INSECT_FIRST = 72,         // BsInsectFieldMgr::NetInsectState 0..11
    STATE_FISH_FIRST = 84,           // BsFishFieldMgr::NetFishState 0..7
    STATE_COCKROACH_FIRST = 92,      // BsCockroachMgr::NetState 0..47
    STATE_CHAT_FIRST = 140,          // BsBalloonChat::StoredChatState of player 0..3
    STATE_TIME_BEL_WINDOW = 144,     // BsTimeBelWindow::Packet
    STATE_UNKNOWN_145 = 145,         // 1 byte each (no init function; probably set by the CRO modules)
    STATE_UNKNOWN_146 = 146,
    STATE_UNKNOWN_147 = 147,
    STATE_UNKNOWN_148 = 148,
    STATE_DONATION_BOX = 149,        // 1 byte: the player talking to the donation box + 1 (DonationBoxTalkRecept)
    STATE_NUM = 150,
};

} // namespace netgame
