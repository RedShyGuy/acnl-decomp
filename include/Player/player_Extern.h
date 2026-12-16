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
class AcNpc;
// (the import thunk of ModuleIndoor; meaning unknown) Wisp hears that the Magic Lamp ftr was switched
void Func150460(AcNpc* npc, void* ftr); // 0x00150460 (ModuleIndoor +0x016EEC)
bool Func18E4D0(nn::math::VEC3* position, math::Angle16* angleY, f32* speed, math::Angle16 inputAngle, f32 inputMagnitude); // 0x0018E4D0
// HumanAnimName::MENU_THINK_2 with isSecond, else MENU_THINK_1 (name is ours)
u32 GetMenuThinkAnim(bool isSecond); // 0x006E59C0
// (PutIntoPockets on a tour: by the kind of the tour; meaning unknown)
bool Func1B7CA8(const SvFgName* item); // 0x001B7CA8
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
// (a caught bug or fish outside the tours) calls a function of a module for each entry of the list 0x009863B0
void Func24FAB8(); // 0x0024FAB8
// the byte +0xA of the item data (Func536854) is one of a set of values (below 155)
bool Func769060(const SvFgName* item); // 0x00769060
