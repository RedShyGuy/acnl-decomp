#pragma once

#include "decomp.h"
#include "field/dFieldTypes.h"

class AcCockroach;

// The functions of AcCockroach (ModuleIndoor) that BsCockroachMgr calls through the import thunks of static.crs (names are
// ours): the argument of the actor (index | value1 << 4 | value2 << 8, four bits each), the actor enters itself into a
// slot (its +0x9C keeps the slot; NULL: nothing) and leaves its slot again (the slot becomes NULL).
u32 Func14FF68(u32 index, u32 value1, u32 value2); // 0x0014FF68 (ModuleIndoor +0x00612C)
void Func14FF70(AcCockroach* cockroach, AcCockroach** slot); // 0x0014FF70 (ModuleIndoor +0x006144)
void Func14FDB0(AcCockroach* cockroach); // 0x0014FDB0 (ModuleIndoor +0x006A08)

// the members of AcCockroach that BsCockroachMgr reads (the class is not in the main program)
struct CockroachFields
{
    u8 _unk000[0x94];
    u32 unknown94; // 0x94 (non-zero: NetState::isCreated)
};

// (game code, not decompiled yet; names are ours)
// a height of the unit x, z of the field (BsCockroachMgr: where it equals FdInfo::GetUnitHeight, the unit is floor)
f32 Func4E4EF8(s32 x, s32 z, FieldName field); // 0x004E4EF8
// tries a demo with the own player (true: started; meaning of the details unknown)
bool Func5C836C(); // 0x005C836C
// (called when cockroaches were created; meaning unknown)
bool Func5C92B4(); // 0x005C92B4
