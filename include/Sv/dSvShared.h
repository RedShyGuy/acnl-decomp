#pragma once

// Data shared by all players: census, mailboxes, secret storage.
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvMail.h"

struct SvSharedFlags {
    /* 0x0000.0 */ u8 flag1 : 1;
    /* 0x0000.1 */ u8 flag2 : 1;
    /* 0x0000.2 */ u8 flag3 : 1;
    /* 0x0000.3 */ u8 flag4 : 1;
    /* 0x0000.4 */ u8 flag5 : 1;
    /* 0x0000.5 */ u8 flag6 : 1;
    /* 0x0000.6 */ u8 flag7 : 1;
    /* 0x0000.7 */ u8 flag8 : 1;
    /* 0x0001.0 */ u8 flag9 : 1;
    /* 0x0001.1 */ u8 flag10 : 1;
    /* 0x0001.2 */ u8 flag11 : 1;
    /* 0x0001.3 */ u8 flag12 : 1;
    /* 0x0001.4 */ u8 flag13 : 1;
    /* 0x0001.5 */ u8 flag14 : 1;
    /* 0x0001.6 */ u8 flag15 : 1;
    /* 0x0001.7 */ u8 flag16 : 1;
    /* 0x0002.0 */ u8 flag17 : 1;
    /* 0x0002.1 */ u8 spotpassFeaturesEnabled : 1;
    /* 0x0002.2 */ u8 spotpassFeaturesIntroduced : 1;
    /* 0x0002.3 */ u8 flag20 : 1;
    /* 0x0002.4 */ u8 flag21 : 1;
    /* 0x0002.5 */ u8 flag22 : 1;
    /* 0x0002.6 */ u8 flag23 : 1;
    /* 0x0002.7 */ u8 flag24 : 1;
    /* 0x0003.0 */ u8 flag25 : 1;
    /* 0x0003.1 */ u8 flag26 : 1;
    /* 0x0003.2 */ u8 amiiboCameraFeatureIntroduced : 1;
    /* 0x0003.3 */ u8 flag28 : 1;
    /* 0x0003.4 */ u8 flag29 : 1;
    /* 0x0003.5 */ u8 flag30 : 1;
    /* 0x0003.6 */ u8 flag31 : 1;
    /* 0x0003.7 */ u8 flag32 : 1;
};
ASSERT_SIZE(SvSharedFlags, 0x4);

struct SvSharedDataUnk0 {
    // (game code, not decompiled yet; the constructor of the save data builds it)
    SvSharedDataUnk0(); // 0x001E08D4

    // the checksum of the data behind it (names are ours; isLogged: passed, not used)
    DECOMP_NOINLINE void UpdateChecksum(); // 0x00710174
    DECOMP_NOINLINE bool IsChecksumValid(); // 0x00710198

    /* 0x0000 */ u32 checksum;
    /* 0x0004 */ u8 unk_0x4[0x1C];
    /* 0x0020 */ SvSharedFlags sharedFlags;
};
ASSERT_SIZE(SvSharedDataUnk0, 0x24);

struct SvSharedDataUnk24 {
    // (game code, not decompiled yet; the constructor of the save data builds it)
    SvSharedDataUnk24(); // 0x002D4538

    // the checksum of the data behind it (names are ours; isLogged: passed, not used)
    DECOMP_NOINLINE void UpdateChecksum(); // 0x007208A4
    DECOMP_NOINLINE bool IsChecksumValid(); // 0x007208CC

    /* 0x0000 */ u32 checksum;
    /* 0x0004 */ u8 unk_0x4[0xBE4];
};
ASSERT_SIZE(SvSharedDataUnk24, 0xBE8);

struct SvSecretStorage {
    // (game code, not decompiled yet; the constructor of the save data builds it)
    SvSecretStorage(); // 0x006CDB8C

    /* 0x0000 */ SvFgName storageItems[0x168];
};
ASSERT_SIZE(SvSecretStorage, 0x5A0);

struct SvMailbox {
    static const u32 LETTER_NUM = 10;

    // (names are ours; the constructor of the save data builds it)
    SvMailbox(); // 0x006F5D8C
    // the letter of an index
    SvMail* GetLetter(u32 index); // 0x006F5D48
    // the letter to the future self goes into the first free place (SvMail::Func759120) once its date has come (the
    // current date of the game is not before receiveDate); it is finished like a new letter (FinishWriting), then the
    // letter to the future self and its date are cleared. Nothing without such a letter or without a free place
    void DeliverFutureLetter(); // 0x006F5A98
    // the letter to the future self / the date it arrives
    void SetFutureLetter(const SvMail* mail); // 0x006F5BE0
    void SetFutureDate(const nn::fnd::DateTimeParameters& date); // 0x006F5C80
    // a letter is copied to an index; it is finished like a new letter unless isUnfinished
    void SetLetter(u32 index, const SvMail* mail, bool isUnfinished); // 0x006F5C88
    // all letters and the date are cleared
    void Clear(); // 0x006F5D54
    // the index of the first free letter (-1: none; game code, not decompiled yet; name is ours)
    s32 FindFreeLetter(); // 0x00771950

    /* 0x0000 */ SvMail letters[0xA]; // MailBox
    /* 0x1900 */ SvFutureMail futureLetter;
};
ASSERT_SIZE(SvMailbox, 0x1B88);

struct SvSharedData;
// (game code, not decompiled yet; name is ours) the mailbox of the current player (NULL: not a player of the town)
SvMailbox* GetCurrentMailbox(SvSharedData* shared); // 0x001DF990
// the mailbox of the player of an index of the town (name is ours)
SvMailbox* GetMailbox(SvSharedData* shared, u32 index); // 0x001DF830

// (types and member names ours) parts of the storage data that are built by their own constructors (game code, not
// decompiled yet)
// (a part of SvStorageDataUnk14CB4 that BsReturnSaveMgr keeps over a visit of the dream suite; names are ours)
struct SvStorageDataUnk14E54 {
    // (game code, not decompiled yet)
    SvStorageDataUnk14E54(); // 0x002A769C

    /* 0x0000 */ u32 unk_0x0; // (AcNpcNml::TalkRcpt 0x64AFA4 only uses the entries with 3)
    /* 0x0004 */ SvPersonalId unk_0x4; // (a person: the talk sets their name, town and the number unk_0x60)
    /* 0x0032 */ u8 unk_0x32[0x1A];
    /* 0x004C */ u16 unk_0x4C[10]; // (AcNpcNml 0x6321E0 writes the villager id by the index of the villager in the town,
                                   //  only in the dream suite; the talk 0x64AFA4 compares it with the villager)
    /* 0x0060 */ u32 unk_0x60;
    /* 0x0064 */ u8 unk_0x64[4];
};
ASSERT_OFFSET(SvStorageDataUnk14E54, unk_0x4C, 0x4C);
ASSERT_OFFSET(SvStorageDataUnk14E54, unk_0x60, 0x60);
ASSERT_SIZE(SvStorageDataUnk14E54, 0x68);

struct SvStorageDataUnk14CB4 {
    SvStorageDataUnk14CB4(); // 0x001DF488

    /* 0x0000 */ SvStorageDataUnk14E54 unk_0x0[4]; // (built per __aeabi_vec_ctor with the constructor copy 0x001DEEC8)
    /* 0x01A0 */ SvStorageDataUnk14E54 unk_0x1A0; // (kept by BsReturnSaveMgr)
    /* 0x0208 */ u8 unk_0x208[0xC];              // (kept by BsReturnSaveMgr with unk_0x214)
    /* 0x0214 */ u32 unk_0x214;
    /* 0x0218 */ u8 unk_0x218[8];
};
ASSERT_SIZE(SvStorageDataUnk14CB4, 0x220);

// (names are ours; src/Sv/dSvStorageDataUnk14ED4.cpp) a record with a letter, taken over from StreetPass data
struct SvStorageDataUnk14ED4 {
    // unk_0x4 is 3 when the record is valid (name is ours)
    static const u32 STATE_VALID = 3;

    // everything 0, an empty letter
    SvStorageDataUnk14ED4(); // 0x001B1F68
    // (from the StreetPass code 0x0017F44C) the other record is copied over this one when it is valid (unk_0x4 3,
    // unk_0x8 not 0 and above the one of this record when this one is valid, the checksum right, the letter
    // accepted by Func7596D0); true when copied
    bool TakeOver(const SvStorageDataUnk14ED4& other); // 0x001B1EBC
    // (from ModuleIncSave) STATE_VALID
    static u32 GetValidState(); // 0x001B1F60

    // SvCalcCrc32C of the bytes from unk_0x4 to the end
    /* 0x0000 */ u32 checksum;
    /* 0x0004 */ u32 unk_0x4; // STATE_VALID when valid
    /* 0x0008 */ u32 unk_0x8; // a newer record has a greater value
    /* 0x000C */ u8 unk_0xC;
    /* 0x000D */ u16 unk_0xD __attribute__((packed, aligned(1)));
    /* 0x000F */ u8 unk_0xF;
    /* 0x0010 */ SvMail mail;
};
ASSERT_SIZE(SvStorageDataUnk14ED4, 0x290);

// (the parts of the record of the Bug-Off: a player with a value, 16 bytes, 6 bytes; names are ours)
struct SvStorageDataUnk153FC8 {
    // (game code, not decompiled yet) cleared
    SvStorageDataUnk153FC8(); // 0x00615E54
    void Clear(); // 0x00615E04

    /* 0x0000 */ SvPersonalId unk_0x0;
    /* 0x002E */ u16 unk_0x2E;
};
ASSERT_SIZE(SvStorageDataUnk153FC8, 0x30);

struct SvStorageDataUnk153FC968 {
    // (game code, not decompiled yet) cleared
    SvStorageDataUnk153FC968(); // 0x00615FF8
    void Clear(); // 0x00615FE0

    /* 0x0000 */ u8 unk_0x0[0x10];
};
ASSERT_SIZE(SvStorageDataUnk153FC968, 0x10);

struct SvStorageDataUnk153FCC90 {
    SvStorageDataUnk153FCC90(); // 0x002EA2BC

    /* 0x0000 */ u16 unk_0x0;
    /* 0x0002 */ u16 unk_0x2;
    /* 0x0004 */ u8 unk_0x4;
    /* 0x0005 */ u8 unk_0x5;
};
ASSERT_SIZE(SvStorageDataUnk153FCC90, 0x6);

// The record of the Bug-Off in the shared data (its functions are in the original dSvInsectConvention.cpp; names are
// ours).
struct SvStorageDataUnk153FCInsect {
    SvStorageDataUnk153FCInsect(); // 0x002EA398
    // (names are ours) everything is cleared / an entry of unk_0xC90 is cleared (unk_0x5 stays)
    void Func2EA2F4(); // 0x002EA2F4
    void Func2EA2D4(u32 index); // 0x002EA2D4

    /* 0x0000 */ u32 unk_0x0;
    /* 0x0004 */ u32 unk_0x4;
    /* 0x0008 */ SvStorageDataUnk153FC8 unk_0x8[50];
    /* 0x0968 */ SvStorageDataUnk153FC968 unk_0x968[50];
    /* 0x0C88 */ u32 unk_0xC88;
    /* 0x0C8C */ u32 unk_0xC8C;
    // (one entry per player: ModuleVillage LytTicketExchangeSmaphoLinkSeq reads unk_0x0 (tickets there?) and unk_0x2 (the
    // number), adds it to SvCensus::unk_0x62C and gives MEOW coupons for it, see docs/census.md)
    /* 0x0C90 */ SvStorageDataUnk153FCC90 unk_0xC90[4];
};
ASSERT_SIZE(SvStorageDataUnk153FCInsect, 0xCA8);

// The records of the Bug-Off and (by the namespace svfscnve of the functions) the Fishing Tourney (names are ours).
struct SvStorageDataUnk153FC {
    SvStorageDataUnk153FC(); // 0x0027A4BC
    // (game code of the fishing part, not decompiled yet) everything is cleared
    void Func27A458(); // 0x0027A458

    /* 0x0000 */ SvStorageDataUnk153FCInsect unk_0x0;
    /* 0x0CA8 */ u8 unk_0xCA8[0xBC]; // four entries of 0x2C and three words (Func27A458)
};
ASSERT_SIZE(SvStorageDataUnk153FC, 0xD64);

struct SvStorageData {
    /* 0x0000 */ u32 checksum;
    /* 0x0004 */ SvMailbox playerMailBoxLetters[4];
    /* 0x6E24 */ SvSecretStorage playerSecretStorages[4];
    /* 0x84A4 */ SvMail letterPool[0x50];
    /* 0x14CA4 */ SvTime unk_0x14CA4;
    /* 0x14CAC */ SvTime unk_0x14CAC;
    /* 0x14CB4 */ SvStorageDataUnk14CB4 unk_0x14CB4;
    /* 0x14ED4 */ SvStorageDataUnk14ED4 unk_0x14ED4;
    /* 0x15164 */ SvStorageDataUnk14ED4 unk_0x15164;
    /* 0x153F4 */ u8 unk_0x153F4[8];
    /* 0x153FC */ SvStorageDataUnk153FC unk_0x153FC;
    // (research: sharedData[4] (6 bytes each) at 0x15934 and 0x840 bytes; the record before is 0xD64 bytes long)
    /* 0x16160 */ u8 unk_0x16160[0x2C];
};
ASSERT_SIZE(SvStorageData, 0x1618C);

// Starts at 0x71900
struct SvSharedData {
    // the checksums of all parts / all of them are right (names are ours)
    DECOMP_NOINLINE void UpdateChecksums(); // 0x0070FAA4
    DECOMP_NOINLINE bool IsValid(bool isLogged); // 0x0070FAF0

    /* 0x0000 */ SvSharedDataUnk0 unk_0x0;
    /* 0x0024 */ SvSharedDataUnk24 unk_0x24;
    /* 0x0C0C */ SvCensusData playerStats;
    /* 0x2054 */ SvStorageData storageBox;
    /* 0x181E0 */ u8 unk_0x181E0[0x20];
};
ASSERT_SIZE(SvSharedData, 0x18200);

