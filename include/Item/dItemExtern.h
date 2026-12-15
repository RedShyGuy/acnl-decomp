#pragma once

#include "decomp.h"

class SvFgName;

// (game code, not decompiled yet; names after the addresses) what the item window calls

// the own player puts on or holds the item (they work on the actor of the own player; which part each one changes
// follows ItemDragWindow::Equip: PlayerStartChangeTool a tool, PlayerChangeAccessory/5C5310 the accessory (with the hat that came off), 5C1EF8/5C5310
// the hat (with the accessory that came off), PlayerChangeTopWear/5C74F0 the tops (with the bottom that came off), PlayerChangeBottomWear the bottom,
// PlayerChangeSocks the socks, PlayerChangeShoes the shoes)

struct PlayerPocketSlot;
// sets the pocket slot of the new tool with the own player (slot below 16)

