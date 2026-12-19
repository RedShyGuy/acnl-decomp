#pragma once

#include "decomp.h"
#include "nn/fnd/fnd_DateTime.h"
#include "nn/math/math_Vector3.h"

// game functions that the sound code calls (not decompiled yet; names after the address until their meaning is known)

// the rain level of the weather (0 none; the rain sounds are full at 32, the heavy rain at 128)
s32 Func22A20C(); // 0x0022A20C
// sets up the biquad filters of the game (SoundBiquadFilterWithFade, BiquadNwAdaptor)
void Func321FD4(); // 0x00321FD4
// the kind of day of the music in Club LOL: 1 on Monday, Wednesday, Friday and Saturday, 0 on Sunday, Tuesday and
// Thursday (day of the saved time; selects the tempo of the DJ and the sound group CLUB444_FC/_HS; name is ours)
s32 GetClubLolDayKind(); // 0x001668A0
// a curve from (x0, y0) to (x1, y1)
f32 Func4DC39C(s32 kind, f32 x, f32 x0, f32 x1, f32 y0, f32 y1, f32 curve); // 0x004DC39C
// the voice of the player: true BOY (pitch 1.1), false GAL (pitch 1.05) (a byte of the player data at 0xAAFF18)
// a world position relative to the camera (BsCamera::m_ViewMtx; zero without a camera)
void ToCameraSpace(nn::math::VEC3* out, const nn::math::VEC3* world); // 0x001E5E50
// the 16 notes of a tune packed into 8 bytes
struct SoundMelody;
void UnpackMelody(const u8* packed, SoundMelody* melody); // 0x0076D700
// the event of the game that is going on (event::EventId)
u8 Func3189EC(); // 0x003189EC
// the event of the game is on at the date
// another event of the game that is going on (event::EventId)
u8 Func30BA74(); // 0x0030BA74
// the player can be seen (flags of the player actor and of 0xAAEAD4)
// two kinds of the field at the position (StageOpusVillageDowntown compares them with 1/5 and 4)
void Func307340(s32* kindX, s32* kindZ, const nn::math::VEC3_* pos); // 0x00307340
// a state of the game for StageOpusDream (bool)
bool Func6A6640(); // 0x006A6640
// a state of the game for StageOpusPrologue2 (1: the first arrival?)
// a table of the game at 0xA8449C: +4 points to 399 entries of 88 bytes, one for each villager, with its clothes at +0, an item at +4
// (StageOpusPavilion) and the key of the room layout at +0x56 (FieldFactory, ishutfact2; like SvNpc+0x24F0)
struct UnknownA8449CEntry
{
    u8 tops[4]; // an SvFgName: the default clothes (AcNpcDemoDoll)
    u8 item[4]; // an SvFgName
    u8 _8[0xC];
    u8 furniture[10][4]; // 0x14 the ten furniture items of the room (SvFgName words; Func112300)
    u8 _3C[0x18];
    u16 id;        // 0x54 the villager id
    s8 roomLayout; // 0x56
    u8 _57;
};
struct UnknownA8449C
{
    u32 _0;
    UnknownA8449CEntry* entries;
    u8 _8[8];
    const UnknownA8449CEntry* list[399]; // 0x10 a pointer to the entry of each villager (PickNewVillager, Func5B7CA4)
};
extern UnknownA8449C g_UnknownA8449C;
// a value of the stage (StageOpusMgr::SelectOpus passes it to event::Func300928)
s32 Func31336C(u8 stage); // 0x0031336C
// a flag of the game at 0x951157 (StageOpusMgr::SelectOpus: the opus 46)
extern u8 g_Unknown951157;
