#pragma once

#include "decomp.h"
#include "field/dFieldTypes.h"
#include "stage/stage_Api.h"

class AcFtr;
class Field;
struct SvFgName;
struct OrgelSpot;
namespace netgame {
struct RoomMusic;
} // namespace netgame

// Functions of the game that the furniture code (ftr/dFtrApi.cpp) calls and that are not decompiled yet (names after
// the addresses until their owners are known; the names of the others are ours).
namespace ftr {

// (Re-Tail, BsNpcMgr) called when a furniture actor is sold in the stage NAME_RECYCLE_SHOP (meaning unknown)
void Func614B04(); // 0x00614B04
// the unit x, z lies in the field of the town (80 x 64 units after a border of 16; name is ours)
bool IsInVillageField(s32 x, s32 z); // 0x006141F0
// (ModuleFtr) the Magic Lamp (AcFtr::FTR_KIND_YUTARO_LAMP) gets the state 1 / 5 through AcFtr::SetMusicState(state, -1);
// AcFtrYutaroLamp uses the slot for its own state machine of 7 states (begin table 0x40023844, update table 0x4002387C of
// the module): 1 the lamp rises and spins about z (translation y grows, angle z falls) -> 2 scale -> 3 back down -> 4 wobble
// (SinIdx/CosIdx about x and z) -> 0 rest; 5 waits a number of frames -> 6 wobble -> 0 (names are ours)
void StartMagicLampRise(AcFtr* lamp); // 0x001501A0 (ModuleFtr +0x00ED9C)
void StartMagicLampShake(AcFtr* lamp); // 0x001501A8 (ModuleFtr +0x015D00)
// the orientation (bits 14..15) of an item with a furniture actor of its own (Func749394) is set (cleared for 4 or
// more; name is ours)
void SetFtrOrientation(SvFgName* item, u32 orientation); // 0x00305544
// the index 0..3 of a museum showroom field (FIELD_NAME_MUSEUM_SHOWROOM_1..4; 0 for others; name is ours)
u32 GetMuseumShowroomIndex(FieldName field); // 0x006FA904
// the rooms of the house of the player saveNo other than stage and the museum exhibition rooms of the player whose
// stereo has a next song (SvRoom::HasNextSong) or plays song get no songs (SvRoom::SetSongs with empty items;
// src/ftr/dFtrRoomMusic.cpp; name is ours)
void ClearSongOfRooms(u32 saveNo, stage::Name stage, const SvFgName* song); // 0x00179C98
// the angle of the orientation (bits 14..15) of an item with a furniture actor of its own (Func749394; 0 for others;
// name is ours)
u16 GetFtrOrientationAngle(const SvFgName* item); // 0x00769024
// the room parameter 4 bit 2 of an item with a furniture actor of its own (AcFtr::IsRoomParamFlag2 of the item; true
// for others; name is ours)
bool IsItemRoomParamFlag2(const SvFgName* item); // 0x00769D7C
// the room music of stage starts at time with song and next (indices; -1 for a song item that is no song, the index of
// next is stored as it is), and the songs of the room (SvRoom::SetSongs) if each is empty or a song and not only next
// is a song (false: no room music / room, or the songs are not set; name is ours)
bool SetRoomMusicSongs(u8 stage, u64 time, const SvFgName* song, const SvFgName* next); // 0x00174CAC
// (the current stage, indoors) the gyroid (AcFtr::IsFtrHaniwa, up to SoundMgr::SGetHaniwaPlayableCount on at once) /
// the theremin (AcFtr::IsFtrTheremin, up to 3) at the unit x, z on layer is switched: off when it is on, else on, a
// random other one switched off first when the limit is reached (SetFtrMusicStateAt / SetFtrMusicState with isSend;
// src/ftr/dFtrSwitchOn.cpp; names are ours)
void SwitchFtrHaniwa(stage::Name stage, s32 x, s32 z, u8 layer, bool isSend); // 0x0017D864
void SwitchFtrTheremin(stage::Name stage, s32 x, s32 z, u8 layer, bool isSend); // 0x00180200
// (the host in a game with others) the music state id of the music box (item::KIND_ORGEL) at the unit x, z of stage
// is reserved in NetWaits for the ping of the others (in frames) + 19 frames; false if the stage already waits for
// another id (true for others and outside a game with others; state is not used; src/ftr/dFtrRoomMusic.cpp; name is
// ours)
bool ReserveOrgelMusicState(stage::Name stage, s32 x, s32 z, u16 id, u32 state); // 0x00165CA0
// (not outdoors) the furniture that is always in the room is placed on the field of the current stage (seats, plants,
// lockers of the train station, cafe, Retail, camping car, town hall (plants after its variant Func6CBA2C), Reset
// Centre, tent of the camping villager, Dream Suite, Museum, Post Office, Shampoodle, Club LOL (with the gyroids of
// SvClubLol), Kicks, Island Shack and the tutorial of Lottie)
void PlaceStageFtr(); // 0x00167F18
// the field of the room of the house of player (FIELD_NAME_PLAYER_HOUSE_0_1F + 6 * player + room; the first field of
// the player for a room of 6 or more; name is ours)
FieldName GetPlayerHouseFieldName(u32 player, u32 room); // 0x006FBF44
// the stage of that field (the table 0x00953728; name is ours)
stage::Name GetPlayerHouseRoomStage(u32 player, u32 room); // 0x006FBDCC
// the item at the unit srcX, srcZ (layer 0) of src moves to dstX, dstZ of dst (the second unit of a two-unit item at
// dx, dz further; with skipKind4 not for items of Func7493C4 4) and the units of the rooms are switched (Func583604,
// Func319770; name is ours)
void MoveFgItem(Field* src, Field* dst, stage::Name srcStage, stage::Name dstStage, s32 srcX, s32 srcZ, s32 dstX,
                s32 dstZ, s32 dx, s32 dz, bool skipKind4); // 0x0016E088
// (the furniture module) the byte +0x834 of the music box (a class of ModuleFtr) equals value
bool Func1501B0(AcFtr* orgel, u8 value); // 0x001501B0 (ModuleFtr +0x01EB48)
// netgame::GetRoomMusic after its nop entry 0x00203B10 (the original calls both)
netgame::RoomMusic* GetRoomMusicBody(stage::Name stage); // 0x00203B14
// the music box of the stage (Func203C18 after its nop entry; NULL: none; name is ours)
OrgelSpot* GetOrgelSpot(stage::Name stage); // 0x00203C1C

} // namespace ftr
