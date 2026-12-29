#pragma once

// Letters (mail) and mail related flags.
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPersonalId.h"
#include <string.h>

// a person of a letter (the type and the names are ours): the id and its kind (1 a player, 2 and 6 see the functions of
// the letter; the constructor clears both)
namespace script {
class Phrase;
class WordPtrSv;
class IWord;
} // namespace script
namespace sead {
template <typename T0>
class IDelegate1;
} // namespace sead

// (game code, not decompiled yet; names after the addresses) a villager reference is copied / it is set (the villager
// below 0x18F, the personality below 8) / a text of a player is checked / the attached item is checked
struct SvNpcRef;
void Func6148BC(SvNpcRef* dst, const SvNpcRef* src); // 0x006148BC
struct SvMail;
// (game code, not decompiled yet) a check of a letter (the sender, its kind 7; SvStorageDataUnk14ED4::TakeOver passes 0)
bool Func7596D0(const SvMail* mail, u32 a); // 0x007596D0
// (names are ours) the letter of an index of a mailbox of ten letters (the first one for a wrong index; a copy in the
// shared area) / the letter of the index becomes a copy of mail (game code, not decompiled yet)
SvMail* GetMailboxLetter(SvMail* letters, u32 index); // 0x002C05F8
void SetMailboxLetter(SvMail* letters, u32 index, const SvMail* mail); // 0x002C0550
// (name is ours) the letter of the index becomes empty (no test of the index)
void ClearMailboxLetter(SvMail* letters, u32 index);

#pragma pack(push, 1)
struct SvMailPerson {
    SvMailPerson()
    {
        std::memset(static_cast<void*>(&id), 0, 0x30);
        kind = 0;
    }

    // (names are ours) the person from an id / from a villager (0x006148BC), with the kind; the kind becomes 6 / 1 and 3
    // become 3, 2 and 4 become 4, the others 5
    void Set(const SvPersonalId* other, u8 kind); // 0x005CCF6C
    // (game code, not decompiled yet; falls through into the copy of the id) the kind 1 and the id
    void SetPlayer(const SvPersonalId* other); // 0x001B503C
    void SetNpc(const void* npc, u8 kind); // 0x005CCF64
    // the kind 6 (the receiver of a letter to the future, see SvMail::SetReceiverFuture)
    void SetKindFuture(); // 0x005CCB40
    // (open, see docs/pending_names.md) the kind 1/3 becomes 3, 2/4 becomes 4, the others 5 (the villager letters call it
    // after SetSenderNpc)
    void Func5CCF24(); // 0x005CCF24

    /* 0x0000 */ SvPersonalId id;
    /* 0x002E */ u16 pad_0x2E;
    /* 0x0030 */ u8 kind;
};
#pragma pack(pop)
ASSERT_SIZE(SvMailPerson, 0x31);

// the 8 bytes at the end of a letter (type and name ours): an empty constructor, copied with its own assignment
struct SvMailMelody {
    SvMailMelody() {}
    // (empty, in a file of its own: the original calls it from ~SvMail and armlink put a nop in the place of the
    // call)
    ~SvMailMelody();
    SvMailMelody& operator=(const SvMailMelody& other); // 0x00311C60

    /* 0x0000 */ u32 data[2];
};
ASSERT_SIZE(SvMailMelody, 0x8);

struct SvMail {
    // (game code of dSvMail, not decompiled yet) the members are built and the letter is cleared / the members are
    // destroyed / the letter is cleared (name is ours)
    SvMail(); // 0x002FF2AC
    ~SvMail(); // 0x002F77EC
    void Clear(); // 0x002FF34C
    // (ARMCC's copy of the implicit assignment; the texts are copied with their terminators)
    SvMail& operator=(const SvMail& other); // 0x005CCFF4
    // (game code of the file of the letters, dSvMail.cpp; names are ours) the kind in the bits 0..2 of letterFlag /
    // a new letter of the current player on a paper / the receiver is the villager of an index / the receiver is the
    // current player (kind 6, future letter) / the sender is a player / a villager / the paper (two copies) / the kind 1
    // becomes 2 / the receiver is the player of a save number (then the header of the current player unless keepHeader)
    // / the kind 3 becomes 1, without an attached item the bits 3..4 become 1 / the bit 0x40 / the texts
    void SetStatus(u32 kind); // 0x005CC70C
    void InitPlayerLetter(const SvFgName& paper); // 0x005CC724
    void SetReceiverNpc(s32 npcIndex); // 0x005CC804
    void SetReceiverFuture(); // 0x005CC894
    void SetSenderPlayer(const SvPersonalId* id); // 0x005CC8F4
    void SetSenderNpc(const void* npc); // 0x005CC904
    void SetPaper(const SvFgName& paper); // 0x005CC914
    void MarkOpened(); // 0x005CC954
    void SetPaper2(const SvFgName& paper); // 0x005CC974
    void SetReceiverPlayer(u32 saveNo, bool keepHeader); // 0x005CC9B4
    void FinishWriting(); // 0x005CCAF4
    // (open) bit 0x40 of letterFlag is set / cleared (only caller: 0x5026B8)
    void Func5CCF74(); // 0x005CCF74
    void Func5CCFA4(); // 0x005CCFA4
    script::WordPtrSv GetBody(); // 0x005CCF84
    script::WordPtrSv GetSignature(); // 0x005CCFB4
    script::WordPtrSv GetHeader(); // 0x005CCFD4
    // the letter is written from messages by MailLoadAdapt (see there; the callback gets the phrase first, the villager
    // is set as the word 2B8/0 of the phrase); true: it is written
    void WriteFromPhrase(script::Phrase* phrase, const void* npc); // 0x005CCA48
    // (names are ours) the letter is written from a label of a file to a player on a paper (a value; the callback gets
    // the phrase first) / it is sent (three values; true: sent)
    bool Func306374(const char* file, s32 label, const SvPersonalId* player, const SvFgName* paper, u32 a,
                    sead::IDelegate1<script::Phrase*>* callback); // 0x00306374
    // (result: NULL or a byte that gets the result kind 3, or 1 / 2 when the letter could not be sent)
    bool Func2FF418(u32 a, u32 b, u8* result); // 0x002FF418
    // (game code, not decompiled yet; names are ours) no kind in the bits 0..2 of letterFlag / the attached item and
    // the bits 3..4 of letterFlag
    bool Func759120() const; // 0x00759120
    // (game code, not decompiled yet; names after the addresses) the kind of the receiver (receiver.kind) is 2 or 4 / 6 /
    // 1 or 3, the status (bits 0..2 of letterFlag) is 3, the status, the bits 3..4 of letterFlag (the appearance of the
    // attached item), the name of the sender as a word
    bool Func7590A8() const; // 0x007590A8
    bool Func7590C0() const; // 0x007590C0
    bool Func759208() const; // 0x00759208
    bool Func7590D4() const; // 0x007590D4
    // the receiver is someone of another town: a player (kind 1/3/6) whose town differs from the town of the save, a
    // villager (kind 2/4) whose town differs; false for the other kinds (name is ours)
    bool IsReceiverInOtherTown() const; // 0x00759144
    // the receiver as a player (kind 1, 3 or 6) / as a villager (kind 2 or 4); NULL for the other kinds (names are ours)
    const SvPersonalId* GetReceiverPlayer() const; // 0x007590EC
    const SvNpcRef* GetReceiverNpc() const; // 0x0075908C
    // the bit 5 of letterFlag (the mail paper of the text area is 42 instead of 41)
    bool Func75910C() const; // 0x0075910C
    // the status of the letter (GetStatus: the bits 0..2 of letterFlag; names are ours, the others unknown yet)
    enum Status
    {
        STATUS_UNKNOWN_0 = 0,
        STATUS_UNREAD = 1,
        STATUS_UNKNOWN_2 = 2,
        STATUS_UNKNOWN_3 = 3,
    };
    u32 GetStatus() const; // 0x00759DF0
    u32 Func759134() const; // 0x00759134
    void GetSenderName(script::IWord* word) const; // 0x00759220
    bool Func769154(const SvFgName& item, u32 value); // 0x00769154
    bool LoadNpc(const char* toFile, s32 toLabel, const char* bodyFile, s32 bodyLabel, const char* fromFile,
                 s32 fromLabel, const void* npc, const SvPersonalId* player, const SvFgName* paper,
                 sead::IDelegate1<script::Phrase*>* callback); // 0x005CCB4C
    bool LoadPlayer(const char* file, s32 toLabel, s32 bodyLabel, s32 fromLabel, const SvPersonalId* player,
                    const SvFgName* paper, u8 senderString,
                    sead::IDelegate1<script::Phrase*>* callback); // 0x005CCC30
    bool LoadNpcRandom(const char* toFile, s32 toLabel, const char* bodyFile, s32 labelA, s32 labelB, s32 labelC,
                       const char* fromFile, s32 fromLabel, const void* npc, const SvPersonalId* player,
                       const SvFgName* paper, sead::IDelegate1<script::Phrase*>* callback); // 0x005CCCE0
    bool LoadPlayer(const char* file, s32 label, const SvPersonalId* player, const SvFgName* paper, u8 senderString,
                    void (*callback)(script::Phrase*)); // 0x005CCDC4
    bool LoadPlayer(const char* file, s32 toLabel, s32 bodyLabel, s32 fromLabel, const SvPersonalId* player,
                    const SvFgName* paper, u8 senderString, void (*callback)(script::Phrase*)); // 0x005CCE74

    void Func30D044(u16 villagerId, const SvPersonalId* player, u32 kind, SvFgName present, s32 value); // 0x0030D044
    // the letter of the villager is written with MailLoadAdapt::LoadNpc (the callback gets the phrase first, then the words of
    // the villager are set); true: written
    bool Func30DFEC(const char* file, s32 label, const void* npc, const SvPersonalId* player, const SvFgName* paper, sead::IDelegate1<script::Phrase*>* callback); // 0x0030DFEC
    // (ARM, in another part; a getter that ARMCC kept out of line) &mail->attachedItem
    const SvFgName* Func311B8C() const; // 0x00311B8C
    // the sender of a letter when it is a player (sender.kind 1, 3 or 6), else NULL
    const SvPersonalId* Func311C40() const; // 0x00311C40
    void Func5BBEFC(); // 0x005BBEFC
    // the time capsule of a letter of the mailbox (NAME_TIME_CAPSULE with the capsule index from letterType) as an item
    // (name is ours)
    SvFgName GetTimeCapsuleItem() const; // 0x005BC13C

    /* 0x0000 */ SvMailPerson receiver;
    /* 0x0031 */ u8 pad_0x31[3];
    /* 0x0034 */ SvMailPerson sender;
    /* 0x0065 */ u8 pad_0x65[3];
    /* 0x0068 */ char16 header[0x21]; // Max amount is 32 UTF-16 characters (and the terminator)
    /* 0x00AA */ char16 body[0xC1]; // Max amount is 192 UTF-16 characters (and the terminator)
    /* 0x022C */ char16 signature[0x21]; // Max amount is 32 UTF-16 characters (and the terminator)
    /* 0x026E */ u8 receiverNameIndent;
    /* 0x026F */ u8 paperId;
    /* 0x0270 */ u8 letterFlag; // 9 closed
    /* 0x0271 */ u8 stringIdOfSender;
    /* 0x0272 */ u8 letterType; // 0x88 time capsule
    /* 0x0273 */ u8 unk_0x273;
    /* 0x0274 */ SvFgName attachedItem;
    /* 0x0278 */ SvMailMelody melody;
};
ASSERT_SIZE(SvMail, 0x280);

struct SvGulliverMail {
    enum Name {
        None = 0x0,
        SouthKorea = 0x1,
        EasterIslands = 0x2,
        Scotland = 0x3,
        Russia = 0x4,
        Singapore = 0x5,
        Denmark = 0x6,
        Belgium = 0x7,
        Spain = 0x8,
        France = 0x9,
        Rome = 0xA,
        Japan = 0xB,
        Ireland = 0xC,
        HowAreYou = 0xD, // he asks how you are and all
        Mexico = 0xE,
        Germany = 0xF,
        Netherlands = 0x10,
        DoYouMissMe = 0x11, // he says he is becoming a movie star
        Kenya = 0x12,
        Egypt = 0x13,
        China = 0x14,
        Greece = 0x15,
        England = 0x16,
        Australia = 0x17,
        Vietnam = 0x18,
        Sweden = 0x19,
        Thailand = 0x1A,
        India = 0x1B,
        Peru = 0x1C,
        Hawaii = 0x1D,
        Portugal = 0x1E,
        Empty = 0x1F, // Probably unused
        Empty2 = 0x20, // Probably unused
        Empty3 = 0x21, // Probably unused
        Empty4 = 0x22, // Probably unused
        Empty5 = 0x23, // Probably unused
        Empty6 = 0x24, // Probably unused
        Empty7 = 0x25, // Probably unused
        Empty8 = 0x26, // Probably unused
        Empty9 = 0x27, // Probably unused
        Empty10 = 0x28, // Probably unused
        Empty11 = 0x29, // Probably unused
        Empty12 = 0x2A, // Probably unused
        Empty13 = 0x2B, // Probably unused
        Empty14 = 0x2C, // Probably unused
        Empty15 = 0x2D, // Probably unused
        WrongGuess1 = 0x2E,
        WrongGuess2 = 0x2F,
        WrongGuess3 = 0x30,
    };
};

struct SvPrizeMailFlags {
    /* 0x0000.0 */ u8 first : 1;
    /* 0x0000.1 */ u8 second : 1;
    /* 0x0000.2 */ u8 third : 1;
    /* 0x0000.3 */ u8 pad_0x0_3 : 5;
};
ASSERT_SIZE(SvPrizeMailFlags, 0x1);

struct SvSnowmanMailFlags {
    /* 0x0000.0 */ u8 snowtykeSleigh : 1; // when only building snowtyke
    /* 0x0000.1 */ u8 snowtykeSnowBunny : 1; // when building 3 of his family members
    /* 0x0000.2 */ u8 snowtykeSmallIgloo : 1; // when building 2 of his family members
    /* 0x0000.3 */ u8 snowtykeSnowmanMatryoshka : 1; // when getting whole family together
    /* 0x0000.4 */ u8 snowboyGift : 1;
    /* 0x0000.5 */ u8 pad_0x0_5 : 3;
};
ASSERT_SIZE(SvSnowmanMailFlags, 0x1);

struct SvFutureMail {
    /* 0x0000 */ SvMail letterForFutureSelf;
    /* 0x0280 */ SvTime receiveDate; // ctor sets 0x7FFFFFFFFFFFFFFF (max positive U64)
};
ASSERT_SIZE(SvFutureMail, 0x288);

// The letter pool of the town (SvStorageData::letterPool; type and names are ours): the letters that wait for the next
// delivery to the mailboxes of the players and to the villagers (Other/dTownMailSend.h), and the times of the
// deliveries
struct SvLetterPool {
    static const u32 LETTER_NUM = 80;

    // the first free letter (SvMail::Func759120; -1: none) / the letter of an index / it is cleared (the copy falls
    // into SvMail::Clear) / a letter is copied to an index
    s32 FindFreeLetter(); // 0x00711124
    SvMail* GetLetter(u32 index); // 0x00711164
    void ClearLetter(u32 index); // 0x002FF340
    void SetLetter(u32 index, const SvMail* mail); // 0x001E4904
    // whether a delivery is due at a date: the date is not before lastCheckTime and not before nextDeliveryTime. The
    // times are updated (UpdateTimes) unless the date lies between them; without a valid lastCheckTime or with a date
    // before it they are updated and false is returned
    bool IsDeliveryDue(nn::fnd::DateTimeParameters date); // 0x001E47D0
    // lastCheckTime becomes the date, nextDeliveryTime the next delivery time after it (9:00 before 9:00, 17:00 before
    // 17:00, else 9:00 of the next day)
    void UpdateTimes(nn::fnd::DateTimeParameters date); // 0x001E4850
    // all letters and both times are cleared
    void Clear(); // 0x001E49AC
    // the empty letters are removed (the others move to the front in their order); the number of letters
    s32 Compact(); // 0x001E49E8

    /* 0x0000 */ SvMail letters[LETTER_NUM];
    /* 0xC800 */ SvTime lastCheckTime;
    /* 0xC808 */ SvTime nextDeliveryTime;
};
ASSERT_SIZE(SvLetterPool, 0xC810);

