#pragma once

// The whole save file garden_plus.dat.
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvStrc.h"
#include "Sv/dSvTown.h"

// (names are ours) An element of SvMinigameData::unk_0x8 (constructor 0x002BF60C, game code)
struct SvMinigameDataUnk8 {
    SvMinigameDataUnk8(); // 0x002BF60C

    /* 0x0000 */ u16 unk_0x0;
    /* 0x0002 */ u8 unk_0x2;
    /* 0x0003 */ u8 unk_0x3;
    /* 0x0004 */ u8 unk_0x4[0xC];
};
ASSERT_SIZE(SvMinigameDataUnk8, 0x10);

#pragma pack(push, 1)
struct SvMinigameDataUnk27A8 {
    /* 0x0000 */ u32 unk_0x0;
    /* 0x0004 */ u32 unk_0x4;
    /* 0x0008 */ u8 unk_0x8;
};
#pragma pack(pop)
ASSERT_SIZE(SvMinigameDataUnk27A8, 0x9);

#pragma pack(push, 1)
struct SvMinigameDataUnk27CC {
    /* 0x0000 */ u32 unk_0x0[4];
    /* 0x0010 */ u16 unk_0x10;
    /* 0x0012 */ u32 unk_0x12[4];
    /* 0x0022 */ u16 unk_0x22;
    /* 0x0024 */ u32 unk_0x24[4];
    /* 0x0034 */ u16 unk_0x34;
};
#pragma pack(pop)
ASSERT_SIZE(SvMinigameDataUnk27CC, 0x36);

// The data of four players, stored per field (index = player 0..3). Func2BF890 (0x002BF890) copies one player from a
// block of 0xA3C bytes (SvMovePlayerPls::unk_0xBC84: 0x10, 0x9D8, 9 + 1 padding, 0x36, five words) into the arrays.
struct SvMinigameData {
    // (game code, not decompiled yet; the constructor of the save data builds it)
    SvMinigameData(); // 0x002BFB40

    // the checksum of the data behind it (names are ours; isLogged: passed, not used)
    void UpdateChecksum(); // 0x0071E67C
    bool IsChecksumValid(); // 0x0071E6A0

    /* 0x0000 */ u32 checksum; // Checksum of the 0x28F0 of this data
    /* 0x0004 */ u32 unk_0x4; // 4 after the constructor
    /* 0x0008 */ SvMinigameDataUnk8 unk_0x8[4];
    /* 0x0048 */ u8 unk_0x48[4][0x9D8];
    /* 0x27A8 */ SvMinigameDataUnk27A8 unk_0x27A8[4];
    /* 0x27CC */ SvMinigameDataUnk27CC unk_0x27CC[4];
    /* 0x28A4 */ u32 unk_0x28A4[4];
    /* 0x28B4 */ u32 unk_0x28B4[4];
    /* 0x28C4 */ u32 unk_0x28C4[4];
    /* 0x28D4 */ u32 unk_0x28D4[4]; // flags; bit 0 is read by 0x106E84 (Thumb), Func2BF9E4 sets bit 10 of a random player
    /* 0x28E4 */ u32 unk_0x28E4[4];
};
ASSERT_SIZE(SvMinigameData, 0x28F4);

struct SvGardenDataUnk52BB0 {
    // (game code, not decompiled yet; the constructor of the save data builds it)
    SvGardenDataUnk52BB0(); // 0x002D4B60

    // the checksum of the data behind it (names are ours; isLogged: passed, not used)
    void UpdateChecksum(); // 0x00720B00
    bool IsChecksumValid(); // 0x00720B20

    // (the constructor clears unk_0x4, unk_0x6C and unk_0x7EC; unk_0x20 keeps its value)
    /* 0x0000 */ u32 checksum; // Checksum of the 0x7F0 of this data
    /* 0x0004 */ u32 unk_0x4[7];
    /* 0x0020 */ u8 unk_0x20[0x4C];
    /* 0x006C */ u8 unk_0x6C[0x780];
    /* 0x07EC */ u16 unk_0x7EC[4];
};
ASSERT_SIZE(SvGardenDataUnk52BB0, 0x7F4);

struct SvSecureValueHeader {
    /* 0x0000 */ SvU64 secureValue; // Unused in ACNL WA
    /* 0x0008 */ u32 saveInitialized; // Has to be exactly 1
    /* 0x000C */ u8 pad_0xC[0x74]; // Always 0
};
ASSERT_SIZE(SvSecureValueHeader, 0x80);

struct SvSaveHeader {
    // the verifiers of this version (name is ours)
    void Initialize(); // 0x005CBA34
    // the verifiers have the values of this version (names are ours)
    bool IsSaveVerifier2Valid(); // 0x00758CE0
    bool IsSaveVerifier1Valid(); // 0x00758CF8
    // the checksum of the data behind it (names are ours; isLogged: passed, not used)
    void UpdateChecksum(); // 0x00758D18
    bool IsChecksumValid(); // 0x00758D3C

    /* 0x0000 */ u32 headerChecksum; // Checksum of the next 0x1C of header data
    /* 0x0004 */ u16 saveVerifier1; // Always 0x009E; 0x00F8 pre-WA
    /* 0x0006 */ u8 saveVerifier2; // Has to be exactly 0x2; 0x2 pre-WA
    /* 0x0007 */ u8 pad_0x7[0x19]; // Always 0
};
ASSERT_SIZE(SvSaveHeader, 0x20);

struct SvGardenData {
    // the parts are built (the shared data is built by the caller, SvAllocateSaveMemory)
    SvGardenData(); // 0x005CBF6C
    // the checksums of all parts; all checksums are right and the region of the town is the one of the console (names
    // are ours)
    void UpdateChecksums(); // 0x00758F24
    bool IsValid(bool isLogged); // 0x00758F94
    // the verifiers of the header (names are ours)
    bool IsSaveVerifier2Valid(); // 0x00758CDC
    bool IsSaveVerifier1Valid(); // 0x00758CF4
    // the villagers
    SvNpcData* GetNpcData(); // 0x002FB32C (name is ours)
    // the house of the player (SvPlayerHouseList::Get; name is ours)
    SvPlayerHouse* GetPlayerHouse(u8 index) { return townData.playerHouses.Get(index); }
    // (game code of the file of the save data in memory; names are ours) everything is cleared / set up again after
    // a load / the play time goes up (at most to the largest time) / the time 0x1AE6E becomes the current date
    void Clear(); // 0x005CBD3C
    void SetupNewTown(); // 0x005CBCAC
    void AddPlaytime(s64 time); // 0x005CBA50
    // (open, see docs/pending_names.md) townData.unk_0x1AE6E becomes the current date; runs at the full saves (save kinds
    // 1 and 5) through Func5CBAA0, so maybe the date of the last save
    void Func5CBAB8(); // 0x005CBAB8
    // (open) only ModuleTrain: the villager data of a save number (0x10D640) and, for 1..3, 0x1B6BB8 are cleaned up;
    // maybe the slot for a new resident
    void Func5CBADC(u32 saveNo); // 0x005CBADC
    // the player of a save number (0..3) is removed from the town (only ModulePlSelect, where players are deleted):
    // shops, museum donors, the sick villager, villager data, houses, structures
    void RemovePlayer(u32 saveNo); // 0x005CBB30

    /* 0x0000 */ SvSaveHeader header; // garden_plus.dat + 0x80
    /* 0x0020 */ SvPlayerData players; // garden_plus.dat + 0xA0
    /* 0x29220 */ SvNpcData npcData; // garden_plus.dat + 0x292A0
    /* 0x4BE00 */ SvStrcData strcData; // garden_plus.dat + 0x4BE80
    /* 0x502BC */ SvMinigameData minigameData; // garden_plus.dat + 0x5033C / WA exclusive
    /* 0x52BB0 */ SvGardenDataUnk52BB0 unk_0x52BB0; // garden_plus.dat + 0x52C30 / research name: UnkData / WA exclusive
    /* 0x533A4 */ SvTownData townData; // garden_plus.dat + 0x53424
};
ASSERT_SIZE(SvGardenData, 0x71880);

struct SvGardenPlus {
    // the checksums of the garden data and the shared data / all of them are right (names are ours)
    void UpdateChecksums(); // 0x00758C38
    bool IsValid(bool isLogged); // 0x00758C58
    // the header has the verifiers of this version (name is ours)
    bool IsVersionValid(); // 0x00758BE0

    /* 0x0000 */ SvSecureValueHeader secureValue;
    /* 0x0080 */ SvGardenData data;
    /* 0x71900 */ SvSharedData sharedData; // (not a part of SvGardenData: its constructor and checksums stop before it)
};
ASSERT_SIZE(SvGardenPlus, 0x89B00);

