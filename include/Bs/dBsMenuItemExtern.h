#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "Sv/dSvFgName.h"

struct SvMail;
struct SvMannequin;
struct SvPlayerInventory;
struct SvPlayerOutfit;
struct SvPlayerSpecialMail;

// (game code that the item menu calls, not decompiled yet; names after the addresses unless the use is clear, then ours)

// the item is eaten (what is left of it into rest; true: eaten)
bool Func5C09F4(const SvFgName* item, SvFgName* rest, u32 unknown); // 0x005C09F4
// the medicine is taken (true: taken)
bool Func5C8C40(u32 unknown); // 0x005C8C40
// the paper of a letter as an item (name is ours)
SvFgName GetMailPaper(const SvMail* mail); // 0x005BC13C
// the paper of the letter of an index of the mailbox is buried at a unit (name is ours)
void BuryMailPaper(s32 index, s32 x, s32 z); // 0x005BBE6C
void Func5BBEFC(SvMail* mail); // 0x005BBEFC
void Func68FBEC(); // 0x0068FBEC
// the item can be shown off
bool Func5C0AC0(const SvFgName* item); // 0x005C0AC0
// the item can be attached to a letter
bool Func76A810(const SvFgName* item); // 0x0076A810
// the item can be wrapped
bool Func76A1EC(const SvFgName* item); // 0x0076A1EC
// tests of the item before it is put down in the museum showroom / buried
bool Func769230(const SvFgName* item); // 0x00769230
bool Func76D49C(const SvFgName* item); // 0x0076D49C
// the id of the basket of a fruit / of one fruit of a basket (names are ours)
u16 Func76B5AC(SvFgName item); // 0x0076B5AC
u16 Func76A3EC(SvFgName item); // 0x0076A3EC
// the money of the pocket becomes bells (at most the wallet); the rest that does not fit
s32 Func2C0284(SvPlayerInventory* inventory, u32 bells); // 0x002C0284
// the water in front of the player for a fish (its position into position)
bool Func5C3BEC(nn::math::VEC3* position); // 0x005C3BEC
// a fish / an insect is released
bool Func5C2DAC(const SvFgName* item, nn::math::VEC3* position, bool flag); // 0x005C2DAC
bool Func5C3B2C(const SvFgName* item, bool flag); // 0x005C3B2C
// (game code, not decompiled yet; name is ours) the bit 5 of the byte 0x8C5 of the actor of the player (BsMenuItemChange:
// the item of a slot cannot be planted, released or tossed while it is set)
bool Func5C2410(u32 player); // 0x005C2410
// the stopwatch starts with minutes / stops
void Func290544(u32 minutes); // 0x00290544
void Func294E4C(); // 0x00294E4C
// states of the player action (meanings unknown)
bool Func5C1B30(u32 unknown); // 0x005C1B30
bool Func5C1714(); // 0x005C1714
bool Func5C075C(); // 0x005C075C
bool Func5C2E94(u32 unknown); // 0x005C2E94
// a bingo card is used
void Func24C24C(SvPlayerSpecialMail* mail); // 0x0024C24C
// the outfit of a mannequin is put on
void Func27B318(SvPlayerOutfit* outfit, SvMannequin* mannequin, bool flag); // 0x0027B318
SvMannequin* Func2A775C(SvMannequin* mannequins, u32 index); // 0x002A775C
void Func4E893C(const SvFgName* item); // 0x004E893C
