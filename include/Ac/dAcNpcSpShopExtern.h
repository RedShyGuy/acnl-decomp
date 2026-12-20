#pragma once

// Game functions and globals that AcNpcSpShop and its talk recept call (not decompiled yet; names are ours, after the
// address while the purpose is unknown).

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "Other/dShopUnitMap.h"

struct SvFgName;
struct SvPlayerInventory;
struct SvShopZakka;
struct SvTownShopsUnk13428;

// the index-th unit of the kind in the unit map of the current stage (false: none)
bool Func3007BC(s32* x, s32* z, u8 kind, u32 index); // 0x003007BC
// the item at the unit of the current field
SvFgName Func6FABF0(s32 x, s32 z); // 0x006FABF0
// the index-th item of a list of items of the shops
// the world position of the item at the unit (on the furniture it stands on)
// (false for a NULL position, else true)
bool Func53615C(nn::math::VEC3* out, s32 x, s32 z); // 0x0053615C
// the item goes into the pockets (0x002BFDE0; when that fails, 0x002BFC68 and 0x002BFDE0 again)
s32 Func2BFED8(SvPlayerInventory* inventory, const SvFgName* item, u32 value); // 0x002BFED8

// the indoor view manager of ModuleIndoor (Func285104): the wallpaper (E0 shows it, B8 takes it away) or the carpet (D8
// shows it, C0 takes it away) of the shop is put into the room; E8/C8 and F0/D0 for the items of item::GROUP_CARD_SERIES
void Func14FDB8(void* viewMgr); // 0x0014FDB8 (ModuleIndoor +0x01E9E8)
void Func14FDC0(void* viewMgr); // 0x0014FDC0 (ModuleIndoor +0x01E548)
void Func14FDC8(void* viewMgr); // 0x0014FDC8 (ModuleIndoor +0x01EAC4)
void Func14FDD0(void* viewMgr); // 0x0014FDD0 (ModuleIndoor +0x01E708)
void Func14FDD8(void* viewMgr, const SvFgName* item, u32 flag); // 0x0014FDD8 (ModuleIndoor +0x01FE68)
void Func14FDE0(void* viewMgr, const SvFgName* item, u32 flag); // 0x0014FDE0 (ModuleIndoor +0x01DCEC)
void Func14FDE8(void* viewMgr, const SvFgName* item, u32 flag); // 0x0014FDE8 (ModuleIndoor +0x01E388)
void Func14FDF0(void* viewMgr, const SvFgName* item, u32 flag); // 0x0014FDF0 (ModuleIndoor +0x01D030)

// the height that is added to the position of an item that hangs on a wall (0.0; nothing writes it)
extern f32 g_Unknown94EDCC;
