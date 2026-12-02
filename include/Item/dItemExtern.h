#pragma once

#include "decomp.h"

class SvFgName;

// (game code, not decompiled yet; names after the addresses) what the item window calls

// the own player puts on or holds the item (they work on the actor of the own player; which part each one changes
// follows ItemDragWindow::Equip: 5C263C a tool, 5C25DC/5C5310 the accessory (with the hat that came off), 5C1EF8/5C5310
// the hat (with the accessory that came off), 5C2684/5C74F0 the tops (with the bottom that came off), 5C3910 the bottom,
// 5C2C58 the socks, 5C2BF0 the shoes)
void Func5C1EF8(const SvFgName* item, u32 flags); // 0x005C1EF8
void Func5C25DC(const SvFgName* item, u32 flags); // 0x005C25DC
void Func5C263C(const SvFgName* item, u32 a, u32 b); // 0x005C263C
void Func5C2684(const SvFgName* item, u32 flags); // 0x005C2684
void Func5C2BF0(const SvFgName* item, u32 flags); // 0x005C2BF0
void Func5C2C58(const SvFgName* item, u32 flags); // 0x005C2C58
void Func5C3910(const SvFgName* item, u32 flags); // 0x005C3910
void Func5C5310(const SvFgName* a, const SvFgName* b, u32 flags); // 0x005C5310
void Func5C74F0(const SvFgName* a, const SvFgName* b, u32 flags); // 0x005C74F0
// the change of the held item is done (icon change of the item window)
bool Func5C7320(); // 0x005C7320

// an object next to g_UnkAAFF18 (size unknown) that takes the pocket slot of the new tool
extern u8 g_UnknownAB0154[0x38];
void Func5C1118(u8* object, u32 slot); // 0x005C1118

// the object of pointer 0x00951884 is told something (0x001A57E0 with 2, 0) after an item was put on
void Func68FB60(); // 0x0068FB60
// (the same object, called by the room menus) told something (0x001A4B90) / a byte of it (+0x1BA) / told something
// (0x001A5788); nothing happens without the object
void Func68FAE4(); // 0x0068FAE4
bool Func68FBB0(); // 0x0068FBB0
void Func68FC24(); // 0x0068FC24
