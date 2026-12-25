#pragma once

#include "stage/stage_Api.h"

// the tables of the stage code (names are ours; in their own file, so that GCC does not fold their values into the code)
namespace stage {
namespace detail {
extern const u32 s_Kinds[NAME_MAX];
// the furniture of a stage at most (BsFtrMgr)
extern const u32 s_FurnitureCapacities[NAME_MAX];
// the structure of a stage on the field (a StructureId; STRUCTURE_EMPTY_SPACE: none)
extern const u8 s_Structures[NAME_MAX];
extern const u8 s_LightKinds[NAME_MAX];
// the sound groups (GroupID) and the environment sounds (SeID: the walking sounds SE_ACT_WALK_L_*;
// nw::snd::SoundArchive::INVALID_ID: none) of the stages
extern const u32 s_SoundGroups[NAME_MAX];
extern const u32 s_EnvironmentSounds[NAME_MAX];
// the rooms of the four player houses
extern const u8 s_HouseRooms[4][6];
// the game stages of the island and their result stages
extern const u8 s_IslandGames[12];
extern const u8 s_IslandGameResults[12];

// the command functions of the stage definitions (stage_Command.cpp, which the original compiled together with
// stage_Api.cpp and dTransitionMgr.cpp: its tables lie behind s_Names in their block of data)
bool CreateProcesses(const Command* command); // 0x005B4950
extern CommandFunc s_BuildFunctions[4];
extern CommandFunc s_MiniGame0Functions[4];
extern CommandFunc s_MiniGame1Functions[4];
// only the player of a stage definition
extern const CommandFunc s_PlayerFunctions[4];

// whether the stage is one of the rooms of the house of the village player
inline bool IsHouseRoomOf(u8 player, Name name)
{
    for (s32 i = 0; i < 6; i += 2) {
        if (detail::s_HouseRooms[player][i] == name || detail::s_HouseRooms[player][i + 1] == name) {
            return true;
        }
    }
    return false;
}
} // namespace detail
} // namespace stage
