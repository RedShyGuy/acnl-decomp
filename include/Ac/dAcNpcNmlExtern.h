#pragma once

#include "types.h"

// Game functions and globals that AcNpcNml calls but that are not decompiled yet (names are ours, after the address).

struct SvFgName;
struct SvNpc;
struct SvNpcHomeHistory;
struct SvPlayer;
namespace nn { namespace math { struct VEC3_; } }

// (Thumb; 0x00112E14 is its ARM veneer) the item at unk_0x8E6 of the villager is set when it is empty or passes
// Func30BB68; true when it was set
bool Func112E1C(SvNpc* npc, const SvFgName* item); // 0x00112E1C (Thumb)

void Func51E248(s32 value); // 0x0051E248

// (the entry of the current player in the memory of a villager: update / add / after the talk; Thumb)
SvNpcHomeHistory* Func113008(SvNpc* npc, SvPlayer* player, bool a); // 0x00113008 (Thumb)
void Func113EE4(SvNpcHomeHistory* entry, SvNpc* npc); // 0x00113EE4 (Thumb)

// (the packets of the villagers: send to the host / the guests)
void Func7D2088(s32 target, u8* packet); // 0x007D2088
void Func7D2040(s32 target, u8* packet); // 0x007D2040
void Func7D1F6C(s32 target, u8* packet); // 0x007D1F6C

// (build a packet with an item and the index of the villager; false: nothing to send)
bool Func335800(u8* out, const SvFgName* item, s32 index); // 0x00335800
bool Func331AE4(u8* out, const SvFgName* item, s32 index); // 0x00331AE4

bool Func76F030(const void* arg); // 0x0076F030
bool Func11A7F6(void* npc, u8 saveNo); // 0x0011A7F6 (Thumb)

// (positions, defined in dAcNpcNml.cpp)
extern nn::math::VEC3_ g_Unknown986380;
extern nn::math::VEC3_ g_Unknown98638C;
extern nn::math::VEC3_ g_Unknown986398;
extern nn::math::VEC3_ g_Unknown9863A4;
