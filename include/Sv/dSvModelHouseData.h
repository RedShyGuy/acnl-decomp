#pragma once

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvPlayer.h"

// The data of a model house (all names are ours): a house of the Happy Home Showcase (exhibition.dat, 3 sections of 16;
// the model houses of the stages read it through Func6CC658 of their structure). The first 0x7DC8 bytes are a copy of the
// house and the player (0x00335C20 copies them with __rt_memcpy_w; the first 0x10 bytes are not used here).
struct ModelHouseData {
    // the owner of the house as an SvPlayer (only its first 0x6B90 bytes are stored)
    SvPlayer* GetPlayer() { return reinterpret_cast<SvPlayer*>(player); }
    const SvPlayer* GetPlayer() const { return reinterpret_cast<const SvPlayer*>(player); }
    // the slot has a house (flags bit 0)
    bool HasHouse() const { return (flags & 1) != 0; }

    // the bits of playerFlags of a player of the town (0 for saveNo >= 4; the fill function 0x002D458C sets the bits 0..3
    // or 1 and 3 for all players, 0x002D4740 clears 2 and 3 of one player; meanings unknown)
    DECOMP_ALWAYS_INLINE bool IsPlayerBit0Set(u32 saveNo) const
    {
        if (saveNo >= 4) {
            return false;
        }
        return playerFlags[saveNo] & 1;
    }
    DECOMP_ALWAYS_INLINE bool IsPlayerBit1Set(u32 saveNo) const
    {
        if (saveNo >= 4) {
            return false;
        }
        return (playerFlags[saveNo] & 2) >> 1;
    }
    bool IsPlayerBit2Set(u32 saveNo) const; // 0x00720948
    bool IsPlayerBit3Set(u32 saveNo) const; // 0x0072099C
    // the bit 0 / 1 of the player of this console
    bool IsOwnPlayerBit0Set() const; // 0x00720900
    bool IsOwnPlayerBit1Set() const; // 0x007209EC
    // the home is marked as favorite by a player (flags bit 2; the trash button of BsMenuModelHomeBoard then only erases
    // after a confirmation) / by the player of this console (favoritePlayer)
    bool IsFavoriteMarked() const; // 0x00720930
    bool IsFavoriteOfOwnPlayer() const; // 0x00720970

    /* 0x0000 */ u8 unk_0x0[0x10];
    /* 0x0010 */ SvPlayerHouse house;
    /* 0x1238 */ u8 player[0x6B90]; // the first part of an SvPlayer
    /* 0x7DC8 */ u32 unk_0x7DC8;    // set by the fill functions (0x007209C4 compares it as a sort key)
    /* 0x7DCC */ SvDate updateDate; // the date of the last update (BsMenuModelHomeBoard shows it)
    /* 0x7DD0 */ u16 unk_0x7DD0;
    /* 0x7DD2 */ u8 playerFlags[4]; // per player of the town (see IsPlayerBit0Set)
    /* 0x7DD6 */ u8 flags;          // bit 0: the slot has a house (else the model house uses dummy data, see strcdata)
    /* 0x7DD7 */ u8 favoritePlayer; // the player slot of the favorite mark (FAVORITE_PLAYER_NONE: none)

    static const u8 FAVORITE_PLAYER_NONE = 4;
};
ASSERT_SIZE(ModelHouseData, 0x7DD8);

// (name is ours) a section of the Happy Home Showcase: 16 houses (copies of the methods in the shared area)
struct SvExhibitionSection {
    static const u32 HOUSE_NUM = 16;

    // a house has the bit 1 of the player of this console / the bit 3 / 2 of the player saveNo
    bool IsAnyOwnPlayerBit1Set() const; // 0x0071E198
    bool IsAnyPlayerBit3Set(u32 saveNo) const; // 0x0071E1E0
    bool IsAnyPlayerBit2Set(u32 saveNo) const; // 0x0071E2B0
    // the number of the free slots / the first free slot (-1: none)
    u32 CountFree() const; // 0x0071E230
    s32 FindFree() const; // 0x0071E270
    // the house index (the first one for index >= 16)
    const ModelHouseData* GetHouse(u32 index) const; // 0x0071E300

    /* 0x00000 */ ModelHouseData houses[HOUSE_NUM];
};
ASSERT_SIZE(SvExhibitionSection, 0x7DD80);
