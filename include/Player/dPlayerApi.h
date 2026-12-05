#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"

// the save slot of a player (names after libgarden)
enum PlayerSaveNumber : u8
{
    PLAYER_SAVE_NUMBER_VILLAGE_PLAYER_0 = 0,
    PLAYER_SAVE_NUMBER_VILLAGE_PLAYER_1 = 1,
    PLAYER_SAVE_NUMBER_VILLAGE_PLAYER_2 = 2,
    PLAYER_SAVE_NUMBER_VILLAGE_PLAYER_3 = 3,
    PLAYER_SAVE_NUMBER_NET_PLAYER_SLOT_0 = 4,
    PLAYER_SAVE_NUMBER_NET_PLAYER_SLOT_1 = 5,
    PLAYER_SAVE_NUMBER_NET_PLAYER_SLOT_2 = 6,
    PLAYER_SAVE_NUMBER_NET_PLAYER_SLOT_3 = 7,
    PLAYER_SAVE_NUMBER_INVALID = 8,
};

// the access functions of the players (game code)
// the unit of the player (false without it; meaning of the last argument unknown)
bool PlayerGetPosition(long& x, long& z, netgame::PlayerNo player, bool unknown); // 0x005C13AC | libgarden [tier A]
// the position the cameras follow (NULL without a player)
const nn::math::VEC3* PlayerGetPositionForCamera(); // 0x005C3238 | libgarden [tier A]
const PlayerState* PlayerGetState(netgame::PlayerNo player); // 0x005C3DDC | libgarden [tier A]
AcPlayer* PlayerGetActor(netgame::PlayerNo, bool); // 0x005C3EA0 | libgarden [tier A]
