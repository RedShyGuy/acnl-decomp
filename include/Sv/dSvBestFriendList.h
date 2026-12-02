#pragma once

// The best friends of the player (a save file of its own; layout after libgarden, the fields are ours).
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include "decomp.h"
#include "Sv/dSvChecksum.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"

struct SvPlayer;
namespace netgame {
struct FriendId;
} // namespace netgame

struct SvBestFriend {
    // the passport data of the friend (as in SvPlayer; read by BsMenuPassportForFriend)
    /* 0x0000 */ u32 hasTpcPic;
    /* 0x0004 */ u8 tpcPic[0x1400];
    /* 0x1404 */ u32 principalId;
    /* 0x1408 */ u32 localFriendCode[2]; // as netgame::FriendId (only in local play)
    /* 0x1410 */ SvDreamAddress dreamCode;
    /* 0x141C */ u32 unk_0x141C;
    /* 0x1420 */ SvPersonalId personalId; // the friend (empty: no friend in the entry)
    /* 0x144E */ u8 badges[0x18];
    /* 0x1466 */ u8 birthMonth;
    /* 0x1467 */ u8 birthDay;
    /* 0x1468 */ u16 yearRegistered;
    /* 0x146A */ u8 monthRegistered;
    /* 0x146B */ u8 dayRegistered;
    /* 0x146C */ char16 tpcText[0x21];
    // bit 0: the flag SvPlayerFlags::playerSetNameAndTownName, bit 1: SvPlayerFlags::unk_0x12_3 (the dream address)
    /* 0x14AE */ u8 flags;
    /* 0x14AF */ u8 pad_0x14AF;
};
ASSERT_SIZE(SvBestFriend, 0x14B0);

struct SvBestFriendList {
    // whether one of the entries holds a friend
    bool HasFriend() const; // 0x0071E09C | libgarden [tier A]
    // the number of entries with a friend (name is ours)
    u32 GetFriendNum() const; // 0x0071DFEC
    SvBestFriend* GetFriend(u32 index); // 0x0071E178 (name is ours)
    // an entry holds the person / an entry is free (names are ours)
    bool Contains(const SvPersonalId* id) const; // 0x0071E02C
    bool HasFreeEntry() const; // 0x0071E0E4
    // (names are ours; game code that is not decompiled yet)
    SvBestFriendList(); // 0x002BECE4
    ~SvBestFriendList(); // 0x002BED38
    // a new list (BsPartsSaveMgr: no file could be loaded)
    void SetUpNew(); // 0x002BEB00
    void Add(SvPlayer* player, const netgame::FriendId* id); // 0x002BEA70
    void RemoveAt(u32 index); // 0x002BEB34
    bool Update(SvPlayer* player, const netgame::FriendId* id); // 0x002BEBC8

    // the checksum of the rest of the file (copies in the shared area; names are ours, isLogged is not used)
    DECOMP_EMIT_COPY DECOMP_NOINLINE u32 CalcChecksum() const // 0x0071E12C
    {
        return SvCalcChecksum(&checksum + 1, sizeof(*this) - sizeof(checksum));
    }
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsChecksumValid(bool isLogged) const // 0x0071E144
    {
        (void)isLogged;
        return checksum == SvCalcChecksum(&checksum + 1, sizeof(*this) - sizeof(checksum));
    }

    /* 0x0000 */ u32 checksum;
    /* 0x0004 */ u32 unk_0x4;
    /* 0x0008 */ SvBestFriend entries[32];
};
ASSERT_SIZE(SvBestFriendList, 0x29608);

