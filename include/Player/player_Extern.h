#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"

// (a data import of static.crs: a byte of ModuleReMoCnt.cro at +0x00A9F8, patched into the literal of the reader; not
// 0: AcPlayer::TryStartResetCenterVoice may start the voice recognition; name is ours)
extern u8 g_ModuleReMoCntA9F8;

// Game functions that PlayerModel calls and that are not decompiled yet (names after the addresses while the purpose is
// unknown; the other names are ours).

class SvFgName;
class AcInsectFieldBase;
struct SvPlayerAppearance;
struct SvPlayer;
struct SvPlayerOutfit;
struct SvMiiData;
struct SvPlayerMii;
namespace script {
class Phrase;
}
struct ExchangeBankKeywordUnknown3;
class ExchangeModelBankBase;
namespace g3d {
class ResourceLoader;
class SkeletalModel;
} // namespace g3d

// the brightness of a player while he goes through a door of kind (below 7; kind 4 keeps 1.0) at the frame of the
// animation (name is ours)
f32 GetDoorEnterBrightness(u32 kind, bool isUnknown7, f32 frame); // 0x005C7C38
// the first and the last frame of the animation of a door of the kind in which the player goes into the dark
// (PLAYER_DOOR_ENTER_FRAMES_*; kind 3 and 6: the third) or comes out of it (PLAYER_DOOR_EXIT_FRAMES_*; kind 6: the
// first; names are ours)
void GetDoorEnterFrames(f32* start, f32* end, u32 kind); // 0x006828AC
void GetDoorExitFrames(f32* start, f32* end, u32 kind); // 0x006865AC
// the brightness of the player leaving a door of the kind at the frame (1.0 for the kind 4; name is ours, after
// GetDoorEnterBrightness)
f32 GetDoorExitBrightness(u32 kind, f32 frame); // 0x005C7F08
// (called with the Mii of the player when the banks are set up; meaning unknown)
void Func583828(const SvPlayerMii* mii); // 0x00583828
// the Mii of the index in the Mii database (CFL_GetStoreData) is copied into mii; the byte behind it
// (SvPlayer::hasMii) is set (name after the address)
void Func583784(SvPlayerMii* mii, u16 index); // 0x00583784
// (an inline copy of the outfit code) the socks of an outfit unless its tops are of item::ParamKind 8, else
// SvFgName::s_Empty (name after the address)
const SvFgName* Func71B400(const SvPlayerOutfit* outfit); // 0x0071B400
// the face of an appearance (below 12, 0 otherwise)
s32 Func713758(const SvPlayerAppearance* appearance); // 0x00713758
// the colors of the tables 0x00AD65EA (the tan, below 8), 0x00AD6602 (the hair color, below 16) and 0x00AD65D8 (the eye
// color, below 6); the first entry otherwise
void Func20D3E8(ExchangeBankKeywordUnknown3* out, s32 tan); // 0x0020D3E8
void Func20D3A0(ExchangeBankKeywordUnknown3* out, s32 hairColor); // 0x0020D3A0
void Func20D358(ExchangeBankKeywordUnknown3* out, s32 eyeColor); // 0x0020D358
// the skin color of a Mii (out: four bytes, the color in the last three in reverse order; false: none)
bool Func753C10(const SvPlayerMii* mii, u8* out); // 0x00753C10
// the Mii when the byte behind it (SvPlayer::hasMii) is 1, else NULL
const SvMiiData* Func753C84(const SvPlayerMii* mii); // 0x00753C84
// (builds a net packet of the Mii with CFL_InitNetPacket when hasMii is 1; meaning of the result unknown)
bool Func5836B4(SvPlayerMii* mii); // 0x005836B4
// (the tag callbacks of the anniversary letter Mail_SP_Secretary: to the mayor / to the other players)
void Func185130(script::Phrase* phrase); // 0x00185130
void Func183138(script::Phrase* phrase); // 0x00183138
// the items of an outfit for the banks of the player (SvFgName::s_Empty when the item does not fit; the accessory of type
// 2, the tops of type 3, the shoes of type 6; the bottoms and the legs with more rules)
const SvFgName* Func71AEF8(const SvPlayerOutfit* outfit); // 0x0071AEF8
// (a test of the tops item: true draws the bottoms; meaning unknown)
bool Func76A68C(const SvFgName* item); // 0x0076A68C
// the shown model of a bank takes the skeleton of parent
void Func328778(ExchangeModelBankBase* bank, g3d::SkeletalModel* parent); // 0x00328778
// the brightness of the shown model resource index of a bank (1 without a model)
f32 Func3287B0(ExchangeModelBankBase* bank, u32 index); // 0x003287B0
// the tool animation of an item for the players (HumanAnimName, 0: none; from the kind entry of the item)
u16 Func6E61CC(const SvFgName* item); // 0x006E61CC
// the rhythm animation of the head of index & 3 (RHYTHM_HEAD_1..4, the table 0x00866D00)
u16 Func6E58D0(u32 index); // 0x006E58D0
// the animation id puts the model on the curve of the world (bit 3 of HumanAnimInfo::flags; false for invalid ids)
bool Func6E5880(u16 id); // 0x006E5880

// (PlayerSetSaveNo with the new own player; meaning unknown)
void Func23DBA8(SvPlayer* player); // 0x0023DBA8
// starts the demo order 5 unless it runs (demo::IsOrder5Running/MakeOrder5; PlayerSimpleMessage calls it before a
// message)
// (AcPlayer::Func64E4AC: the own player entered the unit x, z of the village)
void Func6A6A28(s32 x, s32 z); // 0x006A6A28
// (AcPlayer::Func64E4AC: clears the object 0x00995D24 and BsObjCheckMgr +4: the collision world into which the insects
// of the field enter themselves each frame, 0x006C9F30)
void Func6C9FB4(); // 0x006C9FB4
// the insect of that world deepest in the capsule from start to end (NULL: none) (name is ours)
AcInsectFieldBase* FindInsectInCapsule(const nn::math::VEC3* start, const nn::math::VEC3* end, f32 radius); // 0x006C9E04
// the human animation is HumanAnimName::NML_DASH_1 or NML_DASH_1_G (name is ours)
bool IsDashAnim(u16 anim); // 0x006E5794
// the human animation is NML_WALK_1, NML_RUN_1, NML_DASH_1(_G), SNOWBALL_ROLL_1 or NET_POSE_WALK_1 (name is ours)
bool IsMovingAnim(u16 anim); // 0x006E5BF8
// the human animation is NML_WAIT_1 or NET_POSE_WAIT_1 (name is ours)
bool IsWaitAnim(u16 anim); // 0x006E5C2C
// the human animation is NML_RUN_1 (name is ours)
bool IsRunAnim(u16 anim); // 0x006E62C4
// the human animation is one of DOOR_IN_1 .. PHOTOBOX_OUT_1 (going through a door or an entrance; name is ours)
bool IsDoorAnim(u16 anim); // 0x006E6244
// (the snowballs, g_SnowBalls) a snowball the player walks into rolls with it: position, angleY and speed of the
// player become those of the pushing (not decompiled yet; name after the address)
// (an object of two entries at 0x9C9FD4, written by the code at 0x4E1xxx; names are ours)
struct Unknown9C9FD4Entry
{
    // kind (from the side of the seat the player sits down from in AcFtrChair::UpdateSitDown: KIND_FRONT ->
    // ActionFtrChairSitdown::SIDE_FRONT, KIND_LEFT -> SIDE_LEFT, KIND_RIGHT -> SIDE_RIGHT)
    enum Kind : u8
    {
        KIND_FRONT = 0,
        KIND_LEFT = 1,
        KIND_UNKNOWN_2 = 2, // (a seat of IsChair22 takes it like KIND_FRONT)
        KIND_RIGHT = 3,
        KIND_NONE = 4,      // (Func4E1CF0)
    };

    s32 id;                        // 0x00 (-1: none; the index of the furniture actor in the table 0x009C8A14)
    u8 kind;                       // 0x04 Kind
    u8 _5[3];
    f32 unknown8[6];               // 0x08
    nn::math::VEC3_ position;      // 0x20
    nn::math::VEC3_ unknown2C;     // 0x2C (AcFtrBed: the place the player lies down at)
    u16 angle;                     // 0x38
    u8 _3A[2];
    f32 unknown3C;                 // 0x3C
};
struct Unknown9C9FD4
{
    Unknown9C9FD4Entry entries[2]; // 0x00
};
extern Unknown9C9FD4 g_Unknown9C9FD4;
class AcFtr;
// (an inline copy) the entry of the furniture actor ftr (its index in the table 0x009C8A14 of the stage; NULL: none;
// name after the address)
Unknown9C9FD4Entry* Func746100(Unknown9C9FD4* object, AcFtr* ftr); // 0x00746100
// the entries become empty
void Func4E1CF0(Unknown9C9FD4* object); // 0x004E1CF0
const Unknown9C9FD4Entry* Func4E1DF0(Unknown9C9FD4* object, u32 unknown); // 0x004E1DF0
// the furniture actor of an entry (1, then 0) is of AcFtr::FTR_KIND_INSTRUMENT
bool Func4E1B74(Unknown9C9FD4* object); // 0x004E1B74
// a test of the stage (not stage::KIND_OUTDOOR_OTHER), of the object 0x009539E4 and of bit 5 of 0x00AAEAD4 (meaning
// unknown; the player sits down on field objects only with it)
bool Func4E1518(); // 0x004E1518
// the first furniture actor of the entries (1, then 0) that can be switched is switched (AcFtr::Switch) and returned
// (NULL: none)
void* Func4E1A58(Unknown9C9FD4* object); // 0x004E1A58
class AcNpc;
// (the import thunk of ModuleIndoor; meaning unknown) Wisp hears that the Magic Lamp ftr was switched
void Func150460(AcNpc* npc, void* ftr); // 0x00150460 (ModuleIndoor +0x016EEC)
bool Func18E4D0(nn::math::VEC3* position, math::Angle16* angleY, f32* speed, math::Angle16 inputAngle, f32 inputMagnitude); // 0x0018E4D0
// HumanAnimName::MENU_THINK_2 with isSecond, else MENU_THINK_1 (name is ours)
u32 GetMenuThinkAnim(bool isSecond); // 0x006E59C0
// (PutIntoPockets on a tour: by the kind of the tour; meaning unknown)
bool Func1B7CA8(const SvFgName* item); // 0x001B7CA8
// (game code of the block 0x004E4xxx; name after the address) called each frame of FTR_BED_SLEEP with
// ACTION_FLAG_IS_INDOOR: the position and whether the player is controlled go to 0x004E7A34
void Func4E7A20(const class AcPlayer* player); // 0x004E7A20
// EndFtrBedStandup of a controlled player (game code, a nop entry before 0x004E3C90; meaning unknown)
void Func4E3C8C(const class AcPlayer* player); // 0x004E3C8C
// EndFtrChairStandup of a controlled player (game code, a nop entry before 0x004E4718, the same body as
// 0x004E3C90 with another flag; meaning unknown)
void Func4E4714(const class AcPlayer* player); // 0x004E4714
// (an inline copy; game code) the player has items in the pockets (or in the hand, 0x0071B394) that are not kept
// (the messages SYS_PLAYER_SIT_DOWN_*: they are traded in for Bells; meaning of 0x00769644 unknown)
bool Func76EA58(const struct SvPlayer* player); // 0x0076EA58
// (AcPlayer::CheckStartActions with PLAYER_CONST_887AE0; game code, meaning unknown)
bool Func4DED78(u32 value); // 0x004DED78
// (game code before netgame) the size record of a caught fish (KIND_FISH) of the current player
void UpdateCaughtFishSize(const SvFgName& fish); // 0x006170B4
// (game code; UpdateScoopWait before the kind 3 of PlayerAction::DIG_OUT_ITEM: an item NAME_TIME_CAPSULE of the current
// player; meaning unknown)
bool Func5BC160(const SvFgName* item); // 0x005BC160
// (game code; name is ours) the size record of a caught sea creature (KIND_DIVE_FISH) of the current player
// (SvPlayer::UpdateCreatureSize)
void UpdateCaughtSeaCreatureSize(const SvFgName& item); // 0x00617298
// (game code; name is ours) the size record of a caught insect (KIND_INSECT) of the current player
void UpdateCaughtInsectSize(const SvFgName& insect); // 0x00702310
// (the outdoor view manager of the stage module) the resource with the grass texture "tex_grass" (NULL: none)
g3d::ResourceLoader* Func1502A8(void* outdoorViewMgr); // 0x001502A8 (ModuleOutdoor +0x03B9A8)
// (the furniture module) called at frame 24 of PlayerAction::BIRTHDAY_BLOWOUT with ACTION_FLAG_IS_INDOOR (no
// arguments; meaning unknown)
void Func1502B0(); // 0x001502B0 (ModuleFtr +0x01AC58)
// (BeginDiveEnd: the scallop leads to a talk only when this holds)
bool Func1502B8(); // 0x001502B8 (ModuleOutdoor +0x032D48)
// (UpdateExitConnectionWalk: the own player arrived in an AutoCamp stage; true: it continues there)
bool Func1502C0(AcPlayer* player); // 0x001502C0 (ModuleIndoor +0x0545D8)
// (BeginBlowDandelion1 for the own player with its unit; on the stages of kind 32 offline or on the host it changes the
// unit, a guest sends it; meaning unknown)
void Func114A90(s32 x, s32 z); // 0x00114A90 (Thumb)
// (UpdateGreet2: with the NPC of the model "szo" at frame 15 off the netgame; meaning unknown)
void Func1502D0(AcNpc* npc); // 0x001502D0 (ModuleDowntownEx +0x000748)
// (AcPlayer::CountSeaCreatureCatch outside of the diving tours with ACTION_FLAG_UNKNOWN_53; meaning unknown)
void Func1502F8(); // 0x001502F8 (ModuleOutdoor +0x0331C8)

// the state byte at the start of the object 0x009539E4: the answer to lying down / getting up / sitting down / standing
// up (Func4E2104 and its copies; names are ours after what the player does)
enum SeatPermission : u8
{
    SEAT_PERMISSION_WAIT = 0,    // the player waits
    SEAT_PERMISSION_ALLOWED = 1, // the player lies down / gets up / sits down / stands up
    SEAT_PERMISSION_DENIED = 2,  // the player gives up (sitting down: rests, StartIdleOrRetrieveTool) or stays (in bed / seated)
};
// (game code, nop entries with the same body as Func4E2104) for sitting down / standing up from a seat
SeatPermission Func4E3C78(const class AcPlayer* player); // 0x004E3C78
SeatPermission Func4E3DF0(const class AcPlayer* player); // 0x004E3DF0
// (game code, a nop entry before 0x004E4770) BeginFtrChairStandupWait indoors with the place to stand up to
void Func4E5140(const class AcPlayer* player, const nn::math::VEC3* position); // 0x004E5140
// (game code, a nop entry; the argument is not used; name after the address) the state byte of the object 0x009539E4
SeatPermission Func4E2104(const void* unused); // 0x004E2104
// (game code, a nop entry; name after the address) another copy of Func4E2104 (UpdateFtrBedTurnPrepare)
SeatPermission Func4E2118(const void* unused); // 0x004E2118
// (game code, a nop entry; name after the address) a second copy of Func4E2104
SeatPermission Func4E2B58(const void* unused); // 0x004E2B58
// (game code, name after the address) the request for the bed at position: clears the state byte of the object
// 0x009539E4 and asks the host (packet 88 in a game with others)
void Func4E4770(const nn::math::VEC3* position); // 0x004E4770
// (game code, name after the address) with the position of player and whether it is controlled (falls into the
// function 0x004E81C0 in the original)
void Func4E81AC(const AcPlayer* player); // 0x004E81AC
// the tests of the place to stand up to from a seat (game code; AcPlayer::StandupCheck): in front of the seat /
// at position to the left / to the right
s32 Func4E5B2C(const AcPlayer* player, const nn::math::VEC3* position, math::Angle16 angle); // 0x004E5B2C
s32 Func4E5910(const nn::math::VEC3* position, math::Angle16 angle); // 0x004E5910
s32 Func4E5BF8(const nn::math::VEC3* position, math::Angle16 angle); // 0x004E5BF8
// the item of the field at position in the town (the empty item elsewhere or without one)
SvFgName Func4E6888(const nn::math::VEC3* position); // 0x004E6888
// the extra distance of the player from the front of a seat when sitting down from the side (0 at the auto camp, 7
// outdoors, else PLAYER_CONST_887CB8; name is ours)
f32 GetSitdownOffset(); // 0x006E61F4
// (game code) the users of the microphone: 0 the speech recognition (SoundMicAsr), 1 SoundMicUser1 (names are ours)
struct MicState
{
    u8 flags;       // 0x0 (bit 1: tested before the megaphone starts the user 0)
    u8 unknown1[3]; // 0x1
    u16 unknown4;   // 0x4 (Func4DF194)
    u8 requested;   // 0x6 a bit per user
    u8 active;      // 0x7 a bit per user
};
extern MicState g_MicState;
// (game code, name after the address) writes value to the halfword +4 of g_MicState
void Func4DF194(u16 value); // 0x004DF194
// (game code) SoundMgr::SGetMicAsrProgress() while the user 0 of g_MicState is active, else 0 (name is ours)
u8 GetMicAsrProgressIfActive(); // 0x004DEEF8
// (game code) SoundMgr::SGetMicAsrResult() while the user 0 of g_MicState is active, else -1 (name is ours)
s32 GetMicAsrResultIfActive(); // 0x004DF174
// (game code) starts the user (0..1) of the microphone; true on success (name is ours)
bool StartMicUser(u32 user); // 0x004DF1A4
// (game code) stops the user (0..1) of the microphone (name is ours)
void StopMicUser(u32 user); // 0x004DF2AC
// a nop that falls into Func4E4770
void Func4E4770Entry(const nn::math::VEC3* position); // 0x004E476C
// (game code, name after the address) calls Func4E4770 with position (the first argument is not used)
void Func4E3F98(const void* unused, const nn::math::VEC3* position); // 0x004E3F98
// (game code, name after the address) a second copy of Func4E3F98
void Func4E3CE4(const void* unused, const nn::math::VEC3* position); // 0x004E3CE4
// (game code, name after the address) a third copy of Func4E3F98 (without the removed call)
void Func7666CC(const void* unused, const nn::math::VEC3* position); // 0x007666CC
// (a caught bug or fish outside the tours) calls a function of a module for each entry of the list 0x009863B0
void Func24FAB8(); // 0x0024FAB8
// the byte +0xA of the item data (Func536854) is one of a set of values (below 155)
bool Func769060(const SvFgName* item); // 0x00769060
// the address of a halfword of another file (0x009539E8; PlayerResetStageWork clears it)
u16* Func4E1750(); // 0x004E1750
