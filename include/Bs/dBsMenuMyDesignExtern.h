#pragma once

#include "decomp.h"
#include "Player/dPlayerApi.h"
#include "Sv/dSvFgName.h"

struct SvMyDesign;
struct SvPersonalId;
struct SvPlayer;

// Game code that the design menu calls (not decompiled yet; names after the addresses). The slots are the slots of the
// designs of the current player (SvPlayerDesigns::GetOrderedIndex).
// the player puts on the design of slot (the outfit functions of the item window: clothes, hat, umbrella; flag: the
// bottoms came off as well)
// the parameters of the item have the kind 30 (the clothes that cover the bottoms)
bool Func76B014(const SvFgName* item); // 0x0076B014
// the personal id of a player with its current town
void Func30F66C(const SvPlayer* player, SvPersonalId* id); // 0x0030F66C
// the design a player wears as clothes / hat / umbrella (NULL: none)
