#pragma once

#include "decomp.h"
#include "Ac/dAcPlayer.h"

// a value of the action data in 1/4096 (rounded; name is ours)
class AcPlayer::ActionFixed
{
public:
    void Set(f32 value); // 0x005D4C50
    f32 Get() const { return static_cast<f32>(m_Value) * (1.0f / 4096.0f); }

    s32 m_Value; // 0x0
};

// the action data of PlayerState::action for PlayerAction::SWIM_FAST (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionSwimFast
{
    u8 unknown0;       // 0x0
    ActionFixed frame; // 0x1
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionSwimFast, 0x5);

// the action data for PlayerAction::FTR_BED_LIEDOWN (names are ours)
struct AcPlayer::ActionFtrBedLiedown
{
    ActionPosition position; // 0x0
    u8 angle;                // 0x4 the high byte of the angle
    u8 unknown5;             // 0x5
    u8 unknown6;             // 0x6
};
ASSERT_SIZE(AcPlayer::ActionFtrBedLiedown, 0x8);

// the action data for PlayerAction::FTR_BED_STANDUP (names are ours)
struct AcPlayer::ActionFtrBedStandup
{
    ActionPosition position; // 0x0
    u8 angle;                // 0x4 the high byte of the angle
    u8 unknown5;             // 0x5
    u8 unknown6;             // 0x6
    u8 unknown7;             // 0x7
};
ASSERT_SIZE(AcPlayer::ActionFtrBedStandup, 0x8);

// the action data for PlayerAction::PICK_UP_MAIN (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionPickUpMain
{
    u32 item;                // 0x0 SvFgName (copied as a word)
    s8 x;                    // 0x4 the unit of the item
    s8 z;                    // 0x5
    u8 layer;                // 0x6
    u8 unknown7;             // 0x7 the fgobj::PlaceType of the request (PICK_UP_WAIT; 2: PUT_AWAY_FAIL after it)
    u8 unknown8;             // 0x8
    ActionPosition position; // 0x9 where the player stands
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionPickUpMain, 0xD);

// the action data for PlayerAction::PICK_UP_SHOW_OFF (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionPickUpShowOff
{
    u32 item;                // 0x0 SvFgName (copied as a word; SvFgName::GetPickedItem)
    s8 x;                    // 0x4 the unit of the item
    s8 z;                    // 0x5
    u8 placeType;            // 0x6 fgobj::PlaceType (PICK_UP_SPECIAL..PICK_UP_SPECIAL_RELEASE)
    ActionPosition position; // 0x7 where the player stands
    u8 angle;                // 0xB (BeginPickUpShowOff, the own player) the high byte of the camera angle: the player
                             //     turns to it
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionPickUpShowOff, 0xC);

// the action data for PlayerAction::SCOOP_WAIT (names are ours)
struct AcPlayer::ActionScoopWait
{
    s8 x;         // 0x0 the unit of the swing
    s8 z;         // 0x1
    u8 placeType; // 0x2 fgobj::PlaceType of the result of the place request (UpdateScoopWait)
};
ASSERT_SIZE(AcPlayer::ActionScoopWait, 0x3);

// the action data for PlayerAction::SCOOP_HIT (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionScoopHit
{
    s8 x;                            // 0x0 the unit of the swing
    s8 z;                            // 0x1
    bool isHard;                     // 0x2 the spark and SE_ACT_SCOOP_HIT_HARD, a large fg object is swung
                                     //     (SwingLargeFgAt); else SE_ACT_SCOOP_HIT_SOFT and SwayFgAtUnit (UpdateScoopReady: 1)
    bool isPlaceAction;              // 0x3 ProcessScoopHit: StartPlaceActionAtEntry
    ActionPosition stepBackPosition; // 0x4 (BeginScoopHit) 8 behind the player: the player steps back to it
    ActionPosition playerPosition;   // 0x8 (BeginScoopHit) the position of the player
    bool isBreakRock;                // 0xC once SvPlayerFlags::unk_0x25_0 (off the Ore-Hunter Tour) the announcement
                                     //     SYS_PLAYER_ROCK_BROKE_SOMETHING_INSIDE
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionScoopHit, 0xD);

// the action data for PlayerAction::SCOOP_DESTROY_SNOWBALL (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionScoopDestroySnowball
{
    u8 hitKind;                    // 0x0 ScoopWork::hitKind
    u32 hitValue;                  // 0x1 ScoopWork::hitValue (the index of the snowball for BsSnowBallMgr)
    ActionPosition stepPosition;   // 0x5 (BeginScoopDestroySnowball) 8 behind the player
    ActionPosition playerPosition; // 0x9 (BeginScoopDestroySnowball) the position of the player
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionScoopDestroySnowball, 0xD);

// the action data for PlayerAction::PULL_MAIN (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionPullMain
{
    u32 item;                // 0x0 SvFgName (copied as a word)
    s8 x;                    // 0x4 the unit of the item
    s8 z;                    // 0x5
    ActionPosition position; // 0x6 where the player stands
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionPullMain, 0xA);

// the action data for PlayerAction::BARBER_CHANGE_APPEARANCE (names are ours; out of range: unchanged)
#pragma pack(push, 1)
struct AcPlayer::ActionBarberChangeAppearance
{
    s8 hairStyle; // 0x0
    s8 hairColor; // 0x1
    s8 eyeColor;  // 0x2
    u32 item;     // 0x3 SvFgName (copied as a word): the hat (the Mii mask changes the face)
    u8 unknown7;  // 0x7 (StartBarberChangeAppearance)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionBarberChangeAppearance, 0x8);

// the action data for PlayerAction::CHANGE_EQUIP_SANTA_BAG (names are ours)
struct AcPlayer::ActionChangeEquipSantaBag
{
    u8 isEquip; // 0x0 the bag goes into the hand (else it is put away)
    u8 endMode; // 0x1 EndMode (the own player: from BeginChangeEquipSantaBag)
};
ASSERT_SIZE(AcPlayer::ActionChangeEquipSantaBag, 0x2);

// the action data for PlayerAction::USE_MEDICINE (names are ours)
struct AcPlayer::ActionUseMedicine
{
    u8 isCured;     // 0x0 the bee sting is cured (BsMenuItem passes 1)
    u8 cameraAngle; // 0x1 the high byte of the camera angle (the own player; the player turns to it with flag 24)
    u8 endMode;     // 0x2 EndMode (the own player: from BeginUseMedicine)
};
ASSERT_SIZE(AcPlayer::ActionUseMedicine, 0x3);

// the action data for PlayerAction::TRANSACTION_PUTAWAY (names are ours)
struct AcPlayer::ActionTransactionPutaway
{
    u8 kind;        // 0x0 the row of s_TransactionAnims (4 and above: 0)
    u8 isTalkAfter; // 0x1 TALK follows (else the normal wait)
};
ASSERT_SIZE(AcPlayer::ActionTransactionPutaway, 0x2);

// the action data for PlayerAction::BARBER_RESTORE_OUTFIT (names are ours): the hat and the accessory go back on
struct AcPlayer::ActionBarberRestoreOutfit
{
    u32 hat;       // 0x0 SvFgName (copied as a word)
    u32 accessory; // 0x4 SvFgName (copied as a word)
};
ASSERT_SIZE(AcPlayer::ActionBarberRestoreOutfit, 0x8);

// the action data for PlayerAction::HALLOWEEN_CHANGE (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionHalloweenChange
{
    u32 item;   // 0x0 SvFgName (copied as a word): the costume part
    u8 slot;    // 0x4 SvPlayerOutfit::Slot it is put on as (SLOT_NUM and above: nothing)
    u8 isRest;  // 0x5 the own player rests afterwards (else TALK)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionHalloweenChange, 0x6);

// the action data for PlayerAction::CHANGE_OUTFIT_INDOOR_THINK (names are ours; the player takes the outfit of a
// mannequin of the house)
struct AcPlayer::ActionChangeOutfitIndoorThink
{
    u8 mannequin; // 0x0 the index in SvPlayer::mannequins (4 and above: nothing)
    u8 unknown1;  // 0x1 (the flag of Func27B318)
};
ASSERT_SIZE(AcPlayer::ActionChangeOutfitIndoorThink, 0x2);

// the action data for PlayerAction::TRANSACTION_RECEIVE_2 (names are ours)
struct AcPlayer::ActionTransactionReceive2
{
    u8 kind; // 0x0 the row of s_TransactionAnims (4 and above: 0)
};
ASSERT_SIZE(AcPlayer::ActionTransactionReceive2, 0x1);

// the action data for PlayerAction::TRANSACTION_RECEIVE_1 (names are ours)
struct AcPlayer::ActionTransactionReceive
{
    ActionPosition position; // 0x0 where the player walks to
    u8 kind;                 // 0x4 the row of s_TransactionAnims (4 and above: 0)
    u8 angle;                // 0x5 the high byte of the angle the player turns to there
};
ASSERT_SIZE(AcPlayer::ActionTransactionReceive, 0x6);

// the action data for PlayerAction::SLINGSHOT_SHOOT_END (names are ours)
struct AcPlayer::ActionSlingshotShootEnd
{
    u8 isTurn; // 0x0 the player keeps turning away from the camera
};
ASSERT_SIZE(AcPlayer::ActionSlingshotShootEnd, 0x1);

// the action data for PlayerAction::HAMMER_FAIL (names are ours)
struct AcPlayer::ActionHammerFail
{
    ActionPosition position; // 0x0
    u8 angle;                // 0x4 the high byte of the angle
};
ASSERT_SIZE(AcPlayer::ActionHammerFail, 0x6);

// the action data for PlayerAction::TRANSACTION_* (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionTransaction
{
    u8 kind;  // 0x0 the row of s_TransactionAnims (4 and above: 0)
    u32 item; // 0x1 SvFgName (copied as a word)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionTransaction, 0x5);

// the action data for PlayerAction::PUT_AWAY_FAIL (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionPutAwayFail
{
    u8 message;              // 0x0 the number of the SYS_Player message first (0: none; UpdatePickUpMain: SYS_PLAYER_POCKETS_FULL_SWAP)
    u32 item;                // 0x1 SvFgName (copied as a word)
    u8 mode;                 // 0x5 the menu: 0 OpenItemChangeThrowSwap, 1 OpenItemChangePending, else by the kind
    ActionPosition position; // 0x6
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionPutAwayFail, 0xA);

// the action data for PlayerAction::PUT_AWAY (names are ours): the item goes from the hand into the pockets
#pragma pack(push, 1)
struct AcPlayer::ActionPutAway
{
    // what the own player does when the animation has ended (the other players: the matching wait animation)
    enum Next : u8
    {
        NEXT_FAIL = 0,  // PUT_AWAY_FAIL with the item, the mode and the position (the pockets are full)
        NEXT_WAIT = 1,  // the normal wait (StartIdleOrRetrieveTool)
        NEXT_SWIM = 2,  // SWIM_SLOW
        NEXT_THINK = 3, // THINK
    };

    u32 item;                // 0x0 SvFgName (copied as a word)
    u16 anim;                // 0x4 HumanAnimName of the putting away
    u8 next;                 // 0x6 Next
    u8 isPutIntoPockets;     // 0x7 the item goes into the pockets (at the end of the animation, else in EndPutAway)
    u8 mode;                 // 0x8 ActionPutAwayFail::mode (0 and 1: the last argument of MoveItemToHand is 1)
    ActionPosition position; // 0x9 the position of the item (StartPutAway: rounded towards zero)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionPutAway, 0xD);

// the action data for PlayerAction::TOOL_PUTAWAY_FULL (names are ours): the tool cannot be put away, the pockets are
// full; it is put away, a message comes, then the tool is taken out again
struct AcPlayer::ActionToolPutawayFull
{
    enum Phase : u8
    {
        PHASE_PUT_AWAY = 0, // the putting away (the tool shrinks until frame 9), then the message
        PHASE_MESSAGE = 1,  // until the message is closed
        PHASE_TAKE_OUT = 2, // the tool comes out again (it grows), then IDLE
    };

    u8 phase; // 0x0 Phase (the own player)
};
ASSERT_SIZE(AcPlayer::ActionToolPutawayFull, 0x1);

// the action data for PlayerAction::ROD_CATCH (names are ours)
struct AcPlayer::ActionRodCatch
{
    ActionPosition position; // 0x0 the float
    u32 item;                // 0x4 SvFgName (copied as a word)
};
ASSERT_SIZE(AcPlayer::ActionRodCatch, 0x8);

// the action data for PlayerAction::DIVE_END (names are ours)
struct AcPlayer::ActionDiveEnd
{
    u32 item;              // 0x0 SvFgName (copied as a word; the caught item)
    ActionFixed unknown4;  // 0x4 (BeginDiveEnd without data: 1.0)
    u8 unknown8;           // 0x8 (0 without an item)
};
ASSERT_SIZE(AcPlayer::ActionDiveEnd, 0xC);

// the action data for PlayerAction::NET_CATCH (names are ours)
struct AcPlayer::ActionNetCatch
{
    u32 item;         // 0x0 SvFgName (copied as a word)
    u8 isPocketsFull;   // 0x4 (UpdateNetSwing: AcPlayer::IsPocketsFull)
    u8 isAllBugsCaught; // 0x5 the message adds SYS_GET_INSECT_ALL_BUGS_CAUGHT_1/2 (name after the message)
    u8 isEncyclopedia;  // 0x6 the message adds SYS_GET_INSECT_ENCYCLOPEDIA (name after the message)
    u8 isAnimFinished;  // 0x7 (UpdateNetCatch each frame)
};
ASSERT_SIZE(AcPlayer::ActionNetCatch, 0x8);

// the action data for PlayerAction::ROD_CAUGHT (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionRodCaught
{
    u32 item;                // 0x0 SvFgName (copied as a word)
    u8 isPocketsFull;        // 0x4
    ActionPosition position; // 0x5 (for the putaway after the message)
    u8 isAllFishCaught;      // 0x9 the message adds SYS_GET_FISH_ALL_FISH_CAUGHT_1/2 (name after the message)
    u8 isEncyclopedia;       // 0xA the message adds SYS_GET_FISH_ENCYCLOPEDIA (name after the message)
    u8 isAnimFinished;       // 0xB (UpdateRodCaught each frame)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionRodCaught, 0xC);

// the action data for PlayerAction::DIVE_CATCH (names are ours)
struct AcPlayer::ActionDiveCatch
{
    u32 item;          // 0x0 SvFgName (copied as a word)
    u8 isPocketsFull;  // 0x4 (UpdateDiveEnd: AcPlayer::IsPocketsFull)
    u8 isAllCaught;    // 0x5 the catch completed the sea creatures (SYS_GET_DIVING_ALL_CAUGHT_1/2)
    u8 canSwap;        // 0x6 a fish or sea creature is in the pockets (full pockets: offer a swap)
    u8 isEncyclopedia; // 0x7 the catch is new in the encyclopedia (SYS_GET_DIVING_ENCYCLOPEDIA)
    u8 isAnimFinished; // 0x8 (UpdateDiveCatch: SWIM_GET_1 finished; BeginDiveCatch of another console starts at
                       // SWIM_GET_WAIT_1)
};
ASSERT_SIZE(AcPlayer::ActionDiveCatch, 0xC);

// the action data for PlayerAction::FTR_BED_FAIL (names are ours)
struct AcPlayer::ActionFtrBedFail
{
    u8 unknown0; // 0x0 (UpdateFtrBedSleep: 1 for the input 2, 0 for 4)
    u8 unknown1; // 0x1 (UpdateFtrBedSleep: 1)
};
ASSERT_SIZE(AcPlayer::ActionFtrBedFail, 0x2);

// the action data for PlayerAction::FTR_BED_TURN_PREPARE, FTR_BED_STANDUP_PREPARE and FTR_BED_LIEDOWN_PREPARE (names
// are ours)
struct AcPlayer::ActionFtrBedPrepare
{
    ActionPosition position; // 0x0
    u8 angle;                // 0x4 the high byte of the angle
    u8 unknown5;             // 0x5 (UpdateFtrBedSleep: 1 for the input 2, 0 for 4)
};
ASSERT_SIZE(AcPlayer::ActionFtrBedPrepare, 0x6);

// the action data for PlayerAction::DOOR_EXIT (names are ours)
struct AcPlayer::ActionDoorExit
{
    u8 unknown0; // 0x0
    u8 unknown1; // 0x1
};
ASSERT_SIZE(AcPlayer::ActionDoorExit, 0x2);

// the action data for PlayerAction::MOVE_FTR (names are ours)
struct AcPlayer::ActionMoveFtr
{
    ActionPosition position; // 0x0
    u8 angle;                // 0x4 the high byte of the angle
};
ASSERT_SIZE(AcPlayer::ActionMoveFtr, 0x6);

// the action data for PlayerAction::THROW_INSECTFISH (names are ours)
struct AcPlayer::ActionThrowInsectfish
{
    u32 item;                // 0x0 SvFgName (copied as a word)
    ActionPosition position; // 0x4
    u8 unknown8;             // 0x8 (StartThrowInsectfish leaves it)
    u8 unknown9;             // 0x9 (1: THINK after it)
    u8 unknown10;            // 0xA
};
ASSERT_SIZE(AcPlayer::ActionThrowInsectfish, 0xC);

// the action data for PlayerAction::NET_CATCH_PUTAWAY (names are ours)
struct AcPlayer::ActionNetCatchPutaway
{
    u32 item;                // 0x0 SvFgName (copied as a word)
    u8 unknown4;             // 0x4
    u8 unknown5;             // 0x5
    ActionPosition position; // 0x6
    u8 unknown10;            // 0xA (StartNetCatchPutaway: 0)
};
ASSERT_SIZE(AcPlayer::ActionNetCatchPutaway, 0xC);

// the action data for PlayerAction::APPROACH_DOOR (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionApproachDoor
{
    ActionPosition position; // 0x0
    // what the player does at the door (UpdateApproachDoor; names are ours)
    enum Next
    {
        NEXT_TALK = 0,      // PlayerAction::TALK
        NEXT_WAIT = 1,      // PlayerAction::WAIT (also for the values from 5 on)
        NEXT_UNKNOWN_2 = 2, // StartDoorEnter(0, ..., 1)
        NEXT_UNKNOWN_3 = 3, // StartDoorEnter(1, ..., 1), then StartDoorEnter(1, ..., 0) (no break in the original)
        NEXT_UNKNOWN_4 = 4, // StartDoorEnter(1, ..., 0)
    };

    math::Angle16 angle;     // 0x4 (only with hasAngle)
    u8 walkKind;             // 0x6 AcPlayer::WalkKind
    u8 next;                 // 0x7 Next
    u8 hasAngle;             // 0x8
    ActionFixed frame;       // 0x9
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionApproachDoor, 0xD);

// the action data for PlayerAction::MESSAGE (names are ours)
struct AcPlayer::ActionMessage
{
    u8 file;       // 0x0 AnnouncementFile
    u8 message;    // 0x1 the number of the message in file (BeginMessage clears it after the request)
    s16 target[3]; // 0x2 where the player looks during the message (in 1/4)
};
ASSERT_SIZE(AcPlayer::ActionMessage, 0x8);

// the action data for PlayerAction::WAIT_NPC (names are ours)
struct AcPlayer::ActionWaitNpc
{
    math::Angle16 angle; // 0x0 the angle the player turns to
    s8 turnDivisor;      // 0x2 the divisor of TurnTo
    u8 unknown3;         // 0x3 (after the turn: WAIT if set, else TALK)
    u8 unknown4;         // 0x4
    u8 unknown5;         // 0x5 (StartWaitNpc: 0)
};
ASSERT_SIZE(AcPlayer::ActionWaitNpc, 0x6);

// the action data for PlayerAction::DIG_OUT_ITEM (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionDigOutItem
{
    // kind (by the place type of the result: StartDigOutItem; the names after the messages of UpdateDigOutItem, file
    // SYS_Player; the item goes back into the ground at 3, 4, 5 and 7)
    enum Kind : u8
    {
        KIND_NONE = 0,
        KIND_ITEM = 1,          // fgobj::PLACE_TYPE_DIG_ITEM
        KIND_POCKETS_FULL = 2,  // fgobj::PLACE_TYPE_UNKNOWN_15: "I can't carry anything else" (swap or bury again)
        KIND_UNKNOWN_3 = 3,     // fgobj::PLACE_TYPE_UNKNOWN_16 (Func5BC160 first): only "I dug up", then buried again
        KIND_LETTERS_FULL = 4,  // fgobj::PLACE_TYPE_UNKNOWN_17: "I can't keep anything more with my letters"
        KIND_TOWN_OWNER = 5,    // fgobj::PLACE_TYPE_UNKNOWN_18: "buried by someone who lives in this town"
        KIND_TOUR_PAIR = 6,     // fgobj::PLACE_TYPE_DIG_ITEM on isfactory::TOUR_TYPE_TREASURE_HUNT with room in the
                                // pockets: "I made a pair!"
        KIND_TOUR_NO_PAIR = 7,  // fgobj::PLACE_TYPE_UNKNOWN_19: "that's not what I'm looking for"
        KIND_NUM = 8,
    };

    s8 x;                    // 0x0 the unit of the hole
    s8 z;                    // 0x1
    u32 item;                // 0x2 SvFgName (copied as a word)
    u8 unknown6;             // 0x6 (StartDigOutItem: 0)
    u8 unknown7;             // 0x7 (StartDigOutItem: 0)
    u8 kind;                 // 0x8 Kind
    ActionPosition position; // 0x9 the position of the player
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionDigOutItem, 0xD); // (also DIG_ITEM_END)

// the action data for PlayerAction::DIG_HOLE (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionDigHole
{
    s8 x;                    // 0x0 the unit of the hole
    s8 z;                    // 0x1
    u32 item;                // 0x2 SvFgName (copied as a word; UpdateScoopWait: the stump, else SvFgName::s_Empty)
    u8 isStump;              // 0x6 HumanAnimName::SCOOP_STUMP_1 (else SCOOP_DIG_1)
    u8 isBuryAsk;            // 0x7 then PlayerAction::BURY_ASK
    u8 unknown8;             // 0x8
    ActionPosition position; // 0x9 (BeginDigHole)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionDigHole, 0xD);

// the action data for PlayerAction::POST_OPEN (names are ours)
struct AcPlayer::ActionPostOpen
{
    ActionPosition position; // 0x0
    u8 angle;                // 0x4 the high byte of the angle
    u8 isAnimDone;           // 0x5 (UpdatePostOpen of the own player: the animation ended)
};
ASSERT_SIZE(AcPlayer::ActionPostOpen, 0x6);

struct AcPlayer::ActionRodFishShow
{
    u8 angle; // 0x0 the high byte of the angle
    s8 unitX; // 0x1 the unit of the structure (EndRodFishShow)
    s8 unitZ; // 0x2
};
ASSERT_SIZE(AcPlayer::ActionRodFishShow, 0x3);

// the action data for PlayerAction::RAISE_WATERING_CAN (names are ours)
struct AcPlayer::ActionRaiseWateringCan
{
    ActionPosition position; // 0x0 where the player stands
    math::Angle16 angle;     // 0x4 the angle the player turns to
};

// the action data for PlayerAction::CHEST_OPEN (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionChestOpen
{
    u8 unknown0;             // 0x0
    ActionPosition position; // 0x1
    u8 angle;                // 0x5 the high byte of the angle
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionChestOpen, 0x6);

// the action data for PlayerAction::UNKNOWN_227 (names are ours)
struct AcPlayer::ActionUnknown227
{
    u8 unknown0; // 0x0
};

// the action data for PlayerAction::DOOR_KNOCK (names are ours)
struct AcPlayer::ActionDoorKnock
{
    s32 sound;               // 0x0 SeID of the knocking (frames 10 and 17; negative: none)
    ActionPosition position; // 0x4 where the player stands
    u8 angle;                // 0x8 the high byte of the angle (BeginDoorKnock turns to it)
    u8 isTalk : 1;           // 0x9 (the own player) then TALK, else StartDoorEnter
    u8 enterUnknown1 : 7;    //     the unknown1 of StartDoorEnter
};
ASSERT_SIZE(AcPlayer::ActionDoorKnock, 0xC);

// the action data for PlayerAction::FTR_TURN (names are ours)
struct AcPlayer::ActionFtrTurn
{
    u8 unknown0; // 0x0
};

// the action data for PlayerAction::TRAIN_WALK_BEGIN (names are ours)
struct AcPlayer::ActionTrainWalkBegin
{
    u8 unknown0; // 0x0
};

// the action data for PlayerAction::TRAIN_WALK_PAUSE (names are ours)
struct AcPlayer::ActionTrainWalkPause
{
    u8 unknown0; // 0x0
};

// the action data for PlayerAction::POST_CLOSE (names are ours)
struct AcPlayer::ActionPostClose
{
    ActionPosition position; // 0x0
    u8 angle;                // 0x4 the high byte of the angle
    u8 unknown5;             // 0x5
};
ASSERT_SIZE(AcPlayer::ActionPostClose, 0x6);

// the action data for PlayerAction::FTR_SWITCH_HIGH (names are ours; begin and update are in ModuleIndoor)
#pragma pack(push, 1)
struct AcPlayer::ActionFtrSwitchHigh
{
    s8 x;                    // 0x0 the unit of the furniture
    s8 z;                    // 0x1
    ActionPosition position; // 0x2 where the player stands
    u8 angle;                // 0x6 the high byte of the angle
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionFtrSwitchHigh, 0x7);

// the action data for PlayerAction::SHAKE_TREE_WAIT and SHAKE_TREE_MAIN (names are ours)
struct AcPlayer::ActionShakeTree
{
    s8 x;        // 0x0 the unit of the tree
    s8 z;        // 0x1
    u8 hasBees;  // 0x2 the tree has bees (fgobj::PLACE_TYPE_SHAKE_TREE_BEES; the own player at the end: INTERRUPTION
                 // instead of StartIdleOrRetrieveTool)
};
ASSERT_SIZE(AcPlayer::ActionShakeTree, 0x3);

// the action data for PlayerAction::SCOOP_FILL_HOLE and BURY_ITEM (names are ours)
struct AcPlayer::ActionScoopFillHole
{
    s8 x;                    // 0x0 the unit of the hole
    s8 z;                    // 0x1
    u8 isBury;               // 0x2 BURY_ITEM (HumanAnimName 71, else 79)
    u8 unknown3;             // 0x3
    ActionPosition position; // 0x4 (BeginScoopFillHole of the own player: where it stands)
    u8 unknown8;             // 0x8
};
ASSERT_SIZE(AcPlayer::ActionScoopFillHole, 0xA);

// the action data for PlayerAction::FORTUNE_SEIZA_1 (names are ours)
struct AcPlayer::ActionFortuneSeiza1
{
    ActionPosition position; // 0x0
    u8 angle;                // 0x4 the high byte of the angle
};
ASSERT_SIZE(AcPlayer::ActionFortuneSeiza1, 0x6);

// the action data for PlayerAction::FORTUNE_SEIZA_2 (names are ours; its Begin/Update/End are in ModuleIndoor)
struct AcPlayer::ActionFortuneSeiza2
{
    u8 unknown0; // 0x0
};

// the action data for PlayerAction::ENTER_CONNECTION_STAIR (names are ours)
struct AcPlayer::ActionEnterConnectionStair
{
    s16 target[3]; // 0x0 the position the player steps to, in quarters (x, y, z; y is taken from the field)
    u8 angle;      // 0x6 the high byte of the angle
    u8 isUp;       // 0x7 the stair goes up (HumanAnimName::STAIR_UP_1, else STAIR_DOWN_1)
};
ASSERT_SIZE(AcPlayer::ActionEnterConnectionStair, 0x8);

// the action data for PlayerAction::EXIT_CONNECTION_STAIR_UP / _DOWN (names are ours)
struct AcPlayer::ActionExitConnectionStair
{
    u8 isUp; // 0x0 the stair goes up (HumanAnimName::STAIR_UP_2, else STAIR_DOWN_2; set by the own player)
};
ASSERT_SIZE(AcPlayer::ActionExitConnectionStair, 0x1);

// the action data for PlayerAction::CEREMONY_TREE_HOLD (names are ours)
struct AcPlayer::ActionCeremonyTreeHold
{
    ActionPosition position; // 0x0 the player steps there
    u8 angle;                // 0x4 the high byte of the angle
};
ASSERT_SIZE(AcPlayer::ActionCeremonyTreeHold, 0x6);

// the action data for PlayerAction::CEREMONY_TREE_PUT (names are ours)
struct AcPlayer::ActionCeremonyTreePut
{
    ActionPosition position; // 0x0 the player steps there
    u8 angle;                // 0x4 the high byte of the angle
    u8 isNoTalk;             // 0x5 after planting the own player goes on with StartIdleOrRetrieveTool instead of TALK
};
ASSERT_SIZE(AcPlayer::ActionCeremonyTreePut, 0x6);

// the action data for PlayerAction::DOOR_EXIT_BEGIN / DOOR_EXIT_WAIT (names are ours)
struct AcPlayer::ActionDoorExitWait
{
    u8 isFromRvCar; // 0x0 the previous stage is of stage::KIND_RV_CAR_ENVIRONMENT (set by the own player)
};
ASSERT_SIZE(AcPlayer::ActionDoorExitWait, 0x1);

// the action data for PlayerAction::SLEEP (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionSleep
{
    s32 morphFrames; // 0x0 the frames of the morph into the animation in 1/4096 (only for the other players; the own
                     //     player uses 16)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionSleep, 0x4);

// the action data for PlayerAction::ANIMATION (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionAnimation
{
    u16 anim;       // 0x0 HumanAnimName::Name
    s32 se;         // 0x2 the sound at seFrame (negative: none)
    u8 seFrame;     // 0x6
    s16 frames;     // 0x7 the frames until the player returns to pose (0: the length of the animation; negative: never)
    u8 pose;        // 0x9 TalkPose after the animation
    u8 angle;       // 0xA the high byte of the angle the own player turns to
    u8 isCancelable; // 0xB the own player can leave a TALK_POSE_REST animation by input (TryInterruptByInput)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionAnimation, 0xC);

// the action data for PlayerAction::ANIMATION_LOOP (names are ours)
struct AcPlayer::ActionAnimationLoop
{
    u16 anim;        // 0x0 HumanAnimName::Name (played once)
    u16 loopAnim;    // 0x2 HumanAnimName::Name (played loopCount times after anim; HumanAnimName::COUNT and more: none)
    u8 angle;        // 0x4 the high byte of the angle the own player turns to
    u8 loopCount;    // 0x5
    u8 pose;         // 0x6 TalkPose after the animations
    u8 isCancelable; // 0x7 see ActionAnimation
};
ASSERT_SIZE(AcPlayer::ActionAnimationLoop, 0x8);

// the action data for PlayerAction::ROD_BEGIN (names are ours)
struct AcPlayer::ActionRodBegin
{
    s16 target[3];           // 0x0 a position in quarters (x, y, z)
    ActionPosition position; // 0x6
};
ASSERT_SIZE(AcPlayer::ActionRodBegin, 0xA);

// the action data for PlayerAction::TALK (names are ours)
struct AcPlayer::ActionTalk
{
    ActionPosition position; // 0x0 the player steps there (while m_Unknown5AC[2] is not 0)
    u8 isPositionSet;        // 0x4 position was taken from GetPositionAwayFromTalkNpc (only with the demo order INTERACT)
};

// the action data for PlayerAction::SIGNBOARD_WAIT: the player looks through a face-cutout board (SE_ACT_KAOHAME_BOARD;
// names are ours)
struct AcPlayer::ActionSignboardWait
{
    ActionPosition position; // 0x0 where the player stands
    u8 angle;                // 0x4 the high byte of the angle
    u8 face;                 // 0x5 1..4: the frame 0..3 of the face animations ANIM_124 / ANIM_125 (else none)
};

// the action data for PlayerAction::AUTOCAMP_DANCE (ModuleAutoCamp; names are ours)
struct AcPlayer::ActionAutocampDance
{
    ActionPosition position; // 0x0
    u8 angle;                // 0x4 the high byte of the angle
};

// the action data for PlayerAction::AUTOCAMP_HONK (ModuleIndoor; names are ours)
struct AcPlayer::ActionAutocampHonk
{
    u32 unknown0; // 0x0
    u32 unknown4; // 0x4 (ApplySvAutocampHonk passes it to AcStrcCampingCar::StartHonk)
};

// the action data for PlayerAction::CHEST_WAIT (ModuleIndoor; names are ours)
struct AcPlayer::ActionChestWait
{
    u8 unknown0; // 0x0
};

// the action data for PlayerAction::FIRE_SETOFF (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionFireSetoff
{
    u32 item; // 0x0 SvFgName (copied as a word): the sparkler or roman candle
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionFireSetoff, 0x4);

// the action data for PlayerAction::CRACKER_SETOFF (names are ours)
struct AcPlayer::ActionCrackerSetoff
{
    u8 isTalk; // 0x0 1: the own player talks afterwards (TALK), else it rests
};

// the action data for PlayerAction::FILL_HOLE_WAIT (names are ours)
struct AcPlayer::ActionFillHoleWait
{
    s8 x; // 0x0 the unit of the hole (FILL_HOLE_MAIN gets it when the place request succeeds)
    s8 z; // 0x1
};

// the action data for PlayerAction::FILL_HOLE_MAIN (names are ours)
struct AcPlayer::ActionFillHoleMain
{
    s8 x;        // 0x0 the unit of the hole
    s8 z;        // 0x1
    u8 isPattern; // 0x2 the hole is under a design (NAME_PATTERN): SE_ACT_FOOT_ERASE and PARTICLE_CG_PLY_TEAROFF
};

// the action data for PlayerAction::AXE_WAIT (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionAxeWait
{
    u8 x;           // 0x0 the unit of the swing
    u8 z;           // 0x1
    u32 item;       // 0x2 SvFgName (copied as a word; the axe)
    bool isAxeWorn; // 0x6 AxeWork::isAxeWorn
    u8 placeType;   // 0x7 PlaceType of the request of the swing (BeginAxeWait; GetPlaceRequestType)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionAxeWait, 0x8);

// the action data for PlayerAction::AXE_HIT (UpdateAxeWait, a tree is cut; names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionAxeHit
{
    s8 x;           // 0x0 the unit of the tree
    s8 z;           // 0x1
    u32 item;       // 0x2 SvFgName (copied as a word; the axe)
    bool isAxeWorn; // 0x6 the axe wore down with this swing (it becomes the held item, ProcessAxeHit)
    bool hasBees;   // 0x7 PLACE_TYPE_CUT_TREE_BEES (the action ends with PlayerAction::INTERRUPTION)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionAxeHit, 0x8);

// the action data for PlayerAction::AXE_BOUNCE (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionAxeBounce
{
    s8 x;                            // 0x0 the unit of the swing
    s8 z;                            // 0x1
    u32 item;                        // 0x2 SvFgName (copied as a word; the axe, else empty)
    ActionPosition stepBackPosition; // 0x6 (BeginAxeBounce) 8 behind the player: the player steps back to it
    ActionPosition playerPosition;   // 0xA (BeginAxeBounce) the position of the player
    u8 isHard : 1;                   // 0xE bit 0: a tree or a rock (the spark and SE_ACT_AXE_HIT_HARD); else a bush
                                     //     is swung (SwingLargeFgAt) and SE_ACT_AXE_HIT_SOFT
    u8 isAxeWorn : 1;                //     bit 1: the axe wore down (it becomes the held item, ProcessAxeBounce)
    u8 isBreakRock : 1;              //     bit 2: PLACE_TYPE_BREAK_ROCK (once SvPlayerFlags::unk_0x25_0, off the
                                     //     Ore-Hunter Tour)
    u8 isPlaceAction : 1;            //     bit 3: a coin stone or a rock (ProcessAxeBounce: StartPlaceActionAtEntry)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionAxeBounce, 0xF);

// the action data for PlayerAction::CHANGE_TOOL (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionChangeTool
{
    u32 item;    // 0x0 SvFgName (copied as a word; the new tool)
    u8 unknown4; // 0x4 (UpdateChangeTool, at the end: nonzero StartRest, else EndByMode with endMode; BeginChangeTool:
                 //     nonzero NML_EQUIP_1 and SE_SYS_REQUEST_NEXT_ITEM, else MENU_EQUIP_1)
    u8 endMode;  // 0x5 the EndMode of EndByMode at the end (not set by StartChangeTool; BeginChangeTool of the own
                 //     player: END_MODE_THINK in the demo PLAYER_THINK, else END_MODE_TALK or END_MODE_REST)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionChangeTool, 0x6);

// the action data for PlayerAction::ROD_OUT (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionRodOut
{
    // what follows when the rod is out of the water (names are ours, after the actions)
    enum Next : u8
    {
        NEXT_NONE = 0,
        NEXT_STING_MOSQUITO = 1, // PlayerAction::STING_MOSQUITO
        NEXT_STING_BEE = 2,      // PlayerAction::STING_BEE
        NEXT_FAINT_SCORPION = 3,  // PlayerAction::FAINT with ActionFaint::KIND_SCORPION
        NEXT_FAINT_TARANTULA = 4, // PlayerAction::FAINT with ActionFaint::KIND_TARANTULA
    };

    ActionPosition position; // 0x0 the float
    u8 next;                 // 0x4 Next
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionRodOut, 0x5);

// the action data for PlayerAction::JUMP (the jump into the sea; names are ours)
struct AcPlayer::ActionJump
{
    ActionPosition target; // 0x0 where the player lands in the water
    u8 angle;              // 0x4 the high byte of the angle
    u8 isLong;             // 0x5 the jump takes PLAYER_CONST_887938 instead of PLAYER_CONST_887934 frames
};
ASSERT_SIZE(AcPlayer::ActionJump, 0x6);

// the action data for PlayerAction::MEGAPHONE_FAIL (names are ours)
struct AcPlayer::ActionMegaphoneFail
{
    // why the megaphone does not work (set by BeginMegaphoneFail)
    enum Reason : u8
    {
        REASON_NONE = 0,        // the speech recognition listens (StartMicUser(0))
        REASON_WIRELESS = 1,    // SYS_PLAYER_MEGAPHONE_WIRELESS
        REASON_FEEDBACK = 2,    // SYS_PLAYER_MEGAPHONE_FEEDBACK (the microphone cannot be used)
        REASON_MAIN_STREET = 3, // SYS_PLAYER_MEGAPHONE_MAIN_STREET (stage::KIND_DOWNTOWN or KIND_EXHIBITION)
    };

    u8 reason; // 0x0 Reason
};

// the action data for PlayerAction::FG_SITDOWN_PREPARE and FG_SITDOWN (sitting down on a field object; names are ours)
struct AcPlayer::ActionFgSitdown
{
    ActionPosition position; // 0x0 the unit of the seat
    u8 angle;                // 0x4 the high byte of the angle (UpdateFgSitdown turns the player to it + 0x8000)
};
ASSERT_SIZE(AcPlayer::ActionFgSitdown, 0x6);

// the action data for PlayerAction::FG_STANDUP_WAIT (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionFgStandupWait
{
    ActionPosition seat;   // 0x0 the seat
    u8 angle;              // 0x4 the high byte of the angle of the player
    ActionPosition target; // 0x5 where the player stands up to (in front of the player)
    u8 targetAngle;        // 0x9 the high byte of the angle at the target
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionFgStandupWait, 0xA);

// the action data for PlayerAction::FG_STANDUP (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionFgStandup
{
    // the type of the place request that ended FG_STANDUP_WAIT
    enum Kind
    {
        KIND_HOLE = 0,    // fgobj::PLACE_TYPE_UNKNOWN_1F (a hole): the player falls into it
        KIND_PITFALL = 1, // fgobj::PLACE_TYPE_PITFALL: StartFallInHole at the end
        KIND_OTHER = 2,   // EndFgStandup: StartPlaceActionAtPosition at the target too
    };

    ActionPosition seat;     // 0x0 the unit of the seat (EndFgStandup: StartPlaceActionAtPosition)
    u8 unknown4;             // 0x4
    ActionPosition target;   // 0x5 where the player stands up to
    u8 angle;                // 0x9 the high byte of the angle
    u8 kind;                 // 0xA Kind
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionFgStandup, 0xB);

// the action data for PlayerAction::LEAVE_WATER (names are ours)
struct AcPlayer::ActionLeaveWater
{
    ActionPosition target; // 0x0 the position on the land
    u8 angle;              // 0x4 the high byte of the angle
};
ASSERT_SIZE(AcPlayer::ActionLeaveWater, 0x6);

// the action data for PlayerAction::DRINK (names are ours)
struct AcPlayer::ActionDrink
{
    u8 isLast; // 0x0 the last sip (4 sips taken; set by BeginDrink): the drink is used up
};

// the action data for PlayerAction::CHANGE_OUTFIT (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionChangeOutfitItem
{
    SvFgName item; // 0x0
    u8 slot;       // 0x4 SvPlayerOutfit::Slot
};

struct AcPlayer::ActionChangeOutfit
{
    ActionChangeOutfitItem items[3]; // 0x00 the new items (itemNum of them)
    u8 angle;                // 0x0F the high byte of the angle the player turns to (set by BeginChangeOutfit)
    u8 endMode : 3;          // 0x10 EndMode (set by BeginChangeOutfit)
    u8 itemNum : 2;          // 0x10
    u8 isUncounted : 1;      // 0x10 OnOutfitChanged does not count, and the action ends early
    u8 isAnimated : 1;       // 0x10 with MENU_CHANGE_1, the effects and the sound
    u8 isQuick : 1;          // 0x10 the new appearance at frame 0 (else PLAYER_CONST_887C30)
    u8 isCameraAngle;        // 0x11 BeginChangeOutfit: the angle of the camera (with ACTION_FLAG_IS_INDOOR, else 0)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionChangeOutfit, 0x12);

// the action data for PlayerAction::FTR_CHAIR_SITDOWN (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionFtrChairSitdown
{
    // the side of the seat the player sits down from (the animations CHAIR_SITDOWN_F_1/L_1/R_1)
    enum Side : u8 {
        SIDE_FRONT = 0,
        SIDE_LEFT = 1,
        SIDE_RIGHT = 2,
        SIDE_NUM = 3,
    };

    u8 side;                 // 0x0 Side (values from SIDE_NUM on count as SIDE_FRONT)
    ActionPosition position; // 0x1 the seat
    u8 angle;                // 0x5 the high byte of the angle of the seat
    u8 isStrc;               // 0x6 sets PlayerState::FLAG2_SITTING_STRC
    u8 unknown7;             // 0x7 the flag of BsFtrMgr::Func691D34
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionFtrChairSitdown, 0x8);

// the action data for PlayerAction::FTR_CHAIR_SITDOWN_ASK (names are ours): the question before sitting down on the
// seats of the Island Shack while items would be traded in
#pragma pack(push, 1)
struct AcPlayer::ActionFtrChairSitdownAsk
{
    u8 message;              // 0x0 SysPlayerLabel (SYS_PLAYER_SIT_DOWN_*)
    u8 side;                 // 0x1 ActionFtrChairSitdown::Side
    ActionPosition position; // 0x2 the seat
    u8 angle;                // 0x6 the high byte of the angle of the seat
    u8 isStrc;               // 0x7 ActionFtrChairSitdown::isStrc
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionFtrChairSitdownAsk, 0x8);

// the action data for PlayerAction::FTR_CHAIR_STANDUP (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionFtrChairStandup
{
    u8 side;                  // 0x0 ActionFtrChairSitdown::Side (the side the player stands up to)
    ActionPosition position;  // 0x1 the seat
    u8 angle;                 // 0x5 the high byte of the angle of the seat
    u8 unknown6;              // 0x6 0: the player falls into a pitfall afterwards, 1: StartFallInHole at the end,
                              //     2: (EndFtrChairStandup, outdoors) StartPlaceActionAtPosition
    u8 unknown7;              // 0x7 the flag of BsFtrMgr::Func692088
    u8 next;                  // 0x8 the action afterwards (0: TALK, 2: UNKNOWN_12, else by unknown6)
    ActionPosition position2; // 0x9 where the player stands up to from a structure (PlayerState::FLAG2_SITTING_STRC)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionFtrChairStandup, 0xD);

// the action data for PlayerAction::BOAT_SIT_DOWN (names are ours)
struct AcPlayer::ActionBoatSitDown
{
    u8 seat; // 0x0 the seat on the boat (Func5C0BC0)
};
ASSERT_SIZE(AcPlayer::ActionBoatSitDown, 0x1);

// the action data for PlayerAction::HAMMER_SWING (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionHammerSwing
{
    u8 target;               // 0x0 HammerTarget
    u32 targetId;            // 0x1 (HAMMER_TARGET_PLAYER: the player; else ToolFunctor::m_HitValue)
    ActionPosition position; // 0x5
    u8 angle;                // 0x9 the high byte of the angle
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionHammerSwing, 0xA);

// the action data for PlayerAction::ROD_FAIL (names are ours)
struct AcPlayer::ActionRodFail
{
    s16 floatPosition[3];    // 0x0 where the float landed (in 1/4)
    ActionPosition position; // 0x6 the player turns towards it
};
ASSERT_SIZE(AcPlayer::ActionRodFail, 0xA);

// the action data for PlayerAction::BOAT_GET_UP (names are ours)
struct AcPlayer::ActionBoatGetUp
{
    u8 isTalkAfter; // 0x0 TALK follows (else the normal wait)
};
ASSERT_SIZE(AcPlayer::ActionBoatGetUp, 0x1);

// the action data for PlayerAction::FTR_CHAIR_STANDUP_WAIT (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionFtrChairStandupWait
{
    u8 side;                 // 0x0 ActionFtrChairSitdown::Side
    ActionPosition position; // 0x1 the seat
    u8 angle;                // 0x5 the high byte of the angle of the seat
    u8 waitFrames;           // 0x6
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionFtrChairStandupWait, 0x7);

// the action data for PlayerAction::FTR_CHAIR_SIT_FAIL (names are ours)
struct AcPlayer::ActionFtrChairSitFail
{
    u8 waitFrames; // 0x0 the frames before CHAIR_STANDUP_FAIL_1 (0: at once)
};
ASSERT_SIZE(AcPlayer::ActionFtrChairSitFail, 0x1);

// the action data for PlayerAction::CHAIR_SIT_TURN (names are ours)
struct AcPlayer::ActionChairSitTurn
{
    ActionPosition position; // 0x0
    u8 angle;                // 0x4 the high byte of the angle of the chair
    u8 isLeft;               // 0x5 the player turns to the left (CHAIR_STANDUP_L_1, angle - 90 degrees)
    u8 isFgSitting;          // 0x6 1: afterwards FG_SITTING, else FTR_CHAIR_SITTING
};
ASSERT_SIZE(AcPlayer::ActionChairSitTurn, 0x8);

// the action data for PlayerAction::EXIT_CONNECTION_WALK / EXIT_CONNECTION_RUN (names are ours)
struct AcPlayer::ActionExitConnectionWalk
{
    ActionPosition position; // 0x0 where the walk ends
    u8 angle;                // 0x4 the high byte of the angle at the end
    u8 isOwnHouseRoom;       // 0x5 the stage is a room of the own house (the door opens without a knock)
    u8 isFromOutdoor;        // 0x6 the previous stage is outdoor (or IsTourDeskFront holds)
    u8 isOutdoor;            // 0x7 the current stage is outdoor (or IsTourDeskFront holds): the brightness is not faded
};
ASSERT_SIZE(AcPlayer::ActionExitConnectionWalk, 0x8);

// the action data for PlayerAction::ENTER_CONNECTION_WALK / ENTER_DOWNTOWN (names are ours)
struct AcPlayer::ActionEnterConnectionWalk
{
    ActionPosition position;       // 0x0 where the walk ends (the own player)
    ActionPosition remotePosition; // 0x4 where the walk ends (a player of another console)
    u8 angle;                      // 0x8 the high byte of the angle at the end
    u8 unknown9;                   // 0x9 a player of another console with ACTION_FLAG_IS_INDOOR plays the door sound;
                                   //     with ACTION_FLAG_IS_OUTDOOR the brightness is not faded
};
ASSERT_SIZE(AcPlayer::ActionEnterConnectionWalk, 0xA);

// the action data for PlayerAction::GO_SWIM (names are ours)
struct AcPlayer::ActionGoSwim
{
    ActionPosition target; // 0x0
    u8 angle;              // 0x4 the high byte of the angle
};
ASSERT_SIZE(AcPlayer::ActionGoSwim, 0x6);

// the action data for PlayerAction::PUTAWAY_HELD_ITEM: the action that follows when the tool is put away (names are
// ours)
#pragma pack(push, 1)
struct AcPlayer::ActionPutawayHeldItem // (also UMBRELLA_PUTAWAY)
{
    enum Next : u8
    {
        NEXT_PREVIOUS = 0,         // m_PreviousAction
        NEXT_JUMP = 1,             // JUMP to position (long when the height differs by more than two units)
        NEXT_GO_SWIM = 2,          // GO_SWIM to position
        NEXT_FTR_BED_LIEDOWN = 3,  // FTR_BED_LIEDOWN at position (the unit of the bed)
        NEXT_IDLE = 4,             // IDLE
        NEXT_BOAT_SIT_PREPARE = 5, // BOAT_SIT_PREPARE
    };

    u8 next;                 // 0x0 Next
    ActionPosition position; // 0x1
    u8 angle;                // 0x5 the high byte of the angle
    u8 isRightSide;          // 0x6 (FTR_BED_LIEDOWN)
    u8 unknown7;             // 0x7 (FTR_BED_LIEDOWN)
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionPutawayHeldItem, 0x8);

// the action data for PlayerAction::UMBRELLA_OPEN (name is ours; UMBRELLA_PUTAWAY has ActionPutawayHeldItem)
struct AcPlayer::ActionUmbrellaOpen
{
    u8 emoticon; // 0x0 EmoticonId shown afterwards (0: none, then IDLE)
};
ASSERT_SIZE(AcPlayer::ActionUmbrellaOpen, 0x1);

// the action data for PlayerAction::PUTAWAY_HELD_ITEM_TALK (names are ours)
struct AcPlayer::ActionPutawayHeldItemTalk
{
    u8 isToolLight; // 0x0 at frame 6 PutToolLightEffect with the tool
    u8 emoticon; // 0x1 EmoticonId shown afterwards (0: none)
    u8 isTalk;   // 0x2 1: afterwards PlayerAction::TALK, else IDLE
};
ASSERT_SIZE(AcPlayer::ActionPutawayHeldItemTalk, 0x3);

// the action data for PlayerAction::EMOTICON (DoEmoticonAction; names are ours)
struct AcPlayer::ActionEmoticon
{
    u8 emoticon;          // 0x0 EmoticonId
    u8 endKind;           // 0x1 the end of the own player (EndEmoticonAction); another player at the end: 1
                          //     PlayWaitAnim(10), 2 PlayMenuThinkAnim(8), 3 PlayWaitAnim(PLAYER_CONST_887C4C), else
                          //     EMOTE_DONE and PlayWaitAnim(10)
    u8 delay;             // 0x2 the frames before the emoticon starts (m_Unknown5BA[4]; BeginEmoticon while swimming
                          //     forward: 12, with SWIM_WAIT_1)
    u8 duration;          // 0x3 m_Unknown5BA[3] and m_Unknown5BA[5] (except EMOTICON_SHRUNK_FUNK_SHUFFLE)
    u16 angle;            // 0x4 the angle the player turns to (with hasAngle)
    u8 npcNotify;         // 0x6 passed to BsNpcMgr (NotifyStart/EndEmoticon; the NPCs react at 1); another player
                          //     plays the action only when it is nonzero
    u8 isCameraSet : 1;   // 0x7 bit 0: EndEmoticon ends the camera state
    u8 hasAngle : 1;      //     bit 1
    u8 isLoop : 1;        //     bit 2: the emoticon does not end by its frames (UpdateEmoticonFrame)
};
ASSERT_SIZE(AcPlayer::ActionEmoticon, 0x8);

// the action data for PlayerAction::FALL_IN_HOLE (names are ours)
struct AcPlayer::ActionFallInHole
{
    s8 x;          // 0x0 the unit of the hole
    s8 z;          // 0x1
    bool unknown2; // 0x2 the player starts in the hole (PITFALL_FALL_2) instead of being caught (PITFALL_FALL_1)
};
ASSERT_SIZE(AcPlayer::ActionFallInHole, 0x3);

// the action data for PlayerAction::FAINT (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionFaint
{
    // what bit the player (BeginFaint plays its sound)
    enum Kind : u8
    {
        KIND_NONE = 0,
        KIND_SCORPION = 1,  // SE_INSECT_SCORPION_BITE
        KIND_TARANTULA = 2, // SE_INSECT_TARANTULA_BITE
    };

    u8 kind;                 // 0x0 Kind (StartFaint: 1 or 2)
    ActionPosition position; // 0x1
    u8 angle;                // 0x5 the high byte of the angle
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionFaint, 0x6);

// the action data for PlayerAction::FTR_HOLD_WAIT (StartFtrHoldWait; the action itself is in ModuleIndoor; names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionFtrHoldWait
{
    ActionPosition position; // 0x0
    u8 angle;                // 0x4 the high byte of the angle
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionFtrHoldWait, 0x5);

// the action data with one byte: PlayerAction::COFFEE_SERVE_2 and CHEST_CLOSE (names are ours)
struct AcPlayer::ActionByte
{
    u8 unknown0; // 0x0
};
ASSERT_SIZE(AcPlayer::ActionByte, 0x1);

// the action data for PlayerAction::AXE_DESTROY_SNOWBALL (names are ours)
#pragma pack(push, 1)
struct AcPlayer::ActionAxeDestroySnowball
{
    u8 hitKind;                    // 0x0 AxeWork::hitKind
    u32 hitValue;                  // 0x1 AxeWork::hitValue (the index of the snowball for BsSnowBallMgr)
    ActionPosition stepPosition;   // 0x5 (BeginAxeDestroySnowball) 8 behind the player
    ActionPosition playerPosition; // 0x9 (BeginAxeDestroySnowball) the position of the player
};
#pragma pack(pop)
ASSERT_SIZE(AcPlayer::ActionAxeDestroySnowball, 0xD);

// the action data for PlayerAction::AXE_BREAK (names are ours)
struct AcPlayer::ActionAxeBreak
{
    s8 x; // 0x0 a unit (SetUnknown870Kind2)
    s8 z; // 0x1
};
ASSERT_SIZE(AcPlayer::ActionAxeBreak, 0x2);

// the action data for PlayerAction::DOOR_ENTER (names are ours)
struct AcPlayer::ActionDoorEnter
{
    u8 unknown0;             // 0x0
    u8 unknown1;             // 0x1
    ActionPosition position; // 0x2
    u8 angle;                // 0x6 the high byte of the angle
    u8 unknown7;             // 0x7 (StartDoorEnter: 0)
    u8 unknown8;             // 0x8
};
ASSERT_SIZE(AcPlayer::ActionDoorEnter, 0xA);
