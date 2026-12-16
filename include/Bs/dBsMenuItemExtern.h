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

// the paper of a letter as an item (name is ours)
SvFgName GetMailPaper(const SvMail* mail); // 0x005BC13C
// the paper of the letter of an index of the mailbox is buried at a unit (name is ours)
void BuryMailPaper(s32 index, s32 x, s32 z); // 0x005BBE6C
void Func5BBEFC(SvMail* mail); // 0x005BBEFC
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
// a bingo card is used
void Func24C24C(SvPlayerSpecialMail* mail); // 0x0024C24C
// the outfit of a mannequin is put on
void Func27B318(SvPlayerOutfit* outfit, SvMannequin* mannequin, bool flag); // 0x0027B318
// the mannequin of the index (an index out of range gives the first; the checked array access of ARMCC as an own copy)
SvMannequin* Func2A775C(SvMannequin* mannequins, u32 index); // 0x002A775C
// (another copy of the same code, AcFtrMannequin::GetMannequin)
SvMannequin* Func71CDDC(SvMannequin* mannequins, u32 index); // 0x0071CDDC
void Func4E893C(const SvFgName* item); // 0x004E893C
