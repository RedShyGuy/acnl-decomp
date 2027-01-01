#pragma once

// Identities of towns and players as stored in the save data.
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include <cstring>

#include "decomp.h"
#include "Sv/dSvCommon.h"

struct SvTownId {
    // (game code, not decompiled yet; names are ours) a copy of a town id; two personal ids are the same player (player id, name,
    // gender and town id)
    void AssignTownId(const SvTownId* other); // 0x0030F69C

    /* 0x0000 */ u16 tid; // Default is 0
    /* 0x0002 */ char16 dataTownName[9]; // Default is 0
    /* 0x0014 */ u8 region; // the region of the town (an index like GetRegionIndex); 10 = none (default)
    /* 0x0015 */ u8 unk_0x15;

    // a town is set (tid != 0)
    bool IsValid() const; // 0x0076D6F0 (name is ours)
};
ASSERT_SIZE(SvTownId, 0x16);

// (names are ours) a town id is made from a name (9 characters, cut with the word functions) and a region: with the id
// 0xFFFF / a new random id (0x8000 | 0..0x7FFE) / a given id
void MakeTownId(SvTownId* town, const char16* name, u32 region); // 0x006BC944
void MakeNewTownId(SvTownId* town, const char16* name, u32 region); // 0x006BCA08
void MakeTownId(SvTownId* town, const char16* name, u16 tid, u32 region); // 0x006BCADC

struct SvPlayerId {
    // the name of a player as a word (MakePlayerName with the name and the gender bit)
    script::WordFix<9> GetPlayerNameWord() const; // 0x003087CC

    /* 0x0000 */ u16 pid;
    /* 0x0002 */ char16 playerName[9];
    /* 0x0014 */ u8 gender;
    /* 0x0015 */ u8 pad_0x15;

    // (copy for the game; name is ours) a player is set (pid != 0)
    bool IsValid() const; // 0x0071ABF0
};
ASSERT_SIZE(SvPlayerId, 0x16);

struct SvPersonalId {
    // (ARM, in another part; H4 listed it as without callers) a present of a villager for a letter to the player by its
    // personality (below 8) and a row 0..9 of the table 0x0088FCC0 (else SvFgName::s_Empty); paper is the letter paper
    SvFgName Func166CE8(u32 personality, u32 row, const SvFgName* paper) const; // 0x00166CE8
    bool IsSamePersonalId(const SvPersonalId* other) const; // 0x002FEBC4

    /* 0x0000 */ SvPlayerId playerData;
    /* 0x0016 */ SvTownId townData;
    /* 0x002C */ u8 tpcCountry;
    /* 0x002D */ u8 tpcCounty;

    // (empty; ARMCC's copy for the array constructors is a bx lr)
    SvPersonalId(); // 0x001B5138
    // a player and a town are set
    bool IsValid() const; // 0x002FBE08 (name is ours)
};
ASSERT_SIZE(SvPersonalId, 0x2E);

// (names are ours) two player names (9 characters) are the same word (compared with script::CmpEngine) / the same
// player: the player id, the gender bit and the name (not the town)
bool IsSamePlayerName(const char16* name, const char16* other); // 0x007137D8
bool IsSamePlayer(const SvPlayerId* id, const SvPlayerId* other); // 0x00311B44
// (name is ours) the same town: the town id, the region and the name
inline bool IsSameTown(const SvTownId& a, const SvTownId& b)
{
    return a.tid == b.tid && a.region == b.region &&
        std::memcmp(a.dataTownName, b.dataTownName, sizeof(a.dataTownName)) == 0;
}
bool IsSameTownId(const SvTownId* town, const SvTownId* other); // 0x002FF684 (name is ours)

// (names are ours) cleared: no town (tid 0, no name, region 10) / no player, no town and no country
void ClearTownId(SvTownId* town); // 0x00305A94
void ClearPersonalId(SvPersonalId* id); // 0x003053D4
// (src/Sv/dSvPersonalId.cpp; name is ours) the id gets the town and the country/region of the console (the high two
// bytes of nn::cfg::CTR::SimpleAddressId; the letter helper Func6BC774 uses it)
void AssignPersonalIdTown(SvPersonalId* id, const SvTownId* town); // 0x001B50DC
