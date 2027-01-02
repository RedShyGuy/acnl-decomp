#pragma once

// Data shared by all players: census, mailboxes, secret storage.
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include <string.h>
#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPersonalId.h"

// The flags behind the player ID of SvSharedDataUnk0 (+0x22; the research put a 4-byte struct at +0x20, whose first two
// bytes are the end of the player ID; the field names after the research, the others are ours). The original reads and
// writes the word as a whole (ldrh/strh).
struct SvSharedFlags {
    // (name is ours) all flags are cleared
    void Clear() { memset(this, 0, sizeof(*this)); }

    /* 0x0000.0 */ u16 hasTransferableId : 1; // the transferable ID of the console is stored (SetTransferableId)
    /* 0x0000.1 */ u16 spotpassFeaturesEnabled : 1;
    /* 0x0000.2 */ u16 spotpassFeaturesIntroduced : 1;
    /* 0x0000.3 */ u16 unk_0x0_3 : 1;
    /* 0x0000.4 */ u16 unk_0x0_4 : 1;
    /* 0x0000.5 */ u16 unk_0x0_5 : 1;
    /* 0x0000.6 */ u16 unk_0x0_6 : 1;
    /* 0x0000.7 */ u16 unk_0x0_7 : 1;
    /* 0x0001.0 */ u16 unk_0x1_0 : 1; // set with the transferable ID after the parental controls PIN (SetUnk_0x1_0)
    /* 0x0001.1 */ u16 unk_0x1_1 : 1;
    /* 0x0001.2 */ u16 amiiboCameraFeatureIntroduced : 1;
    /* 0x0001.3 */ u16 unk_0x1_3 : 1;
    /* 0x0001.4 */ u16 townPlayers : 4; // one bit per player of the town (0..3) that exists (MarkTownPlayers)
};
ASSERT_SIZE(SvSharedFlags, 0x2);

struct SvSharedDataUnk0 {
    // the unique ID of the title (0x00040000 00086300) for nn::cfg::CTR::GetTransferableId (name is ours)
    static const u32 TITLE_UNIQUE_ID = 0x863;

    // (game code; names are ours) the constructor of the save data builds it / everything is cleared (also when a save
    // is formatted; the call before the body was removed by armlink)
    SvSharedDataUnk0(); // 0x001E08D4
    void Clear(); // 0x001E08B0

    // the checksum of the data behind it (names are ours; isLogged: passed, not used)
    void UpdateChecksum(); // 0x00710174
    bool IsChecksumValid(); // 0x00710198

    // (names are ours) the bit of each player of the town whose personal ID is set is set / the bit of one player
    // (nothing for index >= 4) / of all players is cleared
    void MarkTownPlayers(); // 0x001E074C
    void ClearTownPlayer(u32 index); // 0x001E07B0
    void ClearTownPlayers(); // 0x001E07CC
    // (name is ours; a copy in the shared code) the bit of the player index of the town is set (false for index >= 4)
    bool IsTownPlayer(u32 index) const; // 0x00710084
    // (name is ours; two copies in the shared code) the stored transferable ID is the one of this console
    bool IsTransferableIdOfConsole() const; // 0x007100BC
    // (names are ours) the transferable ID of the console is stored / cleared, with hasTransferableId. Set after the
    // parental controls PIN was entered (BsMenuBestFriendListMgr) or by the flow event 93
    void SetTransferableId(); // 0x001E07DC
    void ClearTransferableId(); // 0x001E0844
    // (name is ours; no caller in code.bin) unk_0x0_3..unk_0x0_7 and unk_0x1_1 are cleared
    void ClearUnkFlags(); // 0x001E0808
    // (names are ours) unk_0x1_0 is set / cleared
    void SetUnk_0x1_0(); // 0x001E0860
    void ClearUnk_0x1_0(); // 0x001E089C

    /* 0x0000 */ u32 checksum;
    // the transferable ID of the console (nn::cfg; the high word first, as the original stores the result)
    /* 0x0004 */ u32 transferableIdHigh;
    /* 0x0008 */ u32 transferableIdLow;
    /* 0x000C */ SvPlayerId playerId; // cleared by ClearPlayerId (0x00537AD8 before MarkTownPlayers); its meaning is open
    /* 0x0022 */ SvSharedFlags sharedFlags;
};
ASSERT_SIZE(SvSharedDataUnk0, 0x24);

// (name is ours) the player ID of SvSharedDataUnk0 of the save is set (falls into SvPlayerId::IsValid); the test of
// the initiative HappiestHomes and of the villager who moves out
bool IsSharedPlayerIdSet(); // 0x0071ABD4

// (name is ours; two copies in the shared code, each falls into its copy of IsTransferableIdOfConsole) the transferable
// ID of the shared data is the one of this console
bool SvIsTransferableIdOfConsole(); // 0x007100A4

// (names are ours) the transferable ID of the shared data is set (isSet) or cleared / unk_0x1_0 of the shared data
// is set or cleared
void SetSharedTransferableId(u32 isSet); // 0x001E0818
void SetSharedUnk_0x1_0(u32 isSet); // 0x001E0870

struct SvSharedDataUnk24 {
    // (game code, not decompiled yet; the constructor of the save data builds it)
    SvSharedDataUnk24(); // 0x002D4538
    // (game code, not decompiled yet; name is ours) some fields are cleared
    void Func2D44E4(); // 0x002D44E4

    // the checksum of the data behind it (names are ours; isLogged: passed, not used)
    void UpdateChecksum(); // 0x007208A4
    bool IsChecksumValid(); // 0x007208CC

    /* 0x0000 */ u32 checksum;
    /* 0x0004 */ u8 unk_0x4[0xBE4];
};
ASSERT_SIZE(SvSharedDataUnk24, 0xBE8);

struct SvSecretStorage {
    // (game code, not decompiled yet; the constructor of the save data builds it)
    SvSecretStorage(); // 0x006CDB8C
    // (game code, not decompiled yet; name is ours) all items are emptied
    void Clear(); // 0x006CDB00

    SvFgName Func6CDAC0(u32 holder, u32 page, u32 slot, const SvFgName* item); // 0x006CDAC0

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
SvMailbox* GetMailbox(SvSharedData* shared, u8 index); // 0x001DF830
// (name is ours) the secret storage of the player of an index of the town
SvSecretStorage* GetSecretStorage(SvSharedData* shared, u32 index); // 0x001DF90C
// (name is ours; no caller in code.bin) the mailbox, the secret storage and the tourney records of a player of the town
// are cleared (nothing for an index that is not a player of the town)
void ClearSharedDataOfPlayer(SvSharedData* shared, u32 index); // 0x001DF84C

// (types and member names ours; src/Sv/dSvStorageDataUnk14CB4.cpp) a record of a player of this town: the two types
// below start with it. SetUnk1A0 fills it with the current player; the records unk_0x0 of SvStorageDataUnk14CB4 are
// copied from records that the BOSS data function 0x00179B30 builds (AddRecord).
struct SvStorageDataUnk14E54Head {
    // (inline in the original, defined in the .cpp) the constructor clears the record
    SvStorageDataUnk14E54Head();
    // (inline in the original, one out-of-line copy without a caller in code.bin) cleared: no person, no date, no town,
    // no villagers (0xFFFF), unk_0x60 -1
    void Clear(); // 0x002A7634

    /* 0x0000 */ u32 unk_0x0; // 3 when the record is set (AcNpcNml::TalkRcpt 0x64AFA4 only uses those)
    /* 0x0004 */ SvPersonalId unk_0x4; // the player (the talk sets their name, town and the impression unk_0x60)
    /* 0x0032 */ SvDate unk_0x32;      // the real date when it was set (SetUnk1A0)
    /* 0x0036 */ SvTownId unk_0x36;    // the town of the save data (AddRecord only takes records of it)
    /* 0x004C */ u16 unk_0x4C[10]; // (AcNpcNml 0x6321E0 writes the villager id by the index of the villager in the town,
                                   //  only in the dream suite; the talk 0x64AFA4 compares it with the villager)
    /* 0x0060 */ u32 unk_0x60; // the SvActivityResult of the player (SvPlayerActivity::GetResult); -1 when cleared
};
ASSERT_OFFSET(SvStorageDataUnk14E54Head, unk_0x32, 0x32);
ASSERT_OFFSET(SvStorageDataUnk14E54Head, unk_0x36, 0x36);
ASSERT_OFFSET(SvStorageDataUnk14E54Head, unk_0x4C, 0x4C);
ASSERT_OFFSET(SvStorageDataUnk14E54Head, unk_0x60, 0x60);
ASSERT_SIZE(SvStorageDataUnk14E54Head, 0x64);

// (a part of SvStorageDataUnk14CB4 that BsReturnSaveMgr keeps over a visit of the dream suite; names are ours)
struct SvStorageDataUnk14E54 : SvStorageDataUnk14E54Head {
    // (the members are constructed; also called by the BOSS data function 0x00179B30 and BsReturnSaveMgr)
    SvStorageDataUnk14E54(); // 0x002A769C

    /* 0x0064 */ u32 unk_0x64; // a value of SetUnk1A0 (passed on the stack, so no float); not cleared by the constructor
};
ASSERT_SIZE(SvStorageDataUnk14E54, 0x68);

// (name is ours) a record of SvStorageDataUnk14CB4::unk_0x0 with the date when it was added
struct SvStorageDataUnk14CB4Entry : SvStorageDataUnk14E54Head {
    // (the members are constructed; the copy that __aeabi_vec_ctor calls)
    SvStorageDataUnk14CB4Entry(); // 0x001DEEC8
    // (inline in the original)
    void Clear();

    /* 0x0064 */ SvDate unk_0x64; // the date when it was added (AddRecord)
};
ASSERT_SIZE(SvStorageDataUnk14CB4Entry, 0x68);

// (names are ours) the part of SvStorageDataUnk14CB4 that BsReturnSaveMgr keeps over a visit of the dream suite
struct SvStorageDataUnk14CB4Unk208 {
    /* 0x0000 */ SvS64 unk_0x0; // a value of SetUnk1A0; AddUnk208ToCurrentPlayer puts it into a list of the player
    /* 0x0008 */ u8 unk_0x8;
    /* 0x0009 */ u8 unk_0x9;         // 0xFF after AddUnk208ToCurrentPlayer
    union {
        struct {
            /* 0x000A */ u8 isSet : 1;      // set by SetUnk1A0
            /* 0x000A */ u8 isUnk0Kept : 1; // (a flag of SetUnk1A0) unk_0x0 is not put into the list of the player
            /* 0x000A */ u8 unk_0xA_2 : 6;
        };
        /* 0x000A */ u8 byte0xA; // (ClearUnk208 clears the byte as a whole)
    };
    /* 0x000B */ u8 unk_0xB;
};
ASSERT_SIZE(SvStorageDataUnk14CB4Unk208, 0xC);

struct SvStorageDataUnk14CB4 {
    // the records and the other data are cleared (Clear is called)
    SvStorageDataUnk14CB4(); // 0x001DF488

    // (names are ours) a record of the town of the save data that is set is copied to the next of the four places (a
    // ring), with the date; its bit in unk_0x219 is cleared
    void AddRecord(const SvStorageDataUnk14E54* record, const nn::fnd::DateTime* date); // 0x001DEF58
    // unk_0x208 is put into the list of 100 values of the current player (not twice; when it is full, the oldest one is
    // dropped), unless unk_0x208.isUnk0Kept is set
    void AddUnk208ToCurrentPlayer(); // 0x001DF050
    // unk_0x1A0 and unk_0x208 are cleared and set with the current player, the real date and the town of the save data
    void SetUnk1A0(s64 unk0, u32 unk64, bool isUnk0Kept); // 0x001DF0E4
    void ClearUnk208(); // 0x001DF248
    void ClearUnk1A0(); // 0x001DF26C
    void ClearRecords(); // 0x001DF2E0
    void Clear(); // 0x001DF37C

    /* 0x0000 */ SvStorageDataUnk14CB4Entry unk_0x0[4]; // the records (AddRecord)
    /* 0x01A0 */ SvStorageDataUnk14E54 unk_0x1A0; // (kept by BsReturnSaveMgr)
    /* 0x0208 */ SvStorageDataUnk14CB4Unk208 unk_0x208; // (kept by BsReturnSaveMgr with unk_0x214)
    /* 0x0214 */ u32 unk_0x214;
    /* 0x0218 */ u8 nextRecord;  // the place in unk_0x0 that AddRecord sets next (0..3)
    /* 0x0219 */ u8 unk_0x219;   // a bit for each record of unk_0x0 (cleared when the record is set)
    /* 0x021A */ u8 unk_0x21A[6];
};
ASSERT_OFFSET(SvStorageDataUnk14CB4, unk_0x1A0, 0x1A0);
ASSERT_OFFSET(SvStorageDataUnk14CB4, unk_0x208, 0x208);
ASSERT_OFFSET(SvStorageDataUnk14CB4, nextRecord, 0x218);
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
    // unk_0x4 is STATE_VALID (a copy in the collection area; name is ours)
    bool IsValid() const; // 0x0070BE0C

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
    // cleared (src/Other/dDayHelpers2.cpp)
    SvStorageDataUnk153FC968(); // 0x00615FF8
    void Clear(); // 0x00615FE0
    // (name is ours) the letters and digits of src up to the first other character are copied; the rest of the 16
    // bytes becomes 0 (src is checked with IsAlphanumeric16 first, SvStorageDataUnk153FCCA8::Set)
    void CopyAlphanumeric16(const char* src); // 0x00615F88

    /* 0x0000 */ u8 unk_0x0[0x10]; // 16 letters or digits (a code; meaning unknown)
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

// (names are ours) the 22-byte part of the entries of the second record (+0x10; SvStorageDataUnk153FCCA8::Set copies it
// word by word, meaning unknown)
#pragma pack(push, 2)
struct SvStorageDataUnk153FCCB8 {
    // everything is cleared (name is ours)
    void Clear(); // 0x0061600C

    /* 0x0000 */ u32 unk_0x0[5];
    /* 0x0014 */ u16 unk_0x14;
};
#pragma pack(pop)
ASSERT_SIZE(SvStorageDataUnk153FCCB8, 0x16);

// (names are ours) an entry of the second record of SvStorageDataUnk153FC (four of them; the constructor clears all
// but unk_0x10, Clear everything)
struct SvStorageDataUnk153FCCA8 {
    // (src/Other/dDayHelpers.cpp)
    SvStorageDataUnk153FCCA8(); // 0x002A7610
    void Clear(); // 0x002A75E8
    // if text is 16 letters or digits: code, unk_0x10 and unk_0x26 are set, unk_0x27 = 1
    void Set(const char* text, const SvStorageDataUnk153FCCB8* data, u8 value); // 0x002A7578

    /* 0x0000 */ SvStorageDataUnk153FC968 code;
    /* 0x0010 */ SvStorageDataUnk153FCCB8 unk_0x10;
    /* 0x0026 */ u8 unk_0x26;
    /* 0x0027 */ u8 unk_0x27; // 1 after Set
    /* 0x0028 */ u32 unk_0x28;
};
ASSERT_SIZE(SvStorageDataUnk153FCCA8, 0x2C);
ASSERT_OFFSET(SvStorageDataUnk153FCCA8, unk_0x26, 0x26);

// The records of the Bug-Off and (by the namespace svfscnve of the functions) the Fishing Tourney (names are ours).
struct SvStorageDataUnk153FC {
    SvStorageDataUnk153FC(); // 0x0027A4BC
    // (game code of the fishing part, not decompiled yet) everything is cleared
    void Func27A458(); // 0x0027A458
    // (game code of the fishing part, not decompiled yet; name is ours) the entries of a player are cleared
    // (unk_0x0.Func2EA2D4 and the entry of the fishing part)
    void ClearPlayer(u32 index); // 0x0027A3F8

    /* 0x0000 */ SvStorageDataUnk153FCInsect unk_0x0;
    /* 0x0CA8 */ SvStorageDataUnk153FCCA8 unk_0xCA8[4];
    /* 0x0D58 */ u32 unk_0xD58[3]; // (cleared by the constructor and Func27A458)
};
ASSERT_SIZE(SvStorageDataUnk153FC, 0xD64);

struct SvStorageData {
    /* 0x0000 */ u32 checksum;
    /* 0x0004 */ SvMailbox playerMailBoxLetters[4];
    /* 0x6E24 */ SvSecretStorage playerSecretStorages[4];
    /* 0x84A4 */ SvLetterPool letterPool;
    /* 0x14CB4 */ SvStorageDataUnk14CB4 unk_0x14CB4;
    /* 0x14ED4 */ SvStorageDataUnk14ED4 unk_0x14ED4;
    /* 0x15164 */ SvStorageDataUnk14ED4 unk_0x15164;
    /* 0x153F4 */ u8 unk_0x153F4[8];
    /* 0x153FC */ SvStorageDataUnk153FC unk_0x153FC;
    // (research: sharedData[4] (6 bytes each) at 0x15934 and 0x840 bytes; the record before is 0xD64 bytes long)
    /* 0x16160 */ u32 unk_0x16160;
    /* 0x16164 */ u32 unk_0x16164; // (the words 0x16164..0x16178 except 0x1616C are cleared by SvSharedData::Reset)
    /* 0x16168 */ u32 unk_0x16168;
    /* 0x1616C */ u32 unk_0x1616C;
    /* 0x16170 */ u32 unk_0x16170;
    /* 0x16174 */ u32 unk_0x16174;
    /* 0x16178 */ u32 unk_0x16178;
    /* 0x1617C */ u8 unk_0x1617C[0x10];
};
ASSERT_OFFSET(SvStorageData, unk_0x16160, 0x16160);
ASSERT_SIZE(SvStorageData, 0x1618C);

// Starts at 0x71900
struct SvSharedData {
    // (name is ours) the parts are cleared for a new save: the mailboxes and the secret storages of all players, the
    // letter pool, the census data, the tourney records and some words of the storage data (not unk_0x0, unk_0x14CB4)
    void Reset(); // 0x001DF9E8
    void ClearUnk_0x0(); // 0x001E08AC
    // the checksums of all parts / all of them are right (names are ours)
    void UpdateChecksums(); // 0x0070FAA4
    bool IsValid(bool isLogged); // 0x0070FAF0

    /* 0x0000 */ SvSharedDataUnk0 unk_0x0;
    /* 0x0024 */ SvSharedDataUnk24 unk_0x24;
    /* 0x0C0C */ SvCensusData playerStats;
    /* 0x2054 */ SvStorageData storageBox;
    /* 0x181E0 */ u8 unk_0x181E0[0x20];
};
ASSERT_SIZE(SvSharedData, 0x18200);

