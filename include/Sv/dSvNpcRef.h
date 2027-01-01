#pragma once

// Reference to a villager (NPC) from another town.
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvPersonalId.h"

struct SvNpcRef {
    bool Func302050() const; // 0x00302050
    // (game code, not decompiled yet; names after the addresses) the villager of a letter person is cleared / its kind /
    // the value of the kind and the gender
    void Func30836C(); // 0x0030836C
    // (Thumb) the bit of the villager in the word +0x8 of g_NpcDayState is set to isOn (nothing for a villager that is not in
    // the town); when it changes, every spot of both layers of the room of the current stage becomes active and
    // g_UnknownAD655C of the villager is cleared (meaning unknown)
    void Func319650(bool isOn) const; // 0x00319650 (Thumb)
    // the gender of the villager by its personality: 0 male (0..3, or 8 and more), 1 female (4..7)
    u32 GetNpcGender() const; // 0x0030E3B4
    // the villager of a reference is set: both town ids, the villager id and the personality
    void SetNpcRef(const u16* villagerId, const u8* personality, const SvTownId* town); // 0x003081A8

    /* 0x0000 */ SvTownId townData1;
    /* 0x0016 */ SvTownId townData2;
    /* 0x002C */ u16 villagerId; // Set to 0xFFFF in player ctor
    /* 0x002E */ u8 villagerPersonality; // Set to 0x8 in player ctor
    /* 0x002F */ u8 pad_0x2F; // Padding: Not set in ctor

    // (name is ours) the villager id
    u16 GetVillagerId() const; // 0x0030208C
};
ASSERT_SIZE(SvNpcRef, 0x30);

// (name is ours) the same villager: the id and both towns
inline bool IsSameNpc(const SvNpcRef& a, const SvNpcRef& b)
{
    return a.villagerId == b.villagerId && IsSameTown(a.townData1, b.townData1) && IsSameTown(a.townData2, b.townData2);
}
