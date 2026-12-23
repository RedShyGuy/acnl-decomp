#pragma once

#include "decomp.h"
#include "Other/dBitFlag11.h"
#include "Other/dBitFlag7.h"
#include "Player/dPlayerAction.h"
#include "Sv/dSvFgName.h"

// The state of a player as the other machines get it (layout and names after libgarden; only what the decompiled code
// reads is typed, the action data is raw).
#pragma pack(push, 1)
struct PlayerState
{
    // the bits of flags (names after libgarden; bit 4 and 8..10 are unknown)
    enum Flag
    {
        FLAG_RETRIEVE_TOOL = 0,
        FLAG_THINK_2 = 1,
        FLAG_MOVING = 2,
        FLAG_PUSHED_BY_COLLISION = 3,
        FLAG_UNKNOWN_4 = 4, // AcPlayer::ApplyMove: the movement test hit mask 15 or the position was reset
        FLAG_SWIMMING = 5,
        FLAG_SITTING_BOAT = 6,
        FLAG_SIT_SLEEP = 7,
        FLAG_UNKNOWN_9 = 9, // DoAction: its third argument for a controlled player
        FLAG_UNKNOWN_10 = 10, // AcPlayer::Func64E4AC (swimming, animation 15..17)
    };
    // the bits of flags2 (names after libgarden)
    enum Flag2
    {
        FLAG2_SITTING = 0,
        FLAG2_SITTING_STRC = 1,
        FLAG2_SITTING_OTHER = 2,
        FLAG2_DIALOG = 3,
        FLAG2_UNKNOWN_4 = 4,
        FLAG2_SLEEPING = 5,
        FLAG2_UNKNOWN_6 = 6,
    };

    u8 stage;        // 0x00 stage::Name
    u8 actionName;   // 0x01 PlayerAction::Name
    PlayerAction::CompactXZ position; // 0x02
    u16 rotation;    // 0x06 the rotation around y
    u8 counter;      // 0x08
    BitFlag11 flags; // 0x09 (bits 0..10 of libgarden's flags)
    BitFlag7 flags2; // 0x0B (bits 16..22 of libgarden's flags)
    s8 chairDist;    // 0x0C
    u8 pad;          // 0x0D
    // the raw data of the action (the type, for its size)
    typedef u32 ActionData[6];

    ActionData action; // 0x0E (libgarden: PlayerAction; raw)

    // the action data as the struct of the action (PlayerAction*)
    template <typename T>
    T* GetActionData()
    {
        return reinterpret_cast<T*>(action);
    }
    template <typename T>
    const T* GetActionData() const
    {
        return reinterpret_cast<const T*>(action);
    }
};
#pragma pack(pop)
ASSERT_SIZE(PlayerState, 0x26);

// The value of the netgame states s_PlayerStates (netgame::STATE_PLAYER_FIRST + player): PlayerState up to chairDist
// (name is ours; PlayerGetState copies it into the PlayerState)
#pragma pack(push, 1)
struct PlayerNetState
{
    // the stage of a state that no player has set yet (not a stage::Name)
    static const u8 STAGE_NOT_SET = 0xFF;

    u8 stage;        // 0x00 stage::Name
    u8 actionName;   // 0x01 PlayerAction::Name
    PlayerAction::CompactXZ position; // 0x02
    u16 rotation;    // 0x06
    u8 counter;      // 0x08
    BitFlag11 flags; // 0x09
    BitFlag7 flags2; // 0x0B
    s8 chairDist;    // 0x0C
};
#pragma pack(pop)
ASSERT_SIZE(PlayerNetState, 0xD);
ASSERT_SIZE(PlayerState::ActionData, 0x18);

// the action data of PlayerState::action for PlayerAction::SUPER_MUSHROOM (names are ours)
struct PlayerActionSuperMushroom
{
    u8 isRestAfter; // 0x0 1: StartRest at the end (the other players: PlayWaitAnim), else THINK
                    // (PlayMenuThinkAnim; 0 after a famous mushroom)
};

// the action data of PlayerState::action for PlayerAction::MENU_SHOW_OFF (names are ours)
#pragma pack(push, 1)
struct PlayerActionMenuShowOff
{
    u32 item;        // 0x0 SvFgName (copied as a word)
    u8 cameraAngle;  // 0x4 the angle y of the camera (its high byte)
    u8 isDone;       // 0x5 (the controlled player) the animation finished (AcPlayer::UpdateMenuShowOff)
};
#pragma pack(pop)
ASSERT_SIZE(PlayerActionMenuShowOff, 0x6);

// the action data of PlayerState::action for PlayerAction::EAT_ITEM and EAT_EVENT_ITEM (names are ours)
#pragma pack(push, 1)
struct PlayerActionEatItem
{
    // the way of eating = the index of AcPlayer::s_EatAnims (names are ours, after the animations)
    enum Kind
    {
        KIND_EAT_1 = 0,      // MENU_EAT_1
        KIND_EAT_2 = 1,      // MENU_EAT_2 (GetItemEatKind of the item is 2; with SE_ACT_FEEL_DELICIOUS)
        KIND_EVENT_ITEM = 2, // MENU_EAT_3: a fortune cookie, an egg or a fortune of Katrina (EAT_EVENT_ITEM, with a fanfare)
    };

    // (the items are copied as words, like a raw SvFgName)
    u32 item;        // 0x0 SvFgName
    u32 result;      // 0x4 SvFgName: what eating the item gives (a fortune, a ticket or candy; else empty)
    u8 unknown8;     // 0x8
    u8 kind;         // 0x9 Kind
    u8 cameraAngle;  // 0xA the angle y of the camera (its high byte)
};
#pragma pack(pop)
ASSERT_SIZE(PlayerActionEatItem, 0xB);
