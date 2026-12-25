#include "stage/stage_Api.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsNpcMgr.h"
#include "netgame/netgame_Api.h"
#include "stage/dTransitionMgr.h"
#include "stage/stage_Extern.h"
#include "stage/stage_Tables.h"
#include "Other/dActor.h"

// the command functions of the stage definitions and their tables (file name is ours; the original compiled it
// together with stage_Api.cpp and dTransitionMgr.cpp, see cmake/multifile_groups.txt)
namespace stage {
// 0x005B74E0 (name is ours)
u32 GetFurnitureCapacity(Name name)
{
    if (name < NAME_MAX) {
        return detail::s_FurnitureCapacities[name];
    }
    return 0;
}

// 0x005B74F8 (name is ours)
bool IsOwnHouseRoom(Name name)
{
    PlayerSaveNumber player = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
    if (SvIsValidPlayerSaveNo(player) && detail::IsHouseRoomOf(player, name)) {
        return true;
    }
    return false;
}

namespace {
// the actors of a stage (command 1)
// 0x005B7588
bool CreateActors(const Command* command)
{
    if (command == NULL) {
        return false;
    }
    const ActorEntry* entries = static_cast<const ActorEntry*>(command->data);
    for (s32 i = 0; i < command->count; i++) {
        const ActorEntry& entry = entries[i];
        nn::math::VEC3_ position = entry.position;
        math::Angle16Vec3 rotation = entry.rotation;
        if (Actor::Create(static_cast<ProcName>(entry.name), s_pParent, entry.arg, &position, &rotation) == NULL) {
            return false;
        }
    }
    return true;
}

// the special NPCs of a stage (command 3)
// 0x005B7564
bool CreateSpecialNpcs(const Command* command)
{
    if (command != NULL && BsNpcMgr::s_pInstance != NULL) {
        return BsNpcMgr::s_pInstance->CreateSpecialNpcs(command);
    }
    return false;
}

// moves the position to the side (along the X axis turned by the rotation)
inline void AddArrivalOffset(nn::math::VEC3_* position, const math::Angle16Vec3& rotation, f32 side)
{
    nn::math::VEC3_ offset;
    offset.x = side;
    offset.y = 0.0f;
    offset.z = 0.0f;
    RotateY(&offset, rotation.y);
    position->x += offset.x;
    position->y += offset.y;
    position->z += offset.z;
}

// places the player (command 2): at the start of the transition, or else at the start of the stage definition; in a
// multiplayer game the players stand side by side
// 0x005B7634
bool PlacePlayer(const Command* command)
{
    if (command == NULL) {
        return false;
    }
    const PlayerStart* start = static_cast<const PlayerStart*>(command->data);
    if (start == NULL) {
        return false;
    }
    nn::math::VEC3_ position = start->position;
    math::Angle16Vec3 rotation = start->rotation;
    u32 action = start->action;
    if (!s_TransitionMgr.m_IsWithoutPosition) {
        position = s_TransitionMgr.m_Position;
        math::Angle16Vec3 transitionRotation = s_TransitionMgr.m_Rotation;
        rotation = transitionRotation;
        action = s_TransitionMgr.m_Action;
    }
    Name current = s_Current;
    Name previous = s_Previous;
    if (netgame::IsMultiplePlayer()) {
        if (action == PLAYER_ACTION_EXIT_CONNECTION_WALK_SLOW || action == PLAYER_ACTION_EXIT_CONNECTION_WALK ||
            action == PLAYER_ACTION_EXIT_CONNECTION_RUN || action == PLAYER_ACTION_EXIT_CONNECTION_STAIR_UP ||
            action == PLAYER_ACTION_EXIT_CONNECTION_STAIR_DOWN) {
            u32 player = netgame::GetMyPlayerNo() & 3;
            if (current == NAME_TOUR_DESK) {
                if (previous == NAME_LOBBY_ISLAND) {
                    // 0x0088AC18
                    const f32 offsets[] = {-16.0f, 16.0f, -48.0f, 48.0f};
                    AddArrivalOffset(&position, rotation, offsets[player]);
                }
            } else if (current == NAME_DOWNTOWN || IsKind(KIND_TRAIN_STATION_ENVIRONMENT, current)) {
                // 0x0088AC28
                const f32 offsets[] = {-16.0f, 16.0f, -48.0f, 48.0f};
                AddArrivalOffset(&position, rotation, offsets[player]);
            } else if (IsKind(KIND_OUTDOOR, current)) {
                // 0x0088AC38
                const f32 offsets[] = {10.0f, -10.0f, 30.0f, -30.0f};
                AddArrivalOffset(&position, rotation, offsets[player]);
            } else if (IsKind(KIND_PLAYER_HOUSE, current) && (action == PLAYER_ACTION_EXIT_CONNECTION_STAIR_UP ||
                                                               action == PLAYER_ACTION_EXIT_CONNECTION_STAIR_DOWN)) {
                // 0x0088AC48
                const f32 offsets[] = {0.0f, -0.5f, 0.5f, 1.0f};
                AddArrivalOffset(&position, rotation, offsets[player]);
            } else if (IsKind(KIND_RV_CAR_ENVIRONMENT, current)) {
                // 0x0088AC58
                const f32 offsets[] = {0.0f, -0.5f, 0.5f, 1.0f};
                AddArrivalOffset(&position, rotation, offsets[player]);
            } else {
                // 0x0088AC68
                const f32 offsets[] = {8.0f, -8.0f, 17.0f, -17.0f};
                AddArrivalOffset(&position, rotation, offsets[player]);
            }
        }
    }
    if (!PlayerSetStart(netgame::PLAYER_NO_MY_NO, &position, &rotation, action, 0)) {
        return false;
    }
    if (current == NAME_VILLAGE && previous == NAME_DOWNTOWN && action == PLAYER_ACTION_EXIT_CONNECTION_RUN) {
        PlayerSetArrivalType(PLAYER_ARRIVAL_DOWNTOWN);
    }
    return true;
}

} // namespace

// the command functions of the stages
// 0x0095888C
CommandFunc detail::s_BuildFunctions[] = {detail::CreateProcesses, CreateActors, NULL, CreateSpecialNpcs};
// 0x0095889C
CommandFunc detail::s_MiniGame0Functions[] = {detail::CreateProcesses, CreateActors, NULL, CreateSpecialNpcs};
// 0x009588AC
CommandFunc detail::s_MiniGame1Functions[] = {detail::CreateProcesses, CreateActors, NULL, CreateSpecialNpcs};
// 0x0088AC78
const CommandFunc detail::s_PlayerFunctions[] = {NULL, NULL, PlacePlayer, NULL};
} // namespace stage
