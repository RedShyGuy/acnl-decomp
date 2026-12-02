#pragma once

#include "decomp.h"
#include "Other/dRollText.h"

// A name or an event of the credits (crdt_history.bclyt: the players and villagers, the history of the town; texts
// of 60 characters). Class name from the RTTI.
// RTTI 15RollTextHistory @ 0x008CC130
// vtable 0x008F1F14 (vptr 0x008F1F1C), offset_to_top 0, 3 entries
class RollTextHistory : public ::RollText
{
public:
    static const u32 TEXT_LENGTH = 60;

    RollTextHistory(); // 0x002A27BC (name after the RTTI)
    ~RollTextHistory() override; // 0x002A2868
};
