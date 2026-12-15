#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"

// Helpers of the main program that only the CRO modules call (ModuleOutdoor, ModuleWinter, ModuleIndoor; through the
// import thunks of static.crs). They lie between the code of AcNpcSpPreSisyo and AcNpcSpResetsan; their original file
// and purpose are unknown, all names are ours.

// a variable of ModuleWinter (static.crs patches its address; meaning unknown)
extern f32 g_ModuleWinterUnk12060; // ModuleWinter +0x12060

// the point from base towards target: base + normalize(target - base) * (g_ModuleWinterUnk12060 * 0.3) (a zero
// vector when target equals base)
void Func27F8C0(nn::math::VEC3* out, const nn::math::VEC3* target, const nn::math::VEC3* base); // 0x0027F8C0

// tests the outfit and the pockets of the own player (PlayerOwnWork::pPlayer) in a fixed order and returns the first match:
// 0 no hat, 1 a hat that passes the item tests and is none of the seven Halloween costume pieces (masks/hoods/pumpkin
// head), 2/3 tops (3: item kind KIND_ONE_PIECE_OUTFIT), 4/5 two more outfit parts, 7 the pockets have an empty slot,
// 6 a pocket slot from Func27FCC4 (into *slot), 8 nothing (or no player); *slot is -1 except for 6
s32 Func27F978(s32* slot); // 0x0027F978
// a random pocket slot of the own player (PlayerOwnWork::pPlayer) with a usual item that passes the item tests and is neither the
// Jack-in-the-box nor a Halloween costume piece (-1: none or no player)
s32 Func27FCC4(); // 0x0027FCC4
