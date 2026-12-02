#pragma once

#include "decomp.h"
#include "Player/dPlayerApi.h"
#include "Sv/dSvFgName.h"

struct SvMyDesign;
struct SvPersonalId;
struct SvPlayer;

// Game code that the design menu calls (not decompiled yet; names after the addresses). The slots are the slots of the
// designs of the current player (Func7133A0).
// the own player does the action 54 (the outfit is being changed)
bool Func5C33C0(); // 0x005C33C0
// the item of the design of slot (the pro designs: their clothes item, else the empty item)
SvFgName Func5C855C(u32 slot); // 0x005C855C
// the player puts on the design of slot (the outfit functions of the item window: clothes, hat, umbrella; flag: the
// bottoms came off as well)
void Func5C8034(u32 slot, bool flag); // 0x005C8034
bool Func5C69CC(u32 slot, u32 value); // 0x005C69CC
void Func5C5E60(u32 slot, u32 value); // 0x005C5E60
void Func5C7D28(u32 slot); // 0x005C7D28
// the player puts on the Mii mask (value: 100)
void Func5C1F58(u32 value); // 0x005C1F58
// the parameters of the item have the kind 30 (the clothes that cover the bottoms)
bool Func76B014(const SvFgName* item); // 0x0076B014
// the personal id of a player with its current town
void Func30F66C(const SvPlayer* player, SvPersonalId* id); // 0x0030F66C
// the design a player wears as clothes / hat / umbrella (NULL: none)
SvMyDesign* Func5C5AA0(PlayerSaveNumber saveNo); // 0x005C5AA0
SvMyDesign* Func5C4F70(PlayerSaveNumber saveNo); // 0x005C4F70
SvMyDesign* Func5C5A0C(PlayerSaveNumber saveNo); // 0x005C5A0C
