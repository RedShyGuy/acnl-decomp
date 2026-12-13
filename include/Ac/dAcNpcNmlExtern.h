#pragma once

#include "types.h"

// Game functions and globals that AcNpcNml calls but that are not decompiled yet (names are ours, after the address).

struct SvFgName;
struct SvNpc;
struct SvNpcHomeHistory;
struct SvPlayer;
namespace nn { namespace math { struct VEC3_; } }

// (the item of a villager: clear / set; Thumb)
void Func112E1C(SvNpc* npc, const SvFgName* item); // 0x00112E1C (Thumb)
void Func112E14(SvNpc* npc, const SvFgName* item); // 0x00112E14 (Thumb)

void Func51E248(s32 value); // 0x0051E248

// (the entry of the current player in the memory of a villager: update / add / after the talk; Thumb)
void Func30869C(SvNpcHomeHistory* entry, SvPlayer* player, bool a, bool b, s32 c, s32 d); // 0x0030869C (Thumb)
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
SvFgName Func5C1368(); // 0x005C1368

// (positions, defined in dAcNpcNml.cpp)
extern nn::math::VEC3_ g_Unknown986380;
extern nn::math::VEC3_ g_Unknown98638C;
extern nn::math::VEC3_ g_Unknown986398;
extern nn::math::VEC3_ g_Unknown9863A4;
