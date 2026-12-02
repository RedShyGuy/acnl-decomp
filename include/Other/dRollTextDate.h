#pragma once

#include "decomp.h"
#include "Other/dRollText.h"

// A heading of the credits (crdt_time.bclyt: "Mayor", "Residents", the dates of the history, ...; texts of 50
// characters). Class name from the RTTI.
// RTTI 12RollTextDate @ 0x008CB7D8
// vtable 0x008EE7C4 (vptr 0x008EE7CC), offset_to_top 0, 3 entries
class RollTextDate : public ::RollText
{
public:
    static const u32 TEXT_LENGTH = 50;

    RollTextDate(); // 0x0020726C (name after the RTTI)
    ~RollTextDate() override; // 0x00207318
};
