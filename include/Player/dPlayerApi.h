#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "Sv/dSvFgName.h"
#include "math/dAngle16.h"
#include "Other/dBitFlag10.h"

// the save slot of a player (names after libgarden)
enum PlayerSaveNumber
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

// flags of the players that the player API keeps (game code; meanings mostly unknown, names are ours): flags0 bit 0
// AcPlayer::BeginLieTalk skips its animation once, bit 3 see
// NpcLockPlayerPermitBit, bit 4 Resetti, bit 5 IFlowRecept; flags1 bit 1 Func5C7568, bit 2 see AcNpcSpRollan, bit 6: the
// camera does not follow the player (AcPlayer::UpdateCamera)
struct SvPlayerOutfit;
struct SvPlayer;
struct SvPlayerHouse;
struct SvMyDesign;
class DemoActor;
namespace stage {
enum Name;
}
namespace g3d {
class ResourceLoader;
}
namespace oml {
namespace framework {
class Process;
}
}
struct BoatSeats;
namespace demo {
class Order;
}
struct PlayerPocketSlot;

struct UnknownAAEAD4
{
    // the bits of flags0 (meanings unknown; names are ours)
    enum Flag0
    {
        FLAG0_UNKNOWN_0 = 1 << 0, // PlayerMakeOrderDefaultTalk: set when the order is made
        FLAG0_STAGE_ANNOUNCEMENT = 1 << 1, // PlayerStageWork::announcement waits (PlayerRequestItemAnnouncement)
        FLAG0_SHOCKED = 1 << 2, // the own player shows EMOTICON_SHOCKED once it can (PlayerRequestCockroachShock)
        FLAG0_UNKNOWN_3 = 1 << 3, // PlayerCanInterruptAction
        FLAG0_UNKNOWN_4 = 1 << 4, // Func5C1EB0 (Resetti)
        FLAG0_UNKNOWN_5 = 1 << 5,
        FLAG0_UNKNOWN_6 = 1 << 6,
        FLAG0_EXITING = 1 << 7, // AcPlayer::TryStartExit started the exit (name is ours)
    };
    // the bits of flags1 (meanings unknown; names are ours)
    enum Flag1
    {
        FLAG1_UNKNOWN_0 = 1 << 0, // AcPlayer::IsOutsideCameraView gives true
        FLAG1_UNKNOWN_1 = 1 << 1,
        FLAG1_UNKNOWN_2 = 1 << 2,
        FLAG1_UNKNOWN_3 = 1 << 3,
        FLAG1_NOT_BUSY = 1 << 4, // PlayerGetBusyKind gives PLAYER_BUSY_NONE
        FLAG1_UNKNOWN_5 = 1 << 5,
        FLAG1_UNKNOWN_6 = 1 << 6,
    };

    UnknownAAEAD4() : flags0(0), flags1(0) {}

    // (the original reads and writes the bits over a pointer to the flags, the literal is the address of the flags)
    union
    {
        u8 flags0; // 0x0
        struct
        {
            u8 unknown0 : 1;          // 0x0.0 FLAG0_UNKNOWN_0
            u8 stageAnnouncement : 1; // 0x0.1 FLAG0_STAGE_ANNOUNCEMENT
            u8 shocked : 1;           // 0x0.2 FLAG0_SHOCKED
            u8 unknown3 : 1;          // 0x0.3 FLAG0_UNKNOWN_3
            u8 unknown4 : 1;          // 0x0.4 FLAG0_UNKNOWN_4
            u8 unknown5 : 1;          // 0x0.5 FLAG0_UNKNOWN_5
            u8 unknown6 : 1;          // 0x0.6 FLAG0_UNKNOWN_6
            u8 exiting : 1;           // 0x0.7 FLAG0_EXITING
        };
    };
    union
    {
        u8 flags1; // 0x1
        struct
        {
            u8 unknown1_0 : 1; // 0x1.0 FLAG1_UNKNOWN_0
            u8 unknown1_1 : 1; // 0x1.1 FLAG1_UNKNOWN_1
            u8 unknown1_2 : 1; // 0x1.2 FLAG1_UNKNOWN_2
            u8 unknown1_3 : 1; // 0x1.3 FLAG1_UNKNOWN_3
            u8 notBusy : 1;    // 0x1.4 FLAG1_NOT_BUSY
            u8 unknown1_5 : 1; // 0x1.5 FLAG1_UNKNOWN_5
            u8 unknown1_6 : 1; // 0x1.6 FLAG1_UNKNOWN_6
            u8 unknown1_7 : 1; // 0x1.7
        };
    };
};

// the positions where the beans of the players landed, each for some frames (game code of the player API; names are
// ours). Update counts the frames down; when a position ends and the first slot is free (it was in use at the
// start of the frame), the position is kept in last (isLastSet for one frame).
struct BeanLandList
{
    static const u32 NUM = 32;

    BeanLandList(); // 0x005C9AE8
    // each frame (BsPlayerMgr::Calc)
    void Update(); // 0x005C99E4
    // into the first free slot (none: nothing)
    void Add(const nn::math::VEC3* position, u8 frames); // 0x005C9A88

    nn::math::VEC3 positions[NUM]; // 0x000
    u8 frames[NUM];                // 0x180
    bool isLastSet;                // 0x1A0
    nn::math::VEC3 last;           // 0x1A4
};
ASSERT_SIZE(BeanLandList, 0x1B0);

// the access functions of the players (game code)
// the unit of the player (false without it; meaning of the last argument unknown)
bool PlayerGetPosition(long& x, long& z, netgame::PlayerNo player, bool unknown); // 0x005C13AC | libgarden [tier A]
// the position the cameras follow (NULL without a player)
const nn::math::VEC3* PlayerGetPositionForCamera(); // 0x005C3238 | libgarden [tier A]
const PlayerState* PlayerGetState(netgame::PlayerNo player); // 0x005C3DDC | libgarden [tier A]
// the own player shows an item off (MENU_SHOW_1/2) and the animation is finished (name is ours)
bool PlayerIsMenuShowFinished(); // 0x005C075C
// the outfit of a player (an invalid number: the own) is replaced by outfit (unk_0x20 is kept); the old one is
// kept in PlayerOwnWork::outfits for PlayerRestoreOutfit (false: already replaced or no player; imported by
// ModuleCafe; name is ours)
bool PlayerSetTemporaryOutfit(const SvPlayerOutfit* outfit, u32 player); // 0x005C07A4
// the outfit that PlayerSetTemporaryOutfit replaced is given back (false: none; imported by ModuleCafe; name is ours)
bool PlayerRestoreOutfit(u32 player); // 0x005C9D54
// the own player eats the item (what is left of it into rest; false: swimming or not started; name is ours)
bool PlayerStartEatItem(const SvFgName* item, SvFgName* rest, u8 kind); // 0x005C09F4
// the own player turns to a direction with an ATCH_* animation (0 left, 1 right, 2 up, 3 down; name is ours)
void PlayerStartAtchPose(u8 direction); // 0x005C0A48
// the own player shows an item off from the menu (false: swimming or not started; name is ours)
bool PlayerStartMenuShowOff(const SvFgName* item); // 0x005C0AC0
AcPlayer* PlayerGetActor(netgame::PlayerNo player, bool includeHidden); // 0x005C3EA0 | libgarden [tier A]
// forwards to PlayerGetActor (the tail call was replaced by a nop, so it falls into it); the functions of
// dPlayerApi.cpp call this one
AcPlayer* PlayerGetActorEntry(netgame::PlayerNo player, bool includeHidden); // 0x005C3E9C
bool Func5C3F40(); // 0x005C3F40
bool PlayerIsFishing(); // 0x005C3F4C
bool PlayerIsEnterConnectionStair(u8 player); // 0x005C3FF0
bool PlayerRestoreHeldItems0(); // 0x005C401C
u32 PlayerStartStandOrSwimTalk(); // 0x005C4024
// the own player can use a reaction (an emoticon, BsMenuReaction); in the photo booth only during EMOTICON with the
// Shrunk Funk Shuffle
bool PlayerCanUseReaction(); // 0x005C4954
bool PlayerDoEmoticon(u8 emoticon, u32 endKind, u32 isLoop, const math::Angle16* angle, u32 isForced); // 0x005C4030
bool PlayerTakeOffDesigns(const BitFlag10* designs); // 0x005C40F0
void PlayerTakeOffDesign(s32 slot); // 0x005C4398
bool PlayerStartCeremonyTreeHold(const math::Angle16* angle, const nn::math::VEC3* position); // 0x005C43D4
void PlayerSetSaveNo(u32 no, u32 saveNo, const SvPlayer* player); // 0x005C441C
void PlayerSetState(u32 no, const PlayerState* state); // 0x005C44E4
bool PlayerSetPosition(const nn::math::VEC3* position, math::Angle16 angle); // 0x005C46D4
AcPlayer* PlayerGetReadyActor(netgame::PlayerNo player, bool includeHidden); // 0x005C481C
f32 Func5C4854(); // 0x005C4854
SvPlayerHouse* PlayerGetHouse(const SvPlayer* player); // 0x005C4888
bool Func5C4948(); // 0x005C4948
// the player number no plays no save number any more (for the own player number also no own player)
void PlayerClearSaveNo(u32 no); // 0x005C4ED0
// the design the hat of the player of saveNo shows (NULL: no player, or the hat shows no design)
const SvMyDesign* PlayerGetHatDesign(PlayerSaveNumber saveNo); // 0x005C4F70
// the player sits in the boat (BOAT_SITTING, or SIT_TALK there)
bool PlayerIsSittingInBoat(netgame::PlayerNo player); // 0x005C505C
// (the functions only the CRO modules call; names are ours)
// no player is in HIDE: the shown players are at least netgame::GetPlayerCount (ModuleFsInsAward)
bool PlayerAreAllShown(); // 0x005C4B5C
// the own player starts COOK (ModuleWinter)
bool PlayerStartCook(); // 0x005C4D98
// the held items come back (PlayerRestoreHeldItems(0)), the appearance is updated and the tool is retrieved
// (ModuleCeremony)
bool PlayerRestoreHeldItemsAndTool(); // 0x005C4DC8
// FLAG0_UNKNOWN_3 is clear, the own player does not disappear, no credits run and its action has CAMERA_FLAG_UNKNOWN_2
// (ModuleMusIns, ModuleOutdoor; meaning unknown)
bool Func5C4E5C(); // 0x005C4E5C
// the own player is not in HALLOWEEN_CHANGE (ModuleIndoor, ModuleOutdoor, ModuleWinter)
bool PlayerIsNotHalloweenChange(); // 0x005C502C
// the own player starts HALLOWEEN_CHANGE with an empty item, slot SLOT_NUM (nothing is put on) and isRest (not while
// swimming; ModuleIndoor, ModuleOutdoor, ModuleWinter; name is ours)
bool PlayerStartHalloweenChangeEmpty(u8 isRest); // 0x005C6A90
// the player sits on a chair (FTR_CHAIR_SITTING, FTR_CHAIR_SIT_FAIL, CHAIR_SIT_TURN); position (if not NULL) becomes its
// position (ModuleAutoCamp, ModuleCafe, ModuleClub, ModuleIndoor, ModuleOutdoor)
bool PlayerIsOnFtrChair(nn::math::VEC3_* position, netgame::PlayerNo player); // 0x005C50C0
// the player sits down in the boat (BOAT_SIT_PREPARE, BOAT_SIT_DOWN; ModuleKappei)
bool PlayerIsBoatSittingDown(netgame::PlayerNo player); // 0x005C5120
// the own player is in RESET_CENTER_VOICE_RECOGNITION_INIT (ModuleReMoCnt)
bool PlayerIsResetCenterVoiceRecognitionInit(); // 0x005C514C
// the held items kept in g_PlayerWork.own.unk_0x1C[index] for the players marked in unk_0x1C4 go back into the held
// item of their players (the marks and kept items are cleared; false: none was marked; index < 2)
bool PlayerRestoreHeldItems(u32 index); // 0x005C4BAC
// (a nop entry that falls into PlayerRestoreHeldItems with index 1)
bool PlayerRestoreHeldItems1(); // 0x005C4BA4
// the held items of all players that are not marked yet in g_PlayerWork.own.unk_0x1C4 are kept in
// own.unk_0x1C[index] (the players are marked) and the players hold item instead (false: none; index < 2)
bool PlayerReplaceHeldItems(const SvFgName* item, u32 index); // 0x005C5184
// (a nop entry that falls into PlayerReplaceHeldItems with index 0; another copy of PlayerReplaceHeldItems0)
bool PlayerReplaceHeldItemsEntry(const SvFgName* item); // 0x005C517C
// the own player puts on hat and accessory at once (not while swimming; the third argument is unused)
bool PlayerChangeHatAndAccessory(const SvFgName* hat, const SvFgName* accessory, u32 unused); // 0x005C5310
u32 PlayerStartAnyTalk(); // 0x005C538C
bool PlayerReplaceHeldItems0(const SvFgName* item); // 0x005C4D04
// CEREMONY_TREE_PUT of the own player (not while swimming); holding the tree it keeps the angle it held it with
bool PlayerStartCeremonyTreePut(const nn::math::VEC3* position, const math::Angle16* angle, u8 isNoTalk); // 0x005C4D0C
// the action of the player has a talk kind 2..5 of PlayerActionInfo::unknown5 (the own player also not while flags0
// FLAG0_UNKNOWN_4 or UNK_FLAG_5 is set; meaning unknown)
bool Func5C6D08(u8 player); // 0x005C6D08
void Func5C31E8(); // 0x005C31E8
void PlayerGetUnitInFront(s32* x, s32* z, const nn::math::VEC3* position, math::Angle16 angle); // 0x005C3200
u32 Func5C32B8(); // 0x005C32B8
bool PlayerCanInterruptAction(); // 0x005C32D8
bool PlayerIsShown(u8 player); // 0x005C339C
bool PlayerIsChangingOutfit(); // 0x005C33C0
bool Func5C33F0(u8 player); // 0x005C33F0
bool PlayerIsEnterConnectionWalk(u8 player); // 0x005C3420
bool PlayerReplaceHeldItems1(const SvFgName* item); // 0x005C344C
bool PlayerStandUpFromSitTalk(u8 side); // 0x005C3454
bool PlayerSetHeadTarget(const nn::math::VEC3* target, u32 frames, s16 divisor, s16 returnDivisor,
                         u8 player); // 0x005C34C8
bool PlayerStartStandTalk(); // 0x005C3508
bool PlayerStartRoomEdit(); // 0x005C3524
bool PlayerPlayFaceWait(); // 0x005C3580
bool PlayerStartThink(); // 0x005C35D0
item::ParamKind PlayerGetUsedToolKind(); // 0x005C3654
bool PlayerCanReturn(); // 0x005C3708
bool PlayerEndEmoticonAction(); // 0x005C372C
bool PlayerIsOwnSaveValid(); // 0x005C3750
const nn::math::VEC3* PlayerGetActorPosition(u8 player, bool includeHidden); // 0x005C37B0
bool Func5C37C4(); // 0x005C37C4
bool Func5C37F4(); // 0x005C37F4
bool Func5C3820(); // 0x005C3820
bool Func5C382C(); // 0x005C382C
bool PlayerIsAutocampDance(u8 player); // 0x005C3870
bool PlayerIsSignboardWait(); // 0x005C389C
bool IsNetPlayerSaveValid(netgame::PlayerNo player); // 0x005C38CC
bool PlayerChangeBottomWear(const SvFgName* item, u32 unknown); // 0x005C3910
void Func5C3998(); // 0x005C3998
bool PlayerStartApproachDoor(const nn::math::VEC3* position, const math::Angle16* angle, bool isTalk, f32 frame,
                             u8 player); // 0x005C39B0
u32 PlayerStartStandOrNetTalk(); // 0x005C3A34
bool PlayerStartTalkOnLand(bool isTalk); // 0x005C3A40
bool PlayerStartCrackerSetoff(); // 0x005C3A9C
bool PlayerStartStingMosquito(); // 0x005C3AC4
bool PlayerStartReleaseInsect(const SvFgName* item, bool unknown); // 0x005C3B2C
bool PlayerStartBuryItem(s32 x, s32 z, bool isOrdered, const SvFgName* item); // 0x005C3B70
bool PlayerFindReleaseWater(nn::math::VEC3* position); // 0x005C3BEC
void PlayerSendState(netgame::PlayerNo player, const PlayerState* state); // 0x005C3C7C
void PlayerGetHouseFrontPosition(nn::math::VEC3* out); // 0x005C3CBC
bool PlayerGetHandItemPosition(nn::math::VEC3* out, netgame::PlayerNo player); // 0x005C3D1C
// the postures in which the own player may start to talk (bits of PlayerStartPoseTalk / PlayerCanStartPoseTalk; the
// posture comes from PlayerActionInfo::unknown5 >> 4, with ACTION_FLAG_UNKNOWN_82 from the state flags; names are ours)
enum PlayerTalkPose
{
    PLAYER_TALK_POSE_STAND = 1 << 0,     // TALK (talk kind 2)
    PLAYER_TALK_POSE_SIT = 1 << 1,       // SIT_TALK (talk kind 3; FLAG2_SITTING)
    PLAYER_TALK_POSE_LIE = 1 << 2,       // LIE_TALK (talk kind 4; FTR_BED_SLEEP)
    PLAYER_TALK_POSE_SWIM = 1 << 3,      // SWIM_TALK (talk kind 5; FLAG_SWIMMING)
    PLAYER_TALK_POSE_UNKNOWN_4 = 1 << 4, // (not tested by the two functions)
    PLAYER_TALK_POSE_NET = 1 << 5,       // TALK from NET_SWING without an insect in the net
};
// the own player starts the talk action of its posture if poses (PlayerTalkPose) allows it; isStrict: not while
// FLAG0_UNKNOWN_4 or UNK_FLAG_5 is set; the result is 0 or 1, but not a bool (PlayerStartStandTalk normalizes it;
// names are ours)
u32 PlayerStartPoseTalk(u32 poses, bool isStrict); // 0x005C5398
bool PlayerCanStartPoseTalk(u32 poses, bool isStrict); // 0x005C5B4C
// PlayerStartPoseTalk with LIE / SIT, strict (names are ours)
u32 PlayerStartLieTalk(); // 0x005C5380
u32 PlayerStartSitTalk(); // 0x005C5650
// the own player sits down in the boat (BOAT_SIT_PREPARE); a held tool / umbrella is put away first;
// isStaying sets ACTION_FLAG_UNKNOWN_50 (the player does not get up from the boat), else it is cleared (ModuleKappei;
// name is ours)
bool PlayerStartBoatSitPrepare(bool isStaying); // 0x005C565C
// how the own player arrived on the stage (PlayerOwnWork::arrivalType; names are ours)
enum PlayerArrivalType
{
    PLAYER_ARRIVAL_NONE = 0,      // (also set by AcPlayer::BeginExitConnectionRun when it is controlled)
    PLAYER_ARRIVAL_UNKNOWN_1 = 1, // (not set in code.bin; ModuleStation and ModuleTrain import the setter;
                                  // StageOpusPrologue2::m_IsArrival, Func5C32B8)
    PLAYER_ARRIVAL_DOWNTOWN = 2,  // from Main Street into the town (stage::PlacePlayer; CameraGame setting 59)
};
u8 PlayerGetArrivalType(); // 0x005C58C0
void PlayerSetArrivalType(u8 type); // 0x005C5DE8
// the states of the players are copied to PlayerWork::savedStates (IslandMgr; name is ours)
void PlayerSaveStates(); // 0x005C5874
// the house of the own player's save number (NULL for a player of another town; name is ours)
SvPlayerHouse* PlayerGetOwnHouse(); // 0x005C58D0
// the design (SvPlayer::patterns) the player of saveNo holds / wears as top (NULL: none; names are ours)
const SvMyDesign* PlayerGetHeldItemDesign(PlayerSaveNumber saveNo); // 0x005C5A0C
const SvMyDesign* PlayerGetTopWearDesign(PlayerSaveNumber saveNo); // 0x005C5AA0
// PlayerCanStartPoseTalk with LIE / STAND / SIT, strict (names are ours)
bool PlayerCanStartLieTalk(); // 0x005C5B34
bool PlayerCanStartStandTalk(); // 0x005C5B40
bool PlayerCanStartSitTalk(); // 0x005C5D54
// the own player puts on the Mii mask of mii (StartBarberChangeAppearance; not while swimming; ModuleShop; name is ours)
bool PlayerStartBarberMiiMask(u16 mii, u8 unknown7); // 0x005C5D60
// the own player sits down on a seat (AcPlayer::StartFtrChairSitdownPrepare) if it may talk standing or from the net
// and does not swim (name is ours)
bool PlayerStartFtrChairSitdownPrepare(const nn::math::VEC3* position, math::Angle16 angle, u8 side,
                                       u8 isStrc); // 0x005C5DF8
// the Mii of the player number playerNo (PLAYER_NO_MAX and above: the own one) is sent to the other players when
// Func5836B4 agrees (PACKET_PLAYER_MII; name is ours)
void PlayerSendMii(u32 playerNo); // 0x005C6264
// the own player puts on design slot of its patterns as hat (CHANGE_OUTFIT, animated): hatType
// SvMyDesign::PATTERN_TYPE_HORNED_HAT / PATTERN_TYPE_KNIT_HAT, else SvMyDesign::GetHatType of the design (not while
// swimming; name is ours)
bool PlayerWearDesignHat(u32 slot, u32 hatType); // 0x005C5E60
// the own player puts on design slot of its patterns as clothes (CHANGE_OUTFIT, animated; not while swimming; name is
// ours)
bool PlayerWearDesignClothes(u32 slot, u32 clothesType); // 0x005C69CC
// Isabelle's anniversary letter (Mail_SP_Secretary, on NAME_BIRTHDAY_CARD with a NAME_SAPLING_CLOCK) to player: to the
// mayor (SvPlayerFlags::playerSetNameAndTownName) the labels 1/3/1, else 2/4/2 (SvPlayer::Func6BE93C; name is ours)
bool PlayerSendAnniversaryMail(SvPlayer* player); // 0x005C6AF4
// the custom design clothes of design slot of the own player: clothesType SvMyDesign::PATTERN_TYPE_LONG_SLEEVE_DRESS ..
// PATTERN_TYPE_SLEEVELESS_SHIRT, else SvMyDesign::GetClothesType of the design (empty: slot >= 10 or no player; name is
// ours)
SvFgName PlayerMakeDesignClothes(u32 slot, u32 clothesType); // 0x005C8918
// the own player gets an announcement (PlayerOwnWork::announcement, started by AcPlayer::UpdateDoorExit) of message
// (SysPlayerLabel) with anim (HumanAnimName), turned to the camera; false if one is pending (names are ours)
bool PlayerRequestAnnouncement(u8 message, u16 anim); // 0x005C5FB4
bool PlayerRequestDownPaymentAnnouncement(); // 0x005C5FA8
// while FLAG0_UNKNOWN_3 is set and the own player has a talk kind (Func5C6D08), it changes into the talk action of its
// posture (PlayerActionInfo::unknown5; name is ours)
bool PlayerChangeToPoseTalk(); // 0x005C6070
// demo::MakeOrderDefaultTalk for actor; sets FLAG0_UNKNOWN_0 when it succeeds (always false; name is ours)
bool PlayerMakeOrderDefaultTalk(DemoActor* actor); // 0x005C61AC
// PlayerStartPoseTalk with SWIM, strict (name is ours)
u32 PlayerStartSwimTalk(); // 0x005C61D8
// the outfit of the own player becomes outfit; its unk_0x20 stays (false while the save data is written or without a
// player; names are ours)
bool PlayerSetOwnOutfit(const SvPlayerOutfit* outfit); // 0x005C63EC
bool PlayerSetOwnOutfitItems(const SvFgName& hat, const SvFgName& accessory, const SvFgName& topWear,
                             const SvFgName& bottomWear, const SvFgName& socks, const SvFgName& shoes,
                             const SvFgName& heldItem); // 0x005C6578
// the own player puts on the nightcap, the pajama shirt and the pajama bottoms: blue ones with gender 0 (or without a
// player), else pink ones (the end of a visit of the dream suite, BsReturnSaveMgr::Finalize; name is ours)
void PlayerPutOnPajamas(); // 0x001EDB70
// PlayerWork::savedStates[to] becomes savedStates[from] (IslandMgr; name is ours)
void PlayerCopySavedState(u32 from, u32 to); // 0x005C660C
// PlayerOwnWork::unk_0x1C[0][to] becomes unk_0x3C[from], bit 0 of unk_0x1C4[to] is set (IslandMgr; meaning unknown)
void Func5C664C(u32 from, u32 to); // 0x005C664C
// the rental items (IsRentalItem) of the four players go: a held one, and tops for the tops below (SvPlayerOutfit::RestoreUnderTopWear; names
// are ours)
void PlayerRemoveRentalItems(); // 0x005C6688
// the loader of Player/legs_tex/Common.bcres (g_PlayerLegsTexLoader; name is ours)
g3d::ResourceLoader* PlayerGetLegsTexLoader(); // 0x005C6794
// FLAG0_UNKNOWN_3 is set and the own player has a talk kind (Func5C6D08; meaning unknown)
bool Func5C67A0(); // 0x005C67A0
// the pockets of the own player move into storedInventories[slot] (slot 0: IslandMgr and BsSvMgr, 1: BsSvMgr) and are
// emptied (false: slot >= 2, the save data is written, no player or the slot is in use; names are ours)
bool PlayerStoreInventory(u32 slot); // 0x005C73D8
bool PlayerStoreInventory0(); // 0x005C7050
bool PlayerStoreInventory1(); // 0x005C73D0
// a stored inventory becomes the pockets of the own player again and the slot is free (false: nothing was stored, the
// save data is written or no player; the slot is freed anyway)
bool PlayerRestoreInventory(u32 slot); // 0x005C6F74
bool PlayerRestoreInventory0(); // 0x005C69C4
bool PlayerRestoreInventory1(); // 0x005C6F6C
// PlayerOwnWork::unk_0x3C becomes unk_0x1C[0] and unk_0xEC storedInventories[0] (IslandMgr; meaning unknown)
void Func5C6C4C(); // 0x005C6C4C
// the own player stands in a talk (TALK_POSE_STAND) while FLAG0_UNKNOWN_3, FLAG0_UNKNOWN_4 and UNK_FLAG_5 are clear
// (AcPlayer::TryStartExit; meaning unknown)
bool Func5C67C4(); // 0x005C67C4
// PlayerCanStartPoseTalk(PLAYER_TALK_POSE_SWIM, true) (name is ours)
bool PlayerCanStartSwimTalk(); // 0x005C684C
// the own player exists and is not in POST_OPEN_2 with its body animation still running (ModuleOutdoor; name is ours)
bool PlayerIsPostOpenDone(); // 0x005C6858
// the own player is not in FORTUNE_SEIZA_2 (ModuleIndoor; name is ours)
bool PlayerIsNotFortuneSeiza2(); // 0x005C6898
// (BgmMgr: isPlayerReady) the own player is initialized and ... (no actor: true; meaning unknown)
bool Func5C68C8(); // 0x005C68C8
// the player is in TRAIN_WALK_PAUSE (ModuleStation; name is ours)
bool PlayerIsTrainWalkPause(u8 player); // 0x005C6960
// the own player starts SIT_TALK (not while swimming; ModuleShop; name is ours)
bool PlayerDoSitTalk(); // 0x005C6CC0
// the own player exists and is not in POST_CLOSE_2 with its body animation still running (ModuleOutdoor; name is ours)
bool PlayerIsPostCloseDone(); // 0x005C6DEC
// the own player faints from a bite (FAINT with a kind; ModuleOutdoor; name is ours)
bool PlayerIsFaintedByBite(); // 0x005C6E2C
// the announcement of the paid-off loan or the met donation goal has ended and PLAYER_CONST_887CE8 frames have passed
// since (ModuleIndoor; name is ours)
bool PlayerIsPaymentAnnouncementDone(); // 0x005C6E7C
// (not written yet; names after the addresses)
bool PlayerIsDisappearing(u8 player); // 0x005C6988
// a second function that only branches to PlayerGetActor (name is ours)
AcPlayer* PlayerGetActorCopy(netgame::PlayerNo player, bool unknown); // 0x005C1DFC
// the model of a player (NULL without one; name is ours)
class PlayerModel* PlayerGetModel(netgame::PlayerNo player); // 0x005C1E00
// the own player ends the shooting with the slingshot (AcPlayer::StartSlingshotShootEnd; name is ours)
void PlayerStartSlingshotShootEnd(u8 isTurn); // 0x005C70F8
// the own player changes the hair style and color (StartBarberChangeAppearance without eye color and item; not
// while swimming; ModuleShop; name is ours)
bool PlayerStartBarberChangeHair(s8 hairStyle, s8 hairColor, u8 unknown7); // 0x005C7058
// the own player takes the Santa sack into the hand or puts it away (not while swimming; ModuleWinter; name is ours)
bool PlayerStartChangeEquipSantaBag(u8 isEquip); // 0x005C70B8
// the own player starts TALK (isTalk) or rests (name is ours)
void PlayerStartTalkOrRest(bool isTalk); // 0x005C7124
// the own player holds the item out (TRANSACTION_PASS; kind: PlayerTransKind; name is ours)
void PlayerStartTransactionPass(u8 kind, const SvFgName* item); // 0x005C7174
// the own player plays LOAN_COMPLETE_1 and then the delay of the fanfare (not while swimming; ModulePrologue,
// ModuleWinter; name is ours)
bool PlayerStartLoanCompleteAnim(); // 0x005C71A8
// clears the states of all players (netgame::ClearPlayerStates; ModuleEventDemo; name is ours)
void PlayerClearAllStates(); // 0x005C7264
// copies PlayerOwnWork::unk_0x3C[from] into [to] (meaning unknown)
void Func5C7284(u32 from, u32 to); // 0x005C7284
// clears PlayerWork::unk_0x2AA04/unk_0x2AA08 (BsPlayerMgr::StartInitialize; name is ours)
void PlayerClearHeightValues(); // 0x005C72A8
// the player does ROD_FISH_SHOW (ModuleAutoCamp; name is ours)
bool PlayerIsRodFishShow(netgame::PlayerNo player); // 0x005C72C4
// the own player does RESET_CENTER_VOICE_RECOGNITION (ModuleReMoCnt; name is ours)
bool PlayerIsResetCenterVoiceRecognition(); // 0x005C72F0
// the change of the held item of the own player is done (ACTION_FLAG_UNKNOWN_51; true without an actor; the icon
// change of the item window; name is ours)
bool PlayerIsChangeToolDone(); // 0x005C7320
// out: the state of the player with another stage, position, rotation and action; flags and counter cleared
// (name is ours)
void PlayerMakeState(PlayerState* out, netgame::PlayerNo player, u8 stage, const nn::math::VEC3_* position,
                     u16 rotation, u8 actionName); // 0x005C7348
// the own player opens a mailbox (AcPlayer::StartPostOpen2; not while swimming; ModuleOutdoor; name is ours)
bool PlayerStartPostOpen2(const nn::math::VEC3* position, math::Angle16 angle); // 0x005C7580
// the own player starts FORTUNE_SEIZA_2 (ModuleIndoor; name is ours)
bool PlayerStartFortuneSeiza2(u8 unknown0); // 0x005C75C8
// the player (also a hidden one) does BOAT_SITTING (ModuleKappei; name is ours)
bool PlayerIsBoatSitting(netgame::PlayerNo player); // 0x005C7830
// the own player closes a mailbox (AcPlayer::StartPostClose2; not while swimming; ModuleOutdoor; name is ours)
bool PlayerStartPostClose2(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown); // 0x005C7858
// sets the brightness of the model of the own player (ModuleIndoor; name is ours)
bool PlayerSetBrightness(f32 brightness); // 0x005C78A8
// Func5C7230 if the current date is not the date of PlayerOwnWork (every 512 frames, BsPlayerMgr::Calc; meaning
// unknown)
void Func5C78E8(); // 0x005C78E8
// the number of players in the house of the field of the own player (0: the own player is not in a house;
// ModuleFtr; name is ours)
s32 PlayerCountInOwnHouse(); // 0x005C7948
// clears UnknownAAEAD4::FLAG0_UNKNOWN_3 (meaning unknown; NpcLockPlayerPermitBit)
bool Func5C7A4C(); // 0x005C7A4C
// the own player disappears (DISAPPEAR) if PlayerIsDisappearing (on the player actor after the return dialog of the
// random match; meaning unknown)
void Func5C7A70(); // 0x005C7A70
// sends the saved state of the player from as the state of the player to (meaning unknown; IslandMgr)
void Func5C7AE0(u32 from, u32 to); // 0x005C7AE0
// the position and rotation of the own player; returns the action to take on return (PlayerAction::IDLE without
// an actor; name is ours)
u32 PlayerGetReturnPoint(nn::math::VEC3_* pPosition, math::Angle16Vec3* pRotation); // 0x005C7B18
// a second PlayerGetOwnHouse (over GetGardenPlus and SvPlayerHouseList::Get; name is ours)
SvPlayerHouse* PlayerGetOwnHouse2(); // 0x005C7BDC
// the own player does TRANSACTION_PASS and its pass animations are done (ACTION_FLAG_UNKNOWN_89; name is ours)
bool PlayerIsTransactionPassDone(); // 0x005C7F80
// the own player does not do ANIMATION or its animation (the arm slot while one plays) is finished (ModulePrologue;
// name is ours)
bool PlayerIsAnimationDone(); // 0x005C7CE0
// the own player takes its design umbrella of slot into the hand (not while swimming; the item window; name is ours)
bool PlayerTakeDesignUmbrella(u32 slot); // 0x005C7D28
// the own player gets bitten: with the rod in the water it pulls the rod out and faints after it (NEXT_FAINT_TARANTULA),
// else it faints at once (KIND_SCORPION) if it may talk standing (or from the net) or PlayerIsStandingNpcEmoticon agrees; not while
// swimming (ModuleOutdoor; name is ours)
bool PlayerStartBiteFaint(); // 0x005C7DB0
// the same with NEXT_FAINT_SCORPION for the rod (the faint itself is KIND_SCORPION in both; from the modules; name is ours)
bool PlayerStartScorpionBiteFaint(); // 0x00665C18
// the own player puts the tool in its hand away (PUTAWAY_HELD_ITEM or UMBRELLA_PUTAWAY with next) when its arms
// (HumanModel::ArmFlag of the tool animation, the right arm for a held tool without one) meet arms; not in the talks
// sitting, lying or swimming (name is ours)
bool PlayerStartPutawayHeldItem(u32 arms, u8 next); // 0x00665EAC
// the own player changes the eye color (StartBarberChangeAppearance without hair and item; below SV_EYE_COLOR_NUM;
// not while swimming; ModuleShop; name is ours)
bool PlayerStartBarberChangeEyes(u32 eyeColor, u8 unknown7); // 0x005C7FBC
// the own player puts on design slot of its patterns (CHANGE_OUTFIT, animated; not while swimming): a hat design as
// hat (like PlayerWearDesignHat), a clothes design as tops, with isBottomOff also taking off the bottoms (the custom
// design dresses in BsMenuMyDesign); other designs: false (name is ours)
bool PlayerWearDesign(u32 slot, bool isBottomOff); // 0x005C8034
// the own player starts HALLOWEEN_CHANGE (not while swimming; ModuleOutdoor, ModuleWinter; name is ours)
bool PlayerStartHalloweenChange(const SvFgName* item, u8 slot, u8 isRest); // 0x005C82D0
// the own player starts CHANGE_OUTFIT_INDOOR_THINK (not while swimming; ModuleFtr; name is ours)
bool PlayerStartChangeOutfitIndoorThink(u8 mannequin, u8 unknown1); // 0x005C8324
// the own player says SYS_PLAYER_COCKROACHES_GONE if it may talk standing (or from the net; BsCockroachMgr; name is
// ours)
bool PlayerStartCockroachesGoneAnnouncement(); // 0x005C836C
// sets UnknownAAEAD4::FLAG0_UNKNOWN_3 if Func5C6D08 allows it (true: it is set; meaning unknown;
// NpcLockPlayerPermitBit; Func5C7A4C clears it)
bool Func5C83F0(); // 0x005C83F0
// the own player takes the item (TRANSACTION_RECEIVE_2; kind: PlayerTransKind; name is ours)
void PlayerStartTransactionReceive2(u8 kind); // 0x005C8430
// the shared state of the player (below 4) is set to its state with another stage, position, rotation and action
// (PlayerMakeState): the own player's in PlayerWork::states, the others' in g_PlayerSentState (NULL for a wrong
// player; when a player went through a door; name is ours)
PlayerState* PlayerUpdateStateAt(u32 player, u32 stage, const nn::math::VEC3_* position, u16 rotation,
                             u8 actionName); // 0x005C845C
// the own player in BOAT_SITTING may get up again (clears ACTION_FLAG_UNKNOWN_50; ModuleKappei; name is ours)
bool PlayerAllowBoatGetUp(); // 0x005C8500
// the hat or clothes item of design slot of the own player (a hat design: the custom design hat of its kind, a clothes
// design: PlayerMakeDesignClothes; other designs, slot >= 10 or no player: the empty item; name is ours)
SvFgName PlayerMakeDesignItem(u32 slot); // 0x005C855C
// sets UnknownAAEAD4::FLAG1_UNKNOWN_3 (ModuleDowntown, ModulePrologue; meaning unknown)
void Func5C8544(); // 0x005C8544
// the player is in EXIT_CONNECTION_WALK or ENTER_CONNECTION_WALK (ModuleIndoor/PoliceBox/Shop; name is ours)
bool PlayerIsConnectionWalk(netgame::PlayerNo player); // 0x005C8640
// the own player starts BARBER_RESTORE_OUTFIT with the hat and the accessory (not while swimming; ModuleShop; name is
// ours)
bool PlayerStartBarberRestoreOutfit(const SvFgName* hat, const SvFgName* accessory); // 0x005C8698
// PlayerRequestItemAnnouncement with SYS_PLAYER_GOT_ITEM ("I got <item>!") and LOAN_COMPLETE_1 (ModuleIndoor;
// name is ours)
bool PlayerRequestGotItemAnnouncement(const SvFgName* item); // 0x005C86E0
// an announcement with the item for PlayerStageWork::announcement (false: one waits already,
// UnknownAAEAD4::FLAG0_STAGE_ANNOUNCEMENT; AcPlayer starts it when the player is free; name is ours)
bool PlayerRequestItemAnnouncement(u8 file, u8 message, u16 anim, const SvFgName* item); // 0x005C86F4
// the position and the rotation of the player (PlayerGetActor with isAny; false: no actor; name is ours)
bool PlayerGetPositionAndAngle(nn::math::VEC3* position, math::Angle16* angle, u8 player, bool isAny); // 0x005C87AC
// the own player (any state) is in TRANSACTION_RECEIVE_1 and its animation is finished (name is ours)
bool PlayerIsTransactionReceive1Done(); // 0x005C87F4
// the own player in SLINGSHOT_SHOOT_END (not swimming) shows EMOTICON_SHOCKED (the shot present falls into water or
// beside the player; name is ours)
bool PlayerStartShockedAfterShot(); // 0x005C8834
// the own player (any state) disappears (DISAPPEAR) when AcPlayer::ACTION_FLAG_IS_CONTROLLED is set; Func5C1344 in any
// case (false: the action could not start; name is ours)
bool PlayerDisappearIfControlled(); // 0x005C88B8
// the own player (any state) is in TRANSACTION_PASS and the item appears in its hands (ACTION_FLAG_UNKNOWN_90; name is
// ours)
bool PlayerIsTransactionPassItemShown(); // 0x005C8A20
// the own player (any state) is in TRANSACTION_RECEIVE_2 and it is done (ACTION_FLAG_UNKNOWN_89; name is ours)
bool PlayerIsTransactionReceive2Done(); // 0x005C8A5C
// the player (any state) sits on a chair (FTR_CHAIR_SITTING, FTR_CHAIR_SIT_FAIL, CHAIR_SIT_TURN) or shows an emoticon
// sitting (not in a boat, not FLAG2_SITTING_OTHER); its position into position (NULL: not; IslandMgr; name is ours)
bool PlayerIsSittingOnChair(nn::math::VEC3* position, netgame::PlayerNo player); // 0x005C8B84
// the own player plays CHANGE_OUTFIT without items (animated; ModuleDream; name is ours)
bool PlayerStartChangeOutfitWithoutItems(u8 isCameraAngle, u8 isCounted); // 0x005C8C84
// SvCensus::SetNpcPicturesReceived with the unlocked item::KIND_BROMIDE items of the own player (not while the save
// data are written; BsMenuItem; name is ours)
void PlayerUpdateCensusPicturesReceived(); // 0x005C8CC4
// the player is in EXIT_CONNECTION_STAIR_UP/DOWN or ENTER_CONNECTION_STAIR (ModuleShop; name is ours)
bool PlayerIsConnectionStair(netgame::PlayerNo player); // 0x005C8DC8
// the announcement of the new resident (like PlayerRequestAnnouncement): SYS_PLAYER_UNKNOWN_1 (with isUnknown1) or
// SYS_PLAYER_OFFICIAL_RESIDENT, then SYS_PLAYER_CAN_NOW_SAVE_AND_QUIT (ModuleIndoor; name is ours)
bool PlayerRequestResidentAnnouncement(bool isUnknown1); // 0x005C8E44
// PlayerRequestAnnouncement with SYS_PLAYER_HAPPY_BIRTHDAY_TO_ME (ModuleIndoor; name is ours)
bool PlayerRequestBirthdayAnnouncement(); // 0x005C8F24
// the own player shows the emoticon (EMOTICON; not in a boat or sleeping; TalkSystem: the reaction to a choice; name
// is ours)
bool PlayerStartEmoticon(u8 emoticon, u32 endKind); // 0x005C8F30
// the state of a player of another console at its start position of PlayerStartInfo with the action of the host or
// of the guests: in another stage it is set (PlayerUpdateStateAt), in the same stage only made into
// g_PlayerSentState when the action moves with MoveTo (PlayerActionInfo::flags bit 7); NULL: none (AcPlayer::
// EndInitialize; name is ours)
const PlayerState* PlayerMakeStartState(netgame::PlayerNo player); // 0x005C8FB0
// PlayerStageWork::unk_0x18 becomes value when it is NULL (false: it was set or value is NULL; ModuleIndoor; meaning
// unknown)
class PlayerStageUnknown18; // Player/dPlayerWork.h
bool Func5C913C(PlayerStageUnknown18* value); // 0x005C913C
// the own player ends EMOTICON_SHRUNK_FUNK_SHUFFLE (m_Unknown5BA[5] counted down) or UNKNOWN_227 (m_Unknown5BA[3];
// name is ours)
bool PlayerIsDanceDone(); // 0x005C9164
// the announcements of PlayerRequestAnnouncement / PlayerRequestItemAnnouncement (LOAN_COMPLETE_1; from the modules;
// names are ours): SYS_PLAYER_DIY_GENIUS, the donation goal (a resident of the town: SYS_PLAYER_PROJECT_DONATION_GOAL_MET,
// else SYS_PLAYER_HELPED_MEET_DONATION_GOAL), the down payment, the golden tools, a message of SYS_Get_Badge, the
// home loan and the joke book
bool PlayerRequestDiyGeniusAnnouncement(); // 0x005C91D4
bool PlayerRequestDonationGoalAnnouncement(); // 0x005C91E0
bool PlayerRequestDownPaymentItemAnnouncement(); // 0x005C923C
bool PlayerRequestGoldenAxeAnnouncement(); // 0x005C9254
bool PlayerRequestGoldenNetAnnouncement(); // 0x005C926C
bool PlayerRequestBadgeAnnouncement(u8 message); // 0x005C9284
bool PlayerRequestGoldenShovelAnnouncement(); // 0x005C929C
// the first time in a room of the own house (SvPlayerUnk8F77::unk_0x8_7) the own player is shocked
// (UnknownAAEAD4::FLAG0_SHOCKED; BsCockroachMgr when cockroaches appear; false: not in the own house; name is ours)
bool PlayerRequestCockroachShock(); // 0x005C92B4
// sets UnknownAAEAD4::FLAG0_UNKNOWN_6 (false: it was set; BsNpcMgr after Isabelle is placed at the station; meaning
// unknown)
bool Func5C933C(); // 0x005C933C
bool PlayerRequestHomeLoanPaidAnnouncement(); // 0x005C9364
bool PlayerRequestGoldenWateringCanAnnouncement(); // 0x005C937C
bool PlayerRequestGoldenFishingRodAnnouncement(); // 0x005C9394
bool PlayerRequestJokeBookAnnouncement(); // 0x005C93AC
// resets the players and loads their shared files (heap "PlayerLUT"; false: not yet or failed; name is ours)
bool PlayerLoadCommonResources(); // 0x005C93C4
// what the own player has to end before a telop of BsTelop (the high four bits of PlayerActionInfo::unknown6;
// names are ours, after the telops of BsTelop)
enum PlayerBusyKind
{
    PLAYER_BUSY_NONE = 0,
    PLAYER_BUSY_WINDOW = 1, // TELOP_CLOSE_WINDOW
    PLAYER_BUSY_TALK = 2,   // TELOP_END_CONVERSATION
    PLAYER_BUSY_DEMO = 3,   // (in the action table) a window or a talk, after the demo orders and the open menus
    PLAYER_BUSY_BOAT = 4,   // TELOP_GET_OFF_BOAT (only with isGetOffBoat, else a talk)
    PLAYER_BUSY_NUM = 5,
};
// the PlayerBusyKind of the own player (0 in the stages of KIND_SCREEN and with UnknownAAEAD4::FLAG1_NOT_BUSY; a demo
// actor may give its own kind with its slot 0x44; name is ours)
s32 PlayerGetBusyKind(bool isGetOffBoat); // 0x005C96F0
// the own player turns to position (a landed ObjectHoneycomb) and is shocked (ObjectHoneycomb; name is ours)
bool PlayerStartShockedAtHoneycomb(const nn::math::VEC3* position); // 0x005C61E4
// the own player puts on top and bottom (not while swimming; the third value is unused; ItemDragWindow; name is ours)
bool PlayerStartChangeTopAndBottom(const SvFgName* top, const SvFgName* bottom, u32 unused); // 0x005C74F0
// sets UnknownAAEAD4::FLAG1_UNKNOWN_1 (AcPlayer::EndInitialize; meaning unknown)
void Func5C7568(); // 0x005C7568
// whether UnknownAAEAD4::FLAG0_UNKNOWN_3 is set (NpcLockPlayerPermitBit; meaning unknown)
bool Func5C7704(); // 0x005C7704
// the own player sleeps, fishes, sits in the boat or is in a dive, a jellyfish sting, a hole, BOAT_GET_UP or
// SIGNBOARD_WAIT: BsMenuReaction shows the icons with the other frame of its group animation (name is ours)
bool PlayerIsBusyForReaction(); // 0x005C777C
// ends demo order 5 if it runs (name is ours)
void PlayerEndDemoOrder5(); // 0x005C2884
// the own player puts away what it got in a transaction with kind (PLAYER_TRANS_KIND_*), TALK follows if isTalkAfter
// (AcPlayer::StartTransactionPutaway; name is ours)
void PlayerStartTransactionPutaway(u8 kind, bool isTalkAfter); // 0x005C7E24
// the own player walks to target (NULL: stays) and receives something in a transaction with kind
// (AcPlayer::StartTransactionReceive; name is ours)
void PlayerStartTransactionReceive(u8 kind, const nn::math::VEC3* target); // 0x005C7E58
// the own player takes medicine (false while swimming; AcPlayer::StartUseMedicine; name is ours)
bool PlayerStartUseMedicine(u8 isCured); // 0x005C8C40
// the sound of changing into item (-1: none, the item is not a usual one; name after the address)
s32 Func5C5004(SvFgName item); // 0x005C5004
// (game code, not decompiled yet) the sound of changing into item (Func5C5004)
s32 Func536740(const SvFgName* item); // 0x00536740
// the head position of the actor of the player (the actor's DemoActor::vf_0x5C; NULL without it; name after the address)
const nn::math::VEC3* Func5C22E4(netgame::PlayerNo player, bool unknown); // 0x005C22E4
// the map position of the actor of the player (AcPlayer::m_MapPositionF; NULL without it; name is ours)
const nn::math::VEC3* PlayerGetMapPosition(netgame::PlayerNo player, bool unknown); // 0x005C2308
// the house of a player of the town or of a visitor (NULL: none)
SvPlayerHouse* PlayerGetHouse(SvPlayer* player); // 0x005C2320
bool PlayerIsBirthdayBlowout(); // 0x005C23E0
bool PlayerIsSwimming(netgame::PlayerNo player); // 0x005C2410
bool PlayerStartBoxing(const nn::math::VEC3* target); // 0x005C2438
bool PlayerStartFtrBedLiedownPrepare(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown); // 0x005C2508
bool PlayerStartCoffeeServe2(u8 unknown); // 0x005C256C
bool PlayerStartBirthdayBlowout(); // 0x005C2598
bool PlayerChangeAccessory(const SvFgName* item, u32 unknown); // 0x005C25DC
bool PlayerStartChangeTool(const SvFgName* item, u8 unknown); // 0x005C263C
bool PlayerChangeTopWear(const SvFgName* item, u32 unknown); // 0x005C2684
bool PlayerStartChestClose(u8 unknown); // 0x005C270C
bool PlayerStartTalk(bool isTalk); // 0x005C274C
// the own player changes into the outfit (the parts that differ, at most three; ModuleShop)
bool PlayerChangeOutfit(const SvPlayerOutfit* outfit, u8 isQuick); // 0x005C27A8
void PlayerRequestFanfareComplete(); // 0x005C27F4
// clears bit 5 of g_PlayerWork.unkFlags (Func5C1B5C sets it; ModulePrologue/ModuleWinter)
void Func5C281C(); // 0x005C281C
s32 PlayerGetActorNum(); // 0x005C2850
u32 PlayerGetBoatSeatOfIndex(u32 index); // 0x005C28A0
// the shared graphics file of the body model of the players (g_PlayerCommonModelLoader)
g3d::ResourceLoader* PlayerGetBodyResource(); // 0x005C2938
const nn::math::VEC3* PlayerGetFloatPosition(netgame::PlayerNo player, bool unknown); // 0x005C2944
stage::Name PlayerGetEntranceTarget(); // 0x005C29C0
bool PlayerIsFortuneSeizaWait(); // 0x005C2A08
bool Func5C2A38(u16* value); // 0x005C2A38
bool PlayerGetSittingPosition(nn::math::VEC3* position, u32 player); // 0x005C2AD0
bool PlayerIsExitConnectionWalk(netgame::PlayerNo player); // 0x005C2B6C
bool PlayerStartWarming(); // 0x005C2B98
bool PlayerChangeShoes(const SvFgName* item, u32 unknown); // 0x005C2BF0
bool PlayerChangeSocks(const SvFgName* item, u32 unknown); // 0x005C2C58
bool PlayerInterruptAction(); // 0x005C2CC0
// the player actions of the games of a talk: rock-paper-scissors starts
bool PlayerStartJankenPose(); // 0x005C2CF4
bool PlayerStartPutawayHeldItemTalk(); // 0x005C2D38
bool PlayerStartTransactionMail(); // 0x005C2D68
bool PlayerStartThrowInsectfish(const SvFgName* item, const nn::math::VEC3* position, bool unknown); // 0x005C2DAC
// the shared graphics files (Player/LUT/LUT.bcres) that the models of the banks are set up against (name is ours)
g3d::ResourceLoader* PlayerGetLutLoader(); // 0x005C22D8
extern g3d::ResourceLoader g_PlayerLutLoader;
extern g3d::ResourceLoader g_PlayerCommonModelLoader;
// the player actor is created at the start of the stage (AcPlayer::Create; NULL without a valid player number)
// (name is ours)
oml::framework::Process* PlayerSetStart(netgame::PlayerNo no, const nn::math::VEC3_* position,
                                        const math::Angle16Vec3* rotation, u32 action, u32 arg); // 0x005C2260
// the demo order 5 runs or is started (demo::IsOrder5Running/MakeOrder5; PlayerSimpleMessage calls it before a
// message; name after the address)
bool Func5C22B4(bool force); // 0x005C22B4
// the own player plays the hand of rock-paper-scissors (PlayerAction::JANKEN_HOI; not while swimming; name is ours)
bool PlayerStartJankenHoi(); // 0x005C206C
// the own player closes a mailbox (AcPlayer::StartPostClose; not while swimming) (ModuleOutdoor; name is ours)
bool PlayerStartPostClose(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown); // 0x005C20B0
// the own player kneels before the fortune teller (AcPlayer::StartFortuneSeiza1; NULL: its own position /
// angle; name is ours)
bool PlayerStartFortuneSeiza1(const nn::math::VEC3* position, const math::Angle16* angle); // 0x005C2100
// the own player falls asleep in its posture (SWIM_SLEEP, CHAIR_SLEEP_2 / CHAIR_SLEEP_WAIT, SLEEP) if one of three
// checks of PlayerCanStartPoseTalk agrees (false while it sleeps; name is ours)
bool PlayerStartSleep(); // 0x005C216C
bool PlayerStartRodOut(u8 next); // 0x005C2DF0
bool PlayerStartMenuShowOffPutAway(u8 next); // 0x005C2E94
bool PlayerReceiveTool(const SvFgName* item); // 0x005C2F54
// how the own player takes a new tool (PlayerGetToolReceiveMode; names are ours)
enum PlayerToolReceiveMode
{
    PLAYER_TOOL_RECEIVE_NONE = 0,    // no player, or the pockets are full
    PLAYER_TOOL_RECEIVE_HAND = 1,    // the hand is empty: the tool goes into the hand
    PLAYER_TOOL_RECEIVE_SWAP = 2,    // the held tool goes into the pockets, the new one into the hand
    PLAYER_TOOL_RECEIVE_POCKETS = 3, // the new tool goes into the pockets (Func76BA8C of the held tool)
};
PlayerToolReceiveMode PlayerGetToolReceiveMode(); // 0x005C75F4
bool PlayerCanReceiveTool(); // 0x005C3DC8
bool PlayerSendStarMail(SvPlayer* player); // 0x005C304C
// the own player shows an emoticon (EMOTICON) with ActionEmoticon::npcNotify 1 and stands (not sitting, swimming or
// sleeping; name is ours)
bool PlayerIsStandingNpcEmoticon(); // 0x005C8D14
// 1 when the camera position of the own player is at most 32.1 high, 0 from 111.9 up, linear in between (0 without
// the player; g_PlayerWork.unk_0x2AA04)
f32 PlayerGetHeightRatio(); // 0x005C45E8
// the same with 48.1 instead of 32.1 (g_PlayerWork.unk_0x2AA08; name is ours)
f32 PlayerGetCameraHeightRatio(); // 0x005C8A98
// the player actor of a player number is set (AcPlayer at its creation, NULL at the end; name is ours)
void PlayerSetActor(netgame::PlayerNo player, AcPlayer* actor); // 0x005C214C
// bit 4 of g_PlayerWork.flags.flags0 (Resetti) / bit 5 of g_PlayerWork.unkFlags
bool Func5C2834(); // 0x005C2834
// (a balloon present has landed) the own player still in SLINGSHOT_SHOOT_END (not swimming) goes idle
// (AcPlayer::StartIdleOrRetrieveTool with GetInterruptIdleFrame; false: not in that action; name is ours)
bool PlayerIdleAfterSlingshotShoot(); // 0x0067D0F8
// PlayerWork::UNK_FLAG_5 is set (name after the address)
bool Func5C2244(); // 0x005C2244
// bit 1 of g_PlayerWork.flags.flags1 is set
// the own player puts the tool in the hand into the first empty pocket slot and remembers it (false: no tool in the
// hand or no free slot; name is ours)
bool PlayerPutAwayTool(PlayerPocketSlot* pocketSlot); // 0x005C0CEC
// the next / previous tool in the pockets of the own player after the slot of pocketSlot; the tool in the hand goes
// into its slot (the empty item: none was found; names are ours)
SvFgName PlayerSwapPrevTool(PlayerPocketSlot* pocketSlot); // 0x005C0DFC
SvFgName PlayerSwapTool(PlayerPocketSlot* pocketSlot, bool isNext); // 0x005C0E04
// the slot of the pockets of the own player is remembered (a new tool from ItemDragWindow; name is ours)
void PlayerSetPocketSlot(PlayerPocketSlot* pocketSlot, u32 slot); // 0x005C1118
SvFgName PlayerSwapNextTool(PlayerPocketSlot* pocketSlot); // 0x005C1164
// the own player is male (gender 0 in its personal id; true without a player: the boy/girl layouts, the badges
// STR_BadgeM/F and the voice; name is ours)
bool PlayerIsMale(); // 0x005C116C
// the sound object of the player (NULL: no actor; name is ours)
class AudioObjPlayer* PlayerGetAudioObj(netgame::PlayerNo player); // 0x005C119C
// the own player lies down on a bed at position (the action must be TALK or WAIT unless isForced; with an umbrella
// or a tool in the hand on an outdoor stage, it is put away first; false: no player or not started; name is ours)
bool PlayerRequestBedLiedown(const nn::math::VEC3* position, math::Angle16 angle, bool isRightSide,
                             bool isForced); // 0x005C11B8
// bit 6 of flags0 and bit 5 of flags1 of g_PlayerWork.flags are cleared (meaning unknown)
void Func5C1344(); // 0x005C1344
// the tool in the hand of the own player (the empty item without the player; name is ours)
SvFgName PlayerGetHeldTool(); // 0x005C1368
// the player enters a door (DOOR_ENTER; name is ours)
bool PlayerIsDoorEnter(netgame::PlayerNo player); // 0x005C13F4
// the own player gets up from the bed while it talks lying down (LIE_TALK; IDLE follows; name is ours)
bool PlayerStartFtrBedStandup(u8 unknown5); // 0x005C1420
// the own player knocks on a door (sound 0 and more) or enters it (false: swimming or not started; imported by the
// modules; name is ours)
bool PlayerStartDoorEnter(const nn::math::VEC3* position, math::Angle16 angle, u8 enterKind, s32 sound,
                          u32 value); // 0x005C14A0
// (the finish of demo ORDER_9) the own player leaves a room edit or starts its next action (true: done; names are
// ours)
bool PlayerEndDemoActionEntry(demo::Order* order); // 0x005C1534
bool PlayerEndDemoAction(); // 0x005C1538
// a sleeping own player wakes up (StartRest; false: not sleeping or no player; name is ours)
bool PlayerWakeUp(); // 0x005C15E0
// the state of the fishing of the own player (imported by the modules; names are ours)
enum PlayerFishingState
{
    PLAYER_FISHING_NONE = 0,    // no rod action
    PLAYER_FISHING_WAIT = 1,    // ROD_WAIT, ROD_FALL, ROD_CATCH
    PLAYER_FISHING_NO_FISH = 2, // ROD_CATCH_FALL, ROD_CAUGHT with another item, ROD_WAIT with ACTION_FLAG_UNKNOWN_36
    PLAYER_FISHING_CAUGHT = 3,  // ROD_CAUGHT with a fish
};
PlayerFishingState PlayerGetFishingState(); // 0x005C161C
// (the angle and the z of the third stamp of the own player, z only with its byte 0x13 set; meaning unknown)
f32 Func5C16C8(math::Angle16* angle); // 0x005C16C8
// the body animation of the own player changed from SCOOP_BURY_1 in the last frame (true without the player;
// BsMenuItem; name is ours)
bool PlayerIsBuryAnimEnded(); // 0x005C1714
// the map position of the player (AcPlayer::m_MapPositionF; position may be NULL) and AcPlayer::Func7636B4; false
// without the player (BsFishFieldMgr, BsInsectFieldMgr; name after the address)
bool Func5C1760(nn::math::VEC3* position, u8 player); // 0x005C1760
// the player sleeps in a bed (PlayerAction::FTR_BED_SLEEP); its position is copied (may be NULL)
// (ModuleAutoCamp, ModuleIndoor; name is ours)
bool PlayerIsFtrBedSleep(nn::math::VEC3* position, u8 player); // 0x005C17AC
// the own player leaves through a door (AcPlayer::StartDoorExit); true while ACTION_FLAG_UNKNOWN_56 is set,
// false while swimming or with PlayerWork::UNK_FLAG_4 (ModuleOutdoor; name is ours)
bool PlayerStartDoorExit(u8 unknown0, u8 unknown1); // 0x005C1800
// the own player is startled (HumanAnimName::STARTLE_1; not while swimming; the tag 2 of a talk with the emoticon 54)
// (name is ours)
bool PlayerStartStartle(u8 pose); // 0x005C1870
// the letter of Nintendo with the instruction manual (Mail_SP_Nintendo, body 1 or 2 after
// SvPlayerFlags::unk_0x2B_4) is sent to the player (ModuleIndoor, ModulePrologue, ModuleTrain; name is ours)
bool PlayerSendInstructionManualMail(SvPlayer* player); // 0x005C18DC
// the bingo music of the field ends and the fanfares of the own player stop (ModuleWinter; name is ours)
void PlayerEndBingo(); // 0x005C19EC
// the model of the player (NULL without the actor; name is ours)
class HumanModel* PlayerGetHumanModel(u8 player); // 0x005C1A2C
// the action of the player is PlayerAction::APPROACH_DOOR (the event 7 of Saharah waits until it ends; name is ours)
bool PlayerIsApproachDoor(u8 player); // 0x005C1A44
// the action of the player is TALK, SIT_TALK, LIE_TALK or SWIM_TALK (name is ours)
bool PlayerIsTalk(u8 player); // 0x005C1A70
// the action of the player is PlayerAction::WAIT_NPC (name is ours)
bool PlayerIsWaitNpc(u8 player); // 0x005C1AAC
// the action of the player is PlayerAction::WAIT (ModuleIndoor, ModulePrologue; name is ours)
bool PlayerIsWait(u8 player); // 0x005C1AD8
// the action of the player is ROOM_EDIT_BEGIN or ROOM_EDIT (name is ours)
bool PlayerIsRoomEdit(u8 player); // 0x005C1B04
// the action of the player is PlayerAction::THINK (name is ours)
bool PlayerIsThink(u8 player); // 0x005C1B30
// sets PlayerWork::UNK_FLAG_5 and clears PlayerWork::UNK_FLAG_1 (ModuleCeremony, ModulePrologue; name after the
// address)
void Func5C1B5C(); // 0x005C1B5C
// (only without demo::REVOKED_PLAYER_CONTROL) the player approaches a door (AcPlayer::StartApproachDoor; not while swimming)
// (ModuleOutdoor; name is ours)
bool PlayerStartApproachDoor(const nn::math::VEC3* position, const math::Angle16* angle, u8 next, u8 walkKind,
                             u8 player); // 0x005C1B78
// as PlayerStartApproachDoor, next is NEXT_TALK with isTalk, else NEXT_WAIT (Katie and Saharah: next to them after the talk; name is ours)
bool PlayerStartApproachDoorEx(const nn::math::VEC3* position, const math::Angle16* angle, bool isTalk,
                               u8 walkKind, u8 player); // 0x005C1BEC
// (only without demo::REVOKED_PLAYER_CONTROL unless unknown5) the own player waits for an NPC and turns to angle
// (AcPlayer::StartWaitNpc; not while swimming; unknown3 is !isUnknown; name is ours)
bool PlayerStartWaitNpc(const math::Angle16* angle, bool isUnknown, u8 turnDivisor, u8 unknown4,
                        u8 unknown5); // 0x005C1C68
// the own player stands to attention (PlayerAction::ATCH_POSE; not while swimming; the look-away game of a talk)
// (name is ours)
bool PlayerStartAtchPoseAction(); // 0x005C1CEC
// the own player opens a mailbox (AcPlayer::StartPostOpen; not while swimming) (ModuleOutdoor; name is ours)
bool PlayerStartPostOpen(const nn::math::VEC3* position, math::Angle16 angle); // 0x005C1D30
// (only without demo::REVOKED_PLAYER_CONTROL) the own player is not putting away the held item or the umbrella
// (PUTAWAY_HELD_ITEM, UMBRELLA_PUTAWAY; a demo function; name after the address)
bool Func5C1E18(); // 0x005C1E18
// the action of the player is one of the bed (FTR_BED_LIEDOWN to FTR_BED_STANDUP, not FTR_BED_FAIL)
// (ModuleAutoCamp; name is ours)
bool PlayerIsInBed(u8 player); // 0x005C1E5C
// sets UnknownAAEAD4::FLAG0_UNKNOWN_4 (only Resetti; name after the address)
void Func5C1EB0(); // 0x005C1EB0
// the own player serves a coffee (PlayerAction::COFFEE_SERVE_1; ModuleCafe; name is ours)
bool PlayerStartCoffeeServe(); // 0x005C1EC8
// the own player puts on item as the hat (AcPlayer::StartChangeOutfit, animated; not while swimming; the second
// argument is not read, the callers give 0; name is ours)
bool PlayerChangeHat(const SvFgName* item, u32 unknown); // 0x005C1EF8
// the own player puts on the Mii mask of the Mii and takes the accessory off (not while swimming; name is ours)
bool PlayerPutOnMiiMask(u16 mii); // 0x005C1F58
// the own player opens a chest at AcPlayer::m_Unknown1528 (AcPlayer::StartChestOpen; not while swimming)
// (ModuleFtr; name is ours)
bool PlayerStartChestOpen(u8 unknown); // 0x005C1FF0
// the player starts to walk into the train (AcPlayer::StartTrainWalkBegin; ModuleStation; name is ours)
bool PlayerStartTrainWalkBegin(u8 player, u8 unknown); // 0x005C2044
// the seats on the boat (netgame::g_UnknownA83000; name is ours)
BoatSeats* PlayerGetBoatSeats(); // 0x005C1A20
// the player has a seat on the boat (a player number of 4 and more: true; name is ours)
bool PlayerHasBoatSeat(netgame::PlayerNo player); // 0x005C9C70
// the own player gives its seat on the boat up and tells the others (BOAT_GET_UP; name is ours)
void PlayerClearBoatSeat(); // 0x005C771C
// packet PACKET_BOAT_SEAT: the host gives a seat to a guest that asks for one, the others set or clear it
// (name is ours)
void PlayerHandleBoatSeatPacket(netgame::PlayerNo sender, const void* data, u32 size, u32 target, u8 stage); // 0x005C0B1C
// the own player asks for a seat in the boat when it has none (the host or a single player takes one, a guest sends
// packet 56; AcPlayer::BeginBoatSitPrepare; name is ours)
void PlayerRequestBoatSeat(); // 0x005C4558
// the seat of the player on the boat (the player number when it has none or nobody sits; name is ours)
u32 PlayerGetBoatSeat(netgame::PlayerNo player); // 0x005C1DA0
// if bit 1 of g_PlayerWork.flags.flags1 is set and value is not 0, value goes to m_Unknown5BA[1] of the own player; the bit
// is cleared (meaning unknown; AcPlayer::EndPutawayHeldItemTalk passes 0)
void Func5C7E8C(u32 value); // 0x005C7E8C
// the same with bit 2 and m_Unknown5BA[2] (Saharah passes AcNpcSpRollan::s_Params.unknown0 after the redecoration)
void Func5C4E10(u32 value); // 0x005C4E10
