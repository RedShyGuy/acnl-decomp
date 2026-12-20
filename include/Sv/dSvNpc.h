#pragma once

// Villagers (NPCs) living in the town.
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include <cstring>
#include <stddef.h>

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvPersonalId.h"

namespace nn {
namespace fnd {
struct DateTimeParameters;
} // namespace fnd
} // namespace nn
namespace script {
class MailChecker;
} // namespace script
struct Bits64;
struct NpcCampingCarInfo;
struct FgDataItem;
struct NpcNmlRecord;
struct SvFgBlock;
struct SvNpc;
struct SvPlayer;

// A letter of a player to a villager that the villager has not answered yet (four in SvNpcHomeHistory; names are ours).
// An empty one is the word 0x00007FFE (NAME_EMPTY, kind 0, days 0; g_Unknown88FC64): the code copies them as words
// (ClearPlayerLetters, AnswerPlayerLetters, Func10EA0C).
struct SvNpcPlayerLetter {
    // the kind of the reply after the letter of the player (the labels of the reply files "Mail_<code>_Re<label>" of the
    // villager; 0: no letter)
    enum Kind {
        KIND_NONE = 0,
        KIND_BD = 1,     // "ReBD"
        KIND_MOVEIN = 2, // "ReMovein"
        KIND_WINTER = 3, // "ReWinter"
        KIND_SP = 4,     // "ReSP" (the reply depends on the attached item)
        KIND_SHORT = 5,  // "ReShort"
        KIND_BLANK = 6,  // "ReBlank"
        KIND_LONG = 7,   // "ReLong"
        KIND_RND = 8,    // "ReRND1"/"ReRND2" (a letter of three random parts)
    };

    // empty (like SvFgName(): the word 0x00007FFE)
    constexpr SvNpcPlayerLetter() : item(SvFgName::NAME_EMPTY), kind(KIND_NONE), days(0) {}

    // the four bytes as one word (like SvFgName::GetWord/SetWord)
    u32 GetWord() const
    {
        u32 word;
        __builtin_memcpy(&word, this, sizeof(word));
        return word;
    }
    void SetWord(u32 word) { __builtin_memcpy(static_cast<void*>(this), &word, sizeof(word)); }

    /* 0x0 */ u16 item; // the attached item (SvFgName::Name)
    /* 0x2 */ s8 kind;  // Kind
    /* 0x3 */ s8 days;  // counted down by the day change; a letter whose days run out is dropped
};
ASSERT_SIZE(SvNpcPlayerLetter, 0x4);

namespace libms {
class FlowNodeBranch;
} // namespace libms

#pragma pack(push, 1)
// The bit fields of SvNpcHomeHistory at 0xB6 (10 bytes, names after the byte and the bit): the talk of the villagers
// reads and writes them by the index of the field (0..40; AddValue, SetValue, 0x0070FBA8, AcNpcNml::TalkRcpt).
// The defaults are 0 except the field 11 (25). (src/Sv/dSvNpcHomeHistoryFlags.cpp; the out-of-line constructor
// 0x001E0684 (memclr and ResetAll) is not written: a constructor would delete the one of the union in SvNpcHomeHistory)
struct SvNpcHomeHistoryFlags {
    static const u32 FIELD_NUM = 41;

    // (names are ours) all fields get their defaults (without the memset of SetDefaults)
    void ResetAll(); // 0x001DFC58
    // a value is added to a field with a number (0, 1, 5, 6, 9..13, 21): it stays between 0 and its largest value (14
    // for the fields of 4 bits); false for the other fields
    bool AddValue(u32 index, s32 value); // 0x001DFF60
    // a field gets a value (the fields of one bit: value != 0); false for an index from FIELD_NUM on
    bool SetValue(u32 index, u32 value); // 0x001E0224
    // (names are ours; copies in the shared code) the value of a field (-1 for an index from FIELD_NUM on) / the
    // branches 108..118 of the flows of the villagers (AcNpcNml::TalkRcpt::OnBranch): 108 the field of the parameter is
    // 1 (case 0), the others a field (0, 1, 5, 6, 9..13, 21) has at least the parameter (case 0); RESULT_NONE (0) for
    // the other branches, else 1 with *index set
    s32 GetValue(u32 index) const; // 0x0070FDD0
    s32 TestBranch(u32* index, const libms::FlowNodeBranch& node) const; // 0x0070FBA8
    // (names are ours; no caller in code.bin) the functions of single fields that AddValue/SetValue contain
    void SetUnk0x0_6(bool on); // 0x001DFB08
    void AddUnk0x0_0(s32 value); // 0x001DFB20
    void AddUnk0x3_1(s32 value); // 0x001DFB54
    void AddUnk0x4_1(s32 value); // 0x001DFBA4
    void AddUnk0x0_3(s32 value); // 0x001DFBD8
    void SetUnk0x6_7(bool on); // 0x001DFC0C
    void AddUnk0x4_4(s32 value); // 0x001DFC24

    // (inline) all fields get their defaults
    void SetDefaults()
    {
        std::memset(this, 0, sizeof(*this));
        for (u32 i = 0; i < FIELD_NUM; i++) {
            Reset(i);
        }
    }
    // (inline) the field gets its default
    void Reset(u32 index)
    {
        switch (index) {
        case 0:
            unk_0x0_0 = 0;
            break;
        case 1:
            unk_0x0_3 = 0;
            break;
        case 2:
            unk_0x0_6 = 0;
            break;
        case 3:
            unk_0x0_7 = 0;
            break;
        case 4:
            unk_0x1_0 = 0;
            break;
        case 5:
            unk_0x1_1 = 0;
            break;
        case 6:
            unk_0x1_5 = 0;
            break;
        case 7:
            unk_0x2_1 = 0;
            break;
        case 8:
            unk_0x2_2 = 0;
            break;
        case 9:
            unk_0x2_3 = 0;
            break;
        case 10:
            unk_0x2_6 = 0;
            break;
        case 11:
            unk_0x3_1 = 25;
            break;
        case 12:
            unk_0x4_1 = 0;
            break;
        case 13:
            unk_0x4_4 = 0;
            break;
        case 14:
            unk_0x4_7 = 0;
            break;
        case 15:
            unk_0x5_0 = 0;
            break;
        case 16:
            unk_0x5_1 = 0;
            break;
        case 17:
            unk_0x5_2 = 0;
            break;
        case 18:
            unk_0x5_3 = 0;
            break;
        case 19:
            unk_0x5_4 = 0;
            break;
        case 20:
            unk_0x5_5 = 0;
            break;
        case 21:
            unk_0x5_6 = 0;
            break;
        case 22:
            unk_0x6_0 = 0;
            break;
        case 23:
            unk_0x6_1 = 0;
            break;
        case 24:
            unk_0x6_2 = 0;
            break;
        case 25:
            unk_0x6_3 = 0;
            break;
        case 26:
            unk_0x6_4 = 0;
            break;
        case 27:
            unk_0x6_5 = 0;
            break;
        case 28:
            unk_0x6_6 = 0;
            break;
        case 29:
            unk_0x6_7 = 0;
            break;
        case 30:
            unk_0x7_0 = 0;
            break;
        case 31:
            unk_0x7_1 = 0;
            break;
        case 32:
            unk_0x7_2 = 0;
            break;
        case 33:
            unk_0x7_3 = 0;
            break;
        case 34:
            unk_0x7_4 = 0;
            break;
        case 35:
            unk_0x7_5 = 0;
            break;
        case 36:
            unk_0x7_6 = 0;
            break;
        case 37:
            unk_0x7_7 = 0;
            break;
        case 38:
            unk_0x8_0 = 0;
            break;
        case 39:
            unk_0x8_1 = 0;
            break;
        case 40:
            unk_0x8_2 = 0;
            break;
        }
    }

    /* 0x0000.0 */ u8 unk_0x0_0 : 3; // 0
    /* 0x0000.3 */ u8 unk_0x0_3 : 3; // 1
    /* 0x0000.6 */ u8 unk_0x0_6 : 1; // 2
    /* 0x0000.7 */ u8 unk_0x0_7 : 1; // 3
    /* 0x0001.0 */ u8 unk_0x1_0 : 1; // 4
    /* 0x0001.1 */ u8 unk_0x1_1 : 4; // 5
    /* 0x0001.5 */ u16 unk_0x1_5 : 4; // 6
    /* 0x0002.1 */ u8 unk_0x2_1 : 1; // 7
    /* 0x0002.2 */ u8 unk_0x2_2 : 1; // 8
    /* 0x0002.3 */ u8 unk_0x2_3 : 3; // 9
    /* 0x0002.6 */ u16 unk_0x2_6 : 3; // 10
    /* 0x0003.1 */ u16 unk_0x3_1 : 8; // 11
    /* 0x0004.1 */ u8 unk_0x4_1 : 3; // 12
    /* 0x0004.4 */ u8 unk_0x4_4 : 3; // 13
    /* 0x0004.7 */ u8 unk_0x4_7 : 1; // 14
    /* 0x0005.0 */ u8 unk_0x5_0 : 1; // 15
    /* 0x0005.1 */ u8 unk_0x5_1 : 1; // 16
    /* 0x0005.2 */ u8 unk_0x5_2 : 1; // 17
    /* 0x0005.3 */ u8 unk_0x5_3 : 1; // 18
    /* 0x0005.4 */ u8 unk_0x5_4 : 1; // 19
    /* 0x0005.5 */ u8 unk_0x5_5 : 1; // 20
    /* 0x0005.6 */ u8 unk_0x5_6 : 2; // 21
    /* 0x0006.0 */ u8 unk_0x6_0 : 1; // 22
    /* 0x0006.1 */ u8 unk_0x6_1 : 1; // 23
    /* 0x0006.2 */ u8 unk_0x6_2 : 1; // 24
    /* 0x0006.3 */ u8 unk_0x6_3 : 1; // 25
    /* 0x0006.4 */ u8 unk_0x6_4 : 1; // 26
    /* 0x0006.5 */ u8 unk_0x6_5 : 1; // 27
    /* 0x0006.6 */ u8 unk_0x6_6 : 1; // 28
    /* 0x0006.7 */ u8 unk_0x6_7 : 1; // 29
    /* 0x0007.0 */ u8 unk_0x7_0 : 1; // 30
    /* 0x0007.1 */ u8 unk_0x7_1 : 1; // 31
    /* 0x0007.2 */ u8 unk_0x7_2 : 1; // 32
    /* 0x0007.3 */ u8 unk_0x7_3 : 1; // 33
    /* 0x0007.4 */ u8 unk_0x7_4 : 1; // 34
    /* 0x0007.5 */ u8 unk_0x7_5 : 1; // 35
    /* 0x0007.6 */ u8 unk_0x7_6 : 1; // 36
    /* 0x0007.7 */ u8 unk_0x7_7 : 1; // 37
    /* 0x0008.0 */ u8 unk_0x8_0 : 1; // 38
    /* 0x0008.1 */ u8 unk_0x8_1 : 1; // 39
    /* 0x0008.2 */ u8 unk_0x8_2 : 1; // 40
    /* 0x0008.3 */ u8 unk_0x8_3 : 5;
    /* 0x0009 */ u8 unk_0x9;
};
ASSERT_SIZE(SvNpcHomeHistoryFlags, 0xA);

struct SvNpcHomeHistory {
    // (Thumb, name is ours) the two item lists become empty, the letters of the player are cleared, then the record
    // (ClearNpcHomeHistory); the original builds the records of SvNpc and SvNpcDataUnk1767A with __aeabi_vec_ctor
    DECOMP_NOINLINE SvNpcHomeHistory(); // 0x00113FFC (Thumb)

    // a record of a player at a villager is cleared (the defaults of the constructor)
    void ClearNpcHomeHistory(); // 0x00308394 (Thumb)
    void Func113EE4(SvNpc* npc); // 0x00113EE4 (Thumb)
    // (main's day change chain, not written) called by Func30869C with the record and the player
    void Func113F34(SvPlayer* player); // 0x00113F34 (Thumb)
    // the record of a player at a villager is updated: the personal id, unk_0x0_6 (the player is of the town), unk_0xF0,
    // with isUpdate the time (with isCount the days since the last time: one day adds to unk_0x0_3, then Func113F34) and
    // the town; town NULL: the town of the save data, date NULL: the current date
    void Func30869C(SvPlayer* player, bool isUpdate, bool isCount, const SvTownId* town, const nn::fnd::DateTimeParameters* date); // 0x0030869C (Thumb)
    // a new record of a player at a villager (false without a valid personal id): cleared, updated (Func30869C) and the
    // name of the player is written into unk_0x50
    bool SetupNpcHomeHistory(SvPlayer* player, bool isUpdate, const SvTownId* town, const nn::fnd::DateTimeParameters* date); // 0x003085B8 (Thumb)

    /* 0x0000 */ SvPersonalId unk_0x0;
    /* 0x002E */ char16 unk_0x2E[17]; // research name: Zerod / Related to class script::WordPtrSv, technically same buffer as UnkName
                                      // (a text of 16 characters: AcNpcNml::TalkRcpt::vf_0x34)
    /* 0x0050 */ char16 unk_0x50[9]; // research name: UnkName / Related to class script::WordPtrSv, technically same buffer as Zerod
    /* 0x0062 */ SvFgName unk_0x62[8]; // Group 1; Some Items (a list, empty items at the end); Set to 0x00007ffe in player ctor
    // (unk_0x82[0]: an item that came from a former home of the villager, see PlaceItemInNpcRoom 0x005B81BC; unk_0xD6
    // is its time)
    /* 0x0082 */ SvFgName unk_0x82[8]; // Group 2; Some Items (a list, empty items at the end); Set to 0x00007ffe in player ctor
    /* 0x00A2 */ SvFgName unk_0xA2; // Group 3; Some Item; Set to 0x00007ffe in player ctor
    // the letters of the player to the villager that it has not answered yet (AnswerPlayerLetters)
    /* 0x00A6 */ SvNpcPlayerLetter playerLetters[4];
    // (bit fields; the talk of the villagers reads them by the index of the field: flags; the other names are the
    // older ones of the users)
    union {
        /* 0x00B6 */ SvNpcHomeHistoryFlags flags;
        struct {
            /* 0x00B6.0 */ u32 unk_0xB6_0 : 3;
            /* 0x00B6.3 */ u32 unk_0xB6_3 : 3;
            /* 0x00B6.6 */ u32 unk_0xB6_6 : 1;
            /* 0x00B6.7 */ u32 unk_0xB6_7 : 1;
            /* 0x00B7.0 */ u32 unk_0xB7_0 : 1;
            /* 0x00B7.1 */ u32 unk_0xB7_1 : 4;
            /* 0x00B7.5 */ u32 unk_0xB7_5 : 4; // (into the bit 0 of 0xB8)
            /* 0x00B8.1 */ u32 unk_0xB8_1 : 1;
            /* 0x00B8.2 */ u32 unk_0xB8_2 : 1;
            /* 0x00B8.3 */ u32 unk_0xB8_3 : 3;
            /* 0x00B8.6 */ u32 unk_0xB8_6 : 3; // (into the bit 0 of 0xB9)
            /* 0x00B9.1 */ u32 unk_0xB9_1 : 8; // (into the bit 0 of 0xBA)
            /* 0x00BA.1 */ u32 unk_0xBA_1 : 3;
            /* 0x00BA.4 */ u32 unk_0xBA_4 : 3;
            /* 0x00BA.7 */ u32 unk_0xBA_7 : 1;
            /* 0x00BB.0 */ u32 unk_0xBB_0 : 1;
            /* 0x00BB.1 */ u32 unk_0xBB_1 : 1;
            /* 0x00BB.2 */ u32 unk_0xBB_2 : 1;
            /* 0x00BB.3 */ u32 unk_0xBB_3 : 1;
            /* 0x00BB.4 */ u32 unk_0xBB_4 : 1;
            /* 0x00BB.5 */ u32 unk_0xBB_5 : 1;
            /* 0x00BB.6 */ u32 unk_0xBB_6 : 2;
            // (the code reads the bytes 0xBC..0xBE one by one: AcNpcNml::Func6321E0, BsNpcMgr)
            // (single bits: the code tests and sets them one by one)
            /* 0x00BC.0 */ u8 unk_0xBC_0 : 1;
            /* 0x00BC.1 */ u8 unk_0xBC_1 : 1;
            /* 0x00BC.2 */ u8 unk_0xBC_2 : 1;
            /* 0x00BC.3 */ u8 unk_0xBC_3 : 1;
            /* 0x00BC.4 */ u8 unk_0xBC_4 : 1;
            /* 0x00BC.5 */ u8 unk_0xBC_5 : 1;
            /* 0x00BC.6 */ u8 unk_0xBC_6 : 1;
            /* 0x00BC.7 */ u8 unk_0xBC_7 : 1;
            /* 0x00BD.0 */ u8 unk_0xBD_0 : 7;
            /* 0x00BD.7 */ u8 unk_0xBD_7 : 1;
            /* 0x00BE.0 */ u8 unk_0xBE_0 : 1;
            /* 0x00BE.1 */ u8 unk_0xBE_1 : 7;
            /* 0x00BF */ u8 unk_0xBF;
        };
    };
    /* 0x00C0 */ SvTownId unk_0xC0;
    /* 0x00D6 */ SvTime unk_0xD6; // ctor sets 0x7FFFFFFFFFFFFFFF (no time; AcNpcNml::TalkRcpt::MessageRe7days reads it as a time)
    /* 0x00DE */ SvDate date1;
    /* 0x00E2 */ SvDate date2;
    /* 0x00E6 */ SvDate date3;
    /* 0x00EA */ SvDate date4;
    /* 0x00EE */ u16 unk_0xEE; // ctor sets to 0xFFFF
    /* 0x00F0 */ u8 unk_0xF0; // ctor sets to 0x31
    /* 0x00F1 */ u8 pad_0xF1;
};
#pragma pack(pop)
ASSERT_SIZE(SvNpcHomeHistory, 0xF2);

struct SvNpcStatus {
    /* 0x0000.0 */ u8 isBoxed : 1;
    /* 0x0000.1 */ u8 hasMoved : 1;
    /* 0x0000.2 */ u8 unk_0x0_2 : 1;
    // (one bit for each player; the code clears the four together: Func5B8CCC)
    /* 0x0000.3 */ u8 unk_0x0_3 : 4;
    /* 0x0000.7 */ u8 unk_0x0_7 : 1;
    /* 0x0001.0 */ u8 unk_0x1_0 : 1;
    // (a value 0..3, a state of the move of the villager: the code reads the bits 9 and 10 as one value)
    /* 0x0001.1 */ u8 unk_0x1_1 : 2;
    // (AcNpcNml::TalkRcpt::MessageReFirstE reads bits 11..13 as one value; research name of bit 13: RelatedToBelowButUnk)
    /* 0x0001.3 */ u8 unk_0x1_3 : 3;
    /* 0x0001.6 */ u8 movingToAnotherTown : 1;
    /* 0x0001.7 */ u8 unk_0x1_7 : 1;
    // (a value 0..3: AcNpcNml::TalkRcpt::MessageApDMoving writes 1 or 2)
    /* 0x0002.0 */ u8 unk_0x2_0 : 2;
    /* 0x0002.2 */ u8 unk_0x2_2 : 1;
    /* 0x0002.3 */ u8 unk_0x2_3 : 1;
    /* 0x0002.4 */ u8 unk_0x2_4 : 1;
    /* 0x0002.5 */ u8 unk_0x2_5 : 1;
    /* 0x0002.6 */ u8 unk_0x2_6 : 1;
    /* 0x0002.7 */ u8 unk_0x2_7 : 1;
    /* 0x0003.0 */ u8 unk_0x3_0 : 1;
    /* 0x0003.1 */ u8 unk_0x3_1 : 1;
    /* 0x0003.2 */ u8 unk_0x3_2 : 1;
    /* 0x0003.3 */ u8 unk_0x3_3 : 1;
    /* 0x0003.4 */ u8 unk_0x3_4 : 1;
    /* 0x0003.5 */ u8 unk_0x3_5 : 1;
    /* 0x0003.6 */ u8 unk_0x3_6 : 1;
    /* 0x0003.7 */ u8 unk_0x3_7 : 1;
};
ASSERT_SIZE(SvNpcStatus, 0x4);

struct BitSet32;

#pragma pack(push, 1)
struct SvNpc {
    // (Thumb, name is ours) the members are built, then the villager is cleared (ClearVillager); called by the
    // constructors of SvNpcData, netgame::SaveBlock and the static initializer 0x00792BCC (__aeabi_vec_ctor)
    DECOMP_NOINLINE SvNpc(); // 0x00113D2C (Thumb)

    // (Thumb; names after the address) the functions of the table g_NpcDayStateFuncs (pointers to members of the class of
    // the villager, called on the first of the ten villagers of the town): a state of the day for a random villager of
    // the set
    void Func10DA40(BitSet32* villagers); // 0x0010DA40 (Thumb)
    void Func10DA74(BitSet32* villagers); // 0x0010DA74 (Thumb)
    // (in another part, not written)
    void Func10D574(BitSet32* villagers); // 0x0010D574 (Thumb)
    // the state 5
    void Func10ED9C(BitSet32* villagers); // 0x0010ED9C (Thumb)
    // the talk topic 6 for tomorrow
    void Func10E59C(BitSet32* villagers); // 0x0010E59C (Thumb)
    // the states 14/15 when the record unk_0x173A4 is not set and no event is active
    void Func10DEE4(BitSet32* villagers); // 0x0010DEE4 (Thumb)
    void Func10DAF4(BitSet32* villagers); // 0x0010DAF4 (Thumb)

    // the design of the villager is cleared; a villager wearing a design gets the red / blue gym tee by the gender
    void ClearNpcDesign(); // 0x001137D4 (Thumb)
    // the five letters of the villager are cleared (the last one first) and the four years of birthdayLetterYears are 2011
    void ClearNpcLetters(); // 0x0011309C (Thumb)
    // the letters 0..3 of the villager are cleared and the four years of birthdayLetterYears are 2011
    void ClearNpcPlayerLetters(); // 0x00113448 (Thumb)
    // the status bits 16..17 and the flags 7, 8, 23 and 25 of the 16 records of the villager are cleared
    void ClearNpcRecordFlags(); // 0x001130E0 (Thumb)
    // the bits 16 and 17 of the status of the villager are cleared (status.unk_0x2_0)
    void ClearNpcStatusUnk2_0(); // 0x0030A86C
    // the villager is cleared to the defaults of its constructor (also the villager of netgame::SaveBlock)
    void ClearVillager(); // 0x00308CC8 (Thumb)
    // the villager wears a design of a display of the Able Sisters that is for sale (not the one it wore last, unk_0x2514):
    // the shirt becomes NAME_CUSTOM_SHIRT, with isCopyDesign the design is copied; the index of the display (-1: none)
    s32 DressNpcInAbleDesign(bool isCopyDesign); // 0x001135F4 (Thumb)
    // the first empty slot 0..3 (Func31082C) of the villager, -1 if all are used (called by the requests 0x5B..)
    s32 FindNpcFreeSlot(); // 0x0011A538 (Thumb)
    // the index 0..15 of the item in the list Func310880 of the villager, -1 if not there or empty (no callers in code.bin)
    s32 FindNpcItemIndex(const SvFgName* item); // 0x0011A1EE (Thumb)
    // the record of npc (NULL: the villager has none)
    NpcNmlRecord* FindNpcNmlRecord() const; // 0x0030C75C
    // (Thumb) items of the room of the villager
    void Func11262C(const SvFgName* item); // 0x0011262C
    void Func112D48(s32 index, const SvFgName* item, s32 value); // 0x00112D48
    // (Thumb; 0x00112E14 is its ARM veneer) the item at unk_0x8E6 of the villager is set when it is empty or passes
    // Func30BB68; true when it was set
    bool Func112E1C(const SvFgName* item); // 0x00112E1C (Thumb)
    // (Thumb)
    void Func112FB0(s32 value, SvPlayer* player, s32 c); // 0x00112FB0
    // (Thumb) the villager is moving out (EventReMoveout)
    void Func113480(); // 0x00113480
    // (Thumb) once per villager (status bit unk_0x2_2): when the camping car info data belongs to the model of the villager,
    // its furniture items 0..15 are replaced by the equal items of the info (see TakeCampingCarItem)
    void Func1134AC(const void* data); // 0x001134AC
    // (Thumb) a letter of the player to the villager (NULL: none)
    SvMail* Func113840(SvPlayer* player); // 0x00113840
    void Func1138BC(s32 index); // 0x001138BC
    // the item (compared by its id) is removed from the list unk_0x8C6 and the list is packed (false: not in the list)
    bool Func113CBC(const SvFgName* item); // 0x00113CBC (Thumb)
    SvFgName* Func113D14(s32 index); // 0x00113D14
    bool Func119900() const; // 0x00119900 (Thumb)
    SvFgName* Func119910(s32 index); // 0x00119910
    bool Func1199C4(const FgDataItem* items, SvFgBlock* layer0, SvFgBlock* layer1); // 0x001199C4
    // (Thumb) the letter of a villager to the player of an index (letter[index], NULL for index >= 4)
    SvMail* Func11A068(u32 playerIndex); // 0x0011A068
    s32 Func11A084() const; // 0x0011A084 (Thumb)
    // (Thumb) the number of the items unk_0x8D6[4] of the villager that are not empty / the item of an index (0..3; else
    // NULL)
    s32 Func11A1B8() const; // 0x0011A1B8
    bool Func11A1E0() const; // 0x0011A1E0 (Thumb)
    // the date matches the day value of the accessory table (meaning unknown)
    // the villager is in a state that takes the accessory away (Thumb; meaning unknown)
    bool Func11A3A8(); // 0x0011A3A8 (Thumb)
    // within 14 days of the date date2 of the villager (now and the current date), with unk_0x2508, the mail checker of the
    // letter scores more than a random number below 100
    bool Func11A458(script::MailChecker* checker, u32 unused, const nn::fnd::DateTimeParameters* now); // 0x0011A458 (Thumb)
    // (Thumb) a test of the villager and the player
    bool Func11A60C(const SvPlayer* player) const; // 0x0011A60C
    // (Thumb) the place (x, z, orientation) of the item index (12..15) of the room of the villager
    bool Func11AC64(s32* x, s32* z, s32* kind, u32 index, bool flag) const; // 0x0011AC64
    // (Thumb) an index of SvNpc::home for Func1198E8
    s32 Func11AF60(); // 0x0011AF60
    // (Thumb) a test of the villager and the person (BranchApproach, NNPC_Approach 1)
    bool Func11AFA0(const SvPersonalId* person) const; // 0x0011AFA0
    // (on a villager: its id is below 399, its personality below 8 and both town ids of its SvNpcRef are set)
    bool Func2FE4C0() const; // 0x002FE4C0
    // the current player has a record at the villager (Func309D90) with flags.unk_0x5_1, and the value of Func757124 of the
    // player is the one of GetNpcBirthdayYear(npc, 7, 0, NULL) (Other/dHelpers31.h)
    bool Func309A14(); // 0x00309A14 (Thumb)
    // the villager is asleep at the date (date NULL: the current date): the sleeping hours by the personality (the
    // tables 0x0088FE30.., with the early bird / night owl ordinance), not in a dream town, then the exceptions of Func3189EC
    bool Func309B70(const nn::fnd::DateTimeParameters* date); // 0x00309B70 (Thumb)
    // (Thumb; meaning unknown, 0 or not)
    s32 Func30AA74(); // 0x0030AA74
    // (Thumb) the item of the room layout of the villager at the index / another item of it at the index
    SvFgName Func30B5A8(s32 index); // 0x0030B5A8
    bool Func30D88C(SvMail* mail, const SvPersonalId* player, u32 a, u32 b, u8* result); // 0x0030D88C (Thumb)
    // the status bits 9..10 of the villager as one value are 2
    bool Func30E3E0() const; // 0x0030E3E0
    SvFgName Func31082C(s32 index); // 0x0031082C
    // (Thumb) an item of the villager by an index
    SvFgName Func310880(s32 index); // 0x00310880
    // a status bit 9 or 10 of the villager is set
    bool Func3111FC() const; // 0x003111FC
    // the list unk_0x8D6 / unk_0x8C6 is packed: the empty items move to the end
    void Func311AE8(); // 0x00311AE8 (Thumb)
    // (no caller in code.bin) the status bit 8 of the villager is set
    void Func312870(); // 0x00312870
    void Func3132E4(); // 0x003132E4 (Thumb)
    // (Thumb)
    s32 Func319CC8(s32 index); // 0x00319CC8
    // (ARM, in another part) the value SvNpcStatus::unk_0x1_3 grows by the days (at least 1), up to 7 / (meaning unknown)
    void Func5B8184(s32 days); // 0x005B8184
    // ---- callees of StartVillagerMoveOut ----
    // (ARM, in another part) the bit 14 of the status word of the villager (SvNpcStatus::movingToAnotherTown) is set
    void Func5B8C58(); // 0x005B8C58
    // (no referrer in the program or the modules; names after the address) bits of SvNpc::status: unk_0x1_1 (the move
    // state) is cleared / unk_0x1_7 is set or cleared / unk_0x0_3 (a bit for each player) is cleared
    void Func5B8C70(); // 0x005B8C70
    void Func5B8C88(bool isSet); // 0x005B8C88
    // (tail-called by 0x0030A1A8) SvNpc::status.unk_0x2_2 is set
    void Func5B8CA8(); // 0x005B8CA8
    // (ARM, in another part; through the veneer 0x0030A19C) SvNpc::unk_0x2490 becomes the year
    void Func5B8CC0(u16 year); // 0x005B8CC0
    void Func5B8CCC(); // 0x005B8CCC
    void Func5B8CE4(s32 value); // 0x005B8CE4
    // (Thumb) the year of the birthday of the villager whose window [birthday - daysBefore, birthday + daysAfter] holds the date
    // (NULL: the current date; daysBefore below 30, daysAfter 0..29; with both 0 the date must be the birthday); -1 for none
    s32 GetNpcBirthdayYear(u32 daysBefore, s32 daysAfter, const nn::fnd::DateTimeParameters* date); // 0x0030F298 (Thumb)
    // the furniture items 14 / 15 of the villager (Func310880: the indices 10 / 11)
    SvFgName GetNpcFurniture14() const; // 0x00310814
    SvFgName GetNpcFurniture15() const; // 0x00310820
    // the home history of the index (below 16, else NULL)
    SvNpcHomeHistory* GetNpcHomeHistory(u32 index); // 0x00112710 (Thumb)
    // the shirt (the clothes) of the villager
    SvFgName GetNpcShirt() const; // 0x0030F6F8
    // the start (isEnd 0) or the end (1) of the sleeping hours of the villager (hour << 8 | minute) by its personality and
    // the early bird / night owl ordinance
    u32 GetNpcSleepHour(u32 isEnd); // 0x00119FFC (Thumb)
    // the umbrella of a villager (SvNpc::umbrella; falls into the copy constructor of SvFgName)
    SvFgName GetNpcUmbrella() const; // 0x002FC9B8
    u32 GetVillagerCompatibility(const SvNpc* other) const; // 0x00520078
    // the villager has something left to give (furniture 14/15 unless the villager entry forbids it, else one of the ten
    // furniture items that is not bound to a slot, an insect/fish, worth 10000 or more or Func3132A8); no callers in code.bin
    bool HasNpcGivableItem(); // 0x0011A230 (Thumb)
    // the item is one of the ten furniture items (Func30B5A8) of the villager or of its four slots (Func31082C; then the
    // result of Func11AC64 for the slot); no callers in code.bin
    bool HasNpcItem(const SvFgName* item); // 0x00119950 (Thumb)
    // (Thumb) the villager slot is set up as the villager id: cleared, the reference, the town (not for value 2), the clothes,
    // song, room and furniture from the table g_UnknownA8449C, unk_0x2508 = value, date2 = today; with value 0 the status
    // bits 3..6 mark the players of the town; then the default catchphrase
    void InitVillager(u16 id, u8 value, const SvTownId* town); // 0x0030BE44 (Thumb)
    // Func2FB6DC(date, the time unk_0x8BE of the villager; date NULL: the current date); no callers in code.bin
    bool IsAfterNpcTime(const nn::fnd::DateTimeParameters* date); // 0x0011A41C (Thumb)
    // the furniture item index (Func30B5A8) is empty and of furniture type 0 / 11 / 8 (as in the original: an empty item has
    // no furniture type, so these are always false); no callers in code.bin
    bool IsNpcItemType0(s32 index); // 0x0011A504 (Thumb)
    bool IsNpcItemType11(s32 index); // 0x0011A56A (Thumb)
    bool IsNpcItemType8(s32 index); // 0x0011A59E (Thumb)
    // the shirt of the villager is a top or a one piece outfit; no callers in code.bin
    bool IsNpcShirtClothes(); // 0x0011A5D2 (Thumb)
    // (called by Func5B8CE4) the furniture item is put into the room of the villager (SvNpc::furniture through Func112D48;
    // isSend: in the multi player game the slot is sent to all): a wall item (Func303BD4) into the slot 10 or 11 by
    // Func3054B8, else into a slot of the range of Func3054B8 (0..2): a random slot with furniture of the same type, else a
    // random empty slot, else a slot whose item came from a former home of the villager (unk_0x82[0] of SvNpcHomeHistory);
    // the replaced item goes to the list unk_0x8D6, the item leaves the list unk_0x8C6 (Func113CBC)
    void PlaceItemInNpcRoom(const SvFgName* item, s32 isSend); // 0x005B81BC
    // (Thumb) the design of the villager is cleared; a villager wearing a design (Func30F704) gets its default shirt of the
    // table g_UnknownA8449C (without an entry: the red / blue gym tee by the gender)
    void ResetNpcDesignShirt(); // 0x003124A0 (Thumb)
    // the villager slot is cleared for a new villager: no partner (unk_0x2514), the letters and the four years of
    // birthdayLetterYears (2011), the default catchphrase and no design shirt
    void ResetNpcForMoveIn(); // 0x00112DB0 (Thumb)
    // the flags of the 16 records of the villager that hold for a day are cleared (the flag 31 stays after one day on New
    // Year's Day, the flag 21 stays on the birthday of the villager, the flag 16 in the week before it)
    void ResetNpcRecordDailyFlags(s32 days); // 0x00113348 (Thumb)
    // the four years of birthdayLetterYears are 2011, the flag 35 of the valid records is cleared and date2 becomes today
    void ResetNpcYears(); // 0x0011328C (Thumb)
    // in the multi player game the item of a furniture slot of the villager (index 0..15) is sent to all (NPC sub-packet 17)
    void SendNpcItemPacket(const SvFgName* item, s32 index); // 0x00113410 (Thumb)
    // the catchphrase becomes the common one (STR_Common 39)
    void SetCommonCatchphrase(); // 0x001132F8 (Thumb)
    // (Thumb) the catchphrase becomes the default one of the villager (STR_NNpc_habit by its model name, else STR_Common 39)
    void SetDefaultCatchphrase(); // 0x003123E0 (Thumb)
    // the month and the day of the birthday of the villager are the number words 0 and 1 of the phrase (two digits in the
    // regions of Europe and the Spanish and French Americas)
    void SetNpcBirthdayWords(script::Phrase* phrase) const; // 0x00113704 (Thumb)
    void SetNpcFurniture14(const SvFgName* item); // 0x00312120
    // the furniture items 15 / 14 of the villager are set
    void SetNpcFurniture15(const SvFgName* item); // 0x00312114
    // (Thumb; called by the move-in chain and the requests 0x5B..) the furniture item index (0..9) of the villager is set
    void SetNpcFurnitureA(s32 index, const SvFgName* item); // 0x0031212C (Thumb)
    // (Thumb; no caller in code.bin) the furniture item 10 + index (0..3) of the villager is set, then the four items 10..13
    // are moved together (the empty ones last)
    void SetNpcFurnitureB(s32 index, const SvFgName* item); // 0x00312044 (Thumb)
    // the villager hums the town tune (its melody becomes the town tune, the status bit 8 is set)
    void SetNpcMelodyToTownTune(); // 0x00113168 (Thumb)
    void SetNpcShirt(const SvFgName* shirt); // 0x003128B0
    // SvNpc::unk_0x8BE becomes the time of the date (NULL: the current date) plus days
    void SetNpcUnk8BE(s32 days, const nn::fnd::DateTimeParameters* date); // 0x00113118 (Thumb)
    // (Thumb) the item of the camping car info info that equals item (ignoring bit 15) and is not taken yet (takenMask: one
    // bit per item of the info, first the 16 of the list Func720184, then the 24 of Func71FF94), with its orientation
    // cleared; it is marked as taken. Without one: item itself. npc is not used.
    SvFgName TakeCampingCarItem(u32* takenMask, const SvFgName* item, const NpcCampingCarInfo* info); // 0x00312BB4 (Thumb)
    // the item unk_0x8EA of the villager: from the 1st to the 24th of December (Func312888) a new random item of all categories
    // that no other villager has, once a year (the year in unk_0x2490); otherwise it is empty
    void UpdateNpcDecemberItem(); // 0x00113190 (Thumb)

    /* 0x0000 */ SvNpcRef npc; // Which villager
    /* 0x0030 */ SvMyDesign pattern;
    /* 0x08A0 */ SvTownId townId1;
    /* 0x08B6 */ u8 melody[8]; // the packed melody the villager hums (SoundMgr::SPlayPackedMelody; AcNpcNml::TalkRcpt::ProcessTag13_3); the game copies the town tune 0x6E29A or makes a random one (EUR 1.5 IDA: 0x6BBBD4)
    /* 0x08BE */ SvTime unk_0x8BE; // ctor sets 0x7FFFFFFFFFFFFFFF (no time; the day change reads it as a time)
    // (two lists of four items: PlaceItemInNpcRoom 0x005B81BC takes the item out of unk_0x8C6 and puts the replaced item
    // of the room into unk_0x8D6)
    /* 0x08C6 */ SvFgName unk_0x8C6[4]; // Set to 0x00007ffe in player ctor
    /* 0x08D6 */ SvFgName unk_0x8D6[4]; // Set to 0x00007ffe in player ctor
    /* 0x08E6 */ SvFgName unk_0x8E6; // Group 3; Some Item; Set to 0x00007ffe in player ctor
    /* 0x08EA */ SvFgName unk_0x8EA; // Group 4; Some Item; Set to 0x00007ffe in player ctor
    /* 0x08EE */ SvNpcHomeHistory home[0x10]; // If moving: 0 = next home, 1 = current home | If not moving: 0 = current home, 1 = last home
    /* 0x180E */ u16 pad_0x180E;
    /* 0x1810 */ SvMail letter[5];
    /* 0x2490 */ u16 unk_0x2490; // Single; Set to 2011 in ctor
    // the year of the last birthday letter of the villager to each player (SendVillagerBirthdayLetters); 2011 in ctor
    /* 0x2492 */ u16 birthdayLetterYears[4];
    /* 0x249A */ SvFgName shirt; // 246E - 2471
    /* 0x249E */ SvFgName song; // 2472 - 2475
    /* 0x24A2 */ SvFgName wallpaper; // 2476 - 2479
    /* 0x24A6 */ SvFgName carpet; // 247A - 247D
    /* 0x24AA */ SvFgName umbrella; // 247E - 2481
    /* 0x24AE */ SvFgName furniture[0x10]; // 2482 - 24C1
    // (not a date as in the research: the constructor builds no SvDate here, and the save data has values below 399, like
    // an index of the villager tables; meaning not shown by code yet)
    /* 0x24EE */ u16 unk_0x24EE; // 24C2 - 24C3
    // the key of the room layout of the house of the villager (FieldFactory::Create reads it signed for the layout 2 of
    // Func6E565C, like UnknownA8449CEntry::roomLayout)
    /* 0x24F0 */ s8 roomLayout; // 24C4
    /* 0x24F1 */ u8 pad_0x24F1; // 24C5
    /* 0x24F2 */ char16 catchphrase[0xB]; // Last character is null terminator | 24C6 - 24DB
    /* 0x2508 */ u8 unk_0x2508; // ctor sets to 7
    /* 0x2509 */ u8 pad_0x2509;
    /* 0x250A */ SvDate date2; // This seems to be a date, maybe date last talked??
    /* 0x250E */ u8 unk_0x250E; // ctor sets to 2 / Also general flags? | 24E4
    /* 0x250F */ u8 unk_0x250F; // ctor sets to 0x18; 0x2 means they're at home
    /* 0x2510 */ SvNpcStatus status; // ctor sets to 0; bit 1 set: moving out, bit 2 set: moving in; bit 3 removed from all villagers when loading game, unk
    /* 0x2514 */ u8 unk_0x2514; // ctor sets to 0xFF
    /* 0x2515 */ s8 unk_0x2515; // ctor sets to 0xFF; a villager index (-1: none; read signed, Func64BC58)
    /* 0x2516 */ s8 unk_0x2516; // ctor sets to 0xFF; a villager index (-1: none; read signed, Func64BC58)
    /* 0x2517 */ u8 unk_0x2517; // ctor sets to 0
};
#pragma pack(pop)
ASSERT_SIZE(SvNpc, 0x2518);

namespace script {
class Phrase;
} // namespace script

// A time with three state bytes and a villager; the constructors set the time to "none" (SvTime()) and the bytes to 33,
// 0xFF, 9 (not the villager). (names are ours; the meaning of the bytes is open; svqst::TimeCapsule and the requests of the
// players start with it)
#pragma pack(push, 1)
struct SvNpcDataUnk1764E {
    SvNpcDataUnk1764E(); // 0x005BCFD0

    // the record is set (Func309DC8) and its unk_0x9 is not 3
    bool Func3097A8() const; // 0x003097A8
    // the request record is set (its topic unk_0x8 is below 33; all requests start with SvNpcDataUnk1764E)
    bool Func309DC8() const; // 0x00309DC8
    void Func30C5E4(); // 0x0030C5E4
    // the state is valid (Func309DC8) and unk_0x9 is 0 / below 2 / below 3
    bool Func30E498(); // 0x0030E498
    bool Func30E4C4(); // 0x0030E4C4
    bool Func30E838(); // 0x0030E838
    // (game code, not decompiled yet) the index (0..11) of the first value of the table 0x0089036C above unk_0x8 (12: none)
    u8 Func318A5C() const; // 0x00318A5C
    // (ARM, in another part) the data is reset (unk_0x8 33, the time cleared, unk_0x9 0xFF, unk_0xA 9, then the current date)
    void Func5BC8C8(); // 0x005BC8C8
    void Func5BC9B0(); // 0x005BC9B0
    // (ARM; through the veneer 0x00306C8C) the record unk_0x1764E is set up for a villager: unk_0x8 33, unk_0x9 1, the villager
    // at unk_0x1764E.villager (+0xB of the record), then a place on the field is searched
    void Func5BCAE0(s32 villager); // 0x005BCAE0
    void Func5BCCCC(); // 0x005BCCCC

    /* 0x0000 */ SvTime time;
    /* 0x0008 */ u8 unk_0x8; // 33
    /* 0x0009 */ u8 unk_0x9; // 0xFF
    /* 0x000A */ u8 unk_0xA; // 9
    /* 0x000B */ s8 villager; // the index of the villager (-1: none; not set by the constructor)
};
#pragma pack(pop)
ASSERT_SIZE(SvNpcDataUnk1764E, 0xC);

// A time capsule of the talk flow "Q03" (the item NAME_TIME_CAPSULE with the index in its bits; the letter of a capsule
// has SvMail::letterType 0x80 + the index, 8: due, 0x10: not early, 0x20: from the owner's villager who moved away; names
// are ours). The head is a SvNpcDataUnk1764E (the constructor 0x005BB464 runs its constructor first, then clears the
// capsule): time = when it was buried (the game date), unk_0x8 the request topic (3; 33: free), unk_0x9 the state (0/1
// given, 2 dug out early, 3 buried, 4/5 waiting, 6 the letter of a moved villager, 9 returned, 11 cleared; meanings after
// the code, partly open), unk_0xA the request kind (7); the villager byte is not used.
// (class name after the RTTI of the delegate sead::Delegate1<svqst::TimeCapsule, script::Phrase*>)
namespace svqst {
struct TimeCapsule : SvNpcDataUnk1764E {
    TimeCapsule(); // 0x005BB464
    // the name of the villager becomes the word 0 of the phrase (the callback of the capsule letters)
    void OnPhrase(script::Phrase* phrase); // 0x005BA900

    bool Func318FB4() const; // 0x00318FB4
    // the person is set into the time capsule (BranchQ03GiveC when the pockets are full)
    void Func5BA178(const SvPersonalId* person); // 0x005BA178
    // (the time capsules) a capsule is buried in a ring of radius 0..3 around unitX/unitZ on an empty place of the same
    // ground (soil or sand) / the buried capsule is dug out of the town field (or its place; false: none) / the capsule ends
    // (the villager learns it, the letter of the owner gets 0x28)
    bool Func5BA264(s32* outX, s32* outZ); // 0x005BA264
    void Func5BA488(SvPlayer* player); // 0x005BA488
    bool Func5BA798(s32* outX, s32* outZ); // 0x005BA798
    void Func5BA9B0(); // 0x005BA9B0
    void Func5BAB68(); // 0x005BAB68
    // (sets the date of the time capsule and unk_0x8 = 3)
    void Func5BAD04(AcNpc* npc); // 0x005BAD04
    // the day change of a time capsule by days days
    void Func5BADA0(s32 days); // 0x005BADA0
    void Func5BB450(); // 0x005BB450

    /* 0x0C */ SvNpcRef npc;  // the villager
    /* 0x3C */ s8 unitX;      // where it is buried (-1: not buried)
    /* 0x3D */ s8 unitZ;
    /* 0x3E */ s8 days;       // 14, 21 or 30 days until it is due
    /* 0x3F */ u8 pad_0x3F;
};
} // namespace svqst
ASSERT_SIZE(svqst::TimeCapsule, 0x40);
ASSERT_OFFSET(svqst::TimeCapsule, npc, 0xC);

// The time capsules of the town (SvNpcData::unk_0x1744C)
#pragma pack(push, 1)
struct SvTimeCapsuleList {
    SvTimeCapsuleList(); // 0x005BBDCC

    void Func5BBCF0(u32 saveNo); // 0x005BBCF0

    /* 0x000 */ svqst::TimeCapsule capsules[4][2]; // two for each player
    /* 0x200 */ s8 unk_0x200;                  // a villager index (-1 after the constructor; Func10E694 sets it)
    /* 0x201 */ u8 pad_0x201;
};
#pragma pack(pop)
ASSERT_SIZE(SvTimeCapsuleList, 0x202);

// The sick villager of the town (names are ours; the talk flow NNPC_Q11_Sick, the sounds SE_IND_SICK_*). Each day change
// (UpdateSicknessDay) a villager may get sick (RollSickness): the chance in percent grows with the days, a sick villager
// gets well after three days or earlier with medicine (one day per day with medicine), then the players who gave
// medicine get a letter with a present (SendThanks).
//
// Bug of the game: UpdateSicknessDay looks the sick villager up in the list of villagers whose birthday is today
// (FindBirthdayVillager, empty places are -1). With nobody sick the index is -1 too, so the record is reset (chance 0, the
// time = now) on almost every day change, and RollSickness then counts 0 days since that time: nobody gets sick, except
// on a day on which two villagers have their birthday.
struct SvNpcSickness {
    enum State : u8 {
        STATE_SICK = 0,
        // well again; the thanks are sent on the next day change
        STATE_WELL = 1,
        STATE_NONE = 2,
    };

    SvNpcSickness(); // 0x005BD5EC
    // cleared: nobody sick, no time, the chance -4 (the start)
    void Clear(); // 0x0030C48C
    // cleared after a sickness or a cancel: the time = now, the chance 0
    void Reset(const nn::fnd::DateTimeParameters* now); // 0x0030A3E4
    // (called by ModuleIndoor) the day of the last medicine = today
    void SetMedicineDate(); // 0x005BD354
    // (called by ModuleIndoor) the player gave medicine for the current day
    void AddMedicineGiver(const SvPlayerId* player); // 0x005BD3AC
    // (a player leaves the town) the player is removed from both lists
    void RemoveMedicineGiver(const SvPersonalId* player); // 0x005BD3D0
    void RemoveVisitor(const SvPersonalId* player); // 0x005BD46C
    // the present of the villager was given to the player
    void SetRewarded(const SvPersonalId* player); // 0x005BD414
    // the player talked with the sick villager (newest first)
    void AddVisitor(const SvPersonalId* player); // 0x0027A930
    // the villager gets sick
    void Start(s32 villager); // 0x005BD4E8
    // the chance grows by days (at least -4, at most 40; 60 in March, June, September and November)
    void AddChance(s32 days, u32 month); // 0x005BD578
    // a day of the sickness passed; after three the villager gets well even without medicine
    void CountSickDay(); // 0x005BD5C0
    // each player who gave medicine and got no present gets a letter with a present (more days with medicine: a better one)
    void SendThanks(); // 0x005BD00C

    // (copies in the collection area) the player gave medicine and got no present / the giver of a day / another giver (at
    // random) / there is another giver / the player visited / the present for the player
    bool IsUnrewardedGiver(const SvPersonalId* player) const; // 0x00757D4C
    const SvPlayerId* GetMedicineGiver(u32 day) const; // 0x00757DB0
    const SvPlayerId* PickOtherGiver(const SvPersonalId* player) const; // 0x00757DD0
    bool HasOtherGiver(const SvPersonalId* player) const; // 0x00757E54
    bool IsVisitor(const SvPersonalId* player) const; // 0x00757EB8
    SvFgName GetReward(const SvPersonalId* player, const SvNpcHomeHistory* history) const; // 0x00757F08

    State GetState() const { return static_cast<State>(state & 0xF); }
    bool IsRewarded(u32 day) const { return (state >> (day + 4)) & 1; }

    /* 0x0000 */ SvTime time; // the start or the last reset
    /* 0x0008 */ SvPlayerId medicineGivers[3]; // by the days left
    /* 0x004A */ SvPlayerId visitors[4];
    /* 0x00A2 */ SvDate medicineDate;
    /* 0x00A6 */ s8 villager; // -1: none
    /* 0x00A7 */ u8 isWellAnyway; // three days passed
    /* 0x00A8 */ s8 chance; // in percent
    /* 0x00A9 */ u8 sickDays;
    /* 0x00AA */ u8 state; // State in the low 4 bits; bit 4 + i: the giver i got the present
    /* 0x00AB */ u8 daysLeft; // index of medicineGivers
};
ASSERT_SIZE(SvNpcSickness, 0xAC);

struct SvNpcDataUnk173A4 {
    SvNpcDataUnk173A4(); // 0x00311418

    // the record is cleared (the bytes 33, 0xFF, 9 like the constructor; the villager -1, unk_0x22..unk_0x24 0)
    void ClearNpcDataUnk173A4(); // 0x0030B8DC
    // a test of the appointment data (Func761A88)
    bool Func3097CC() const; // 0x003097CC
    bool Func309DDC(); // 0x00309DDC
    // the day change of the record of a villager: it is cleared (Func5BE0E4) without a kind, with state 3, the bit 0 of
    // unk_0x24, when its day is not today or its villager has a birthday (or with the flag, when Func75863C of today with 15
    // holds); otherwise the kinds 14/15 (state below 2) and 16/17 (state below 3) call Func30B944(data, 0), and state 1 too
    void Func30AAE4(bool flag); // 0x0030AAE4
    // (no caller in code.bin) with the kind 14 (unk_0x9 below 2) or 16 (unk_0x9 below 3) of unk_0x16: Func30B944(data, 0)
    // if Func75863C of today is true, else the bit 2 of unk_0x24 is set
    void Func30B3B4(); // 0x0030B3B4
    // (no caller in code.bin) with the kind 16 of unk_0x16 (unk_0x9 below 3) the bit 2 of unk_0x24 is cleared
    void Func30B4E8(); // 0x0030B4E8
    void Func30B944(s32 value); // 0x0030B944
    // (called by ModuleIndoor) the appointment gets the time now (unk_0x22 the hour, unk_0x23 the minute)
    void Func5BDF3C(); // 0x005BDF3C
    // (NNPC_Q08/Q09_Req, BranchQ08Q09Req: the appointment with the villager at hour:minute; topic = NpcNmlRecord::unk_0x24,
    // data = SvNpcData::unk_0x173A4 for the topic 14, otherwise unk_0x173CA; name after the address)
    void Func5BDF5C(u8 topic, const SvPersonalId* player, s32 villagerIndex, u8 hour, u8 minute, const nn::fnd::DateTimeParameters* now); // 0x005BDF5C
    void Func5BE0E4(); // 0x005BE0E4
    // (called by ModuleIndoor/ModuleOutdoor) a bit of unk_0x24 is set
    void Func5BE20C(u32 bit); // 0x005BE20C
    bool Func75863C(const nn::fnd::DateTimeParameters* date, u32 value); // 0x0075863C
    // the bit of unk_0x24 (false for a bit from 8 on)
    bool IsNpcDataUnk173A4Bit(u32 bit) const; // 0x0030B92C

    /* 0x0000 */ SvPlayerId unk_0x0;
    /* 0x0016 */ SvNpcDataUnk1764E unk_0x16; // (villager 0xFF after the constructor)
    /* 0x0022 */ u8 unk_0x22;
    /* 0x0023 */ u8 unk_0x23;
    /* 0x0024 */ u8 unk_0x24;
    /* 0x0025 */ u8 unk_0x25;
};
ASSERT_SIZE(SvNpcDataUnk173A4, 0x26);

// cleared by 0x0030B260
struct SvNpcDataUnk173F0 {
    SvNpcDataUnk173F0(); // 0x005BC85C

    // the record is cleared (the bytes 33, 0xFF, 9 like the constructor; unk_0x56 0xFF, unk_0x59 0)
    void ClearNpcDataUnk173F0(); // 0x0030B260
    // (game code, not decompiled yet) the signed byte unk_0x56[index] (-1 for an index from 3 on)
    s8 Func318A94(u32 index) const; // 0x00318A94
    // (called by ModuleOutdoor; the talk flow "Q10") a letter of the villager of the record (fromRecord: the first villager
    // unk_0x56[0], else the villager filledWithFF.villagerIds[4] of the player) with kind 4 is sent to the player; not sent: the
    // villager keeps it for the player (true: sent)
    bool Func5BC520(bool fromRecord, SvPlayer* player); // 0x005BC520
    // (called by ModuleOutdoor) the record is started for three villagers and a player: unk_0x46 gets the time now (state
    // bytes 18, 0, 9), unk_0x56 the indices of the villagers, unk_0x5A[0] 10 or 15 at random
    void Func5BC708(AcNpcNml* a, AcNpcNml* b, AcNpcNml* c, const SvPlayerId* player); // 0x005BC708
    // (ARM; through the veneers 0x00307140.., names after the address) the day changes of the records of the villagers and of
    // the players (days: the days since the last day change)
    void Func5BC7D4(s32 days); // 0x005BC7D4
    // (called by ModuleOutdoor) one of the three bytes unk_0x56 is set (index below 3)
    void Func5BC830(u32 index, u8 value); // 0x005BC830
    // one of the three bits of unk_0x5A[1] is set (index below 3)
    void Func5BC840(u32 index); // 0x005BC840
    // the record is cleared (ClearNpcDataUnk173F0) with unk_0x59 0xFE and unk_0x46.unk_0x9 5 (like the constructor 0x005BC85C)
    void ResetNpcDataUnk173F0(); // 0x0030C538

    /* 0x0000 */ SvPlayerId unk_0x0;
    /* 0x0016 */ SvNpcRef unk_0x16;
    /* 0x0046 */ SvNpcDataUnk1764E unk_0x46; // unk_0x9 is 5 after the constructor
    /* 0x0052 */ SvFgName unk_0x52;
    /* 0x0056 */ u8 unk_0x56[3];
    /* 0x0059 */ u8 unk_0x59; // 0xFE
    /* 0x005A */ u8 unk_0x5A[2];
};
ASSERT_SIZE(SvNpcDataUnk173F0, 0x5C);

// A villager with 16 homes (like SvNpc::home) and a player (two of them in SvNpcData; the first villager id selects the
// music of the pavilion, see dStageOpusPavilion.cpp)
struct SvNpcDataUnk1767A {
    // a SvNpcDataUnk1767A is cleared: the villager (Func30836C), the 16 records (ClearNpcHomeHistory) and the player
    void ClearNpcDataUnk1767A(); // 0x0030816C (Thumb)
    // (no referrer; reached only through the island 0x0030698C, which nothing calls) &unk_0xF50 (the type is a guess: the
    // only Sv structure with a field at 0xF50)
    u8* Func5B7B28(); // 0x005B7B28

    /* 0x0000 */ SvNpcRef unk_0x0;
    /* 0x0030 */ SvNpcHomeHistory unk_0x30[0x10];
    /* 0x0F50 */ u8 unk_0xF50[0x16];
    /* 0x0F66 */ SvPlayerId unk_0xF66;
};
ASSERT_SIZE(SvNpcDataUnk1767A, 0xF7C);

struct SvNpcDataUnk19574 {
    // (Thumb) only the date is built (the original builds the lists with __aeabi_vec_ctor)
    DECOMP_NOINLINE SvNpcDataUnk19574(); // 0x001141E8 (Thumb)

    /* 0x0000 */ u32 unk_0x0[2]; // (cleared as two words: ClearNpcDataUnk19574List)
    /* 0x0008 */ SvDate unk_0x8;
};
ASSERT_SIZE(SvNpcDataUnk19574, 0xC);

// (name is ours) the villagers of the town and the data around them: SvNpcData 0x0004..0x1976C. The original has a
// type for this part (its constructor 0x00111D5C builds it as one part, and the game functions get its address,
// &npcs[0]); the functions on all villagers are its methods
struct SvVillagers {
    static SvVillagers* FromNpcs(SvNpc* npcs)
    {
        return reinterpret_cast<SvVillagers*>(npcs);
    }
    static const SvVillagers* FromNpcs(const SvNpc* npcs)
    {
        return reinterpret_cast<const SvVillagers*>(npcs);
    }

    // villagers move in: the ids of the villagers that moved here from another town (SvGetMovePlayerPlsNpcInfo) are marked
    // as used, then five times a random new villager (PickNewVillager, not used yet, with bit 2 of VillagerEntry::unk1F) of
    // a personality with the fewest villagers (not 3 and 7) takes the first free slot (or one with unk_0x2508 6) of town;
    // called by 0x0051D3F4 with the town id of the town data after ClearVillagers
    void AddNewVillagers(const SvTownId* town); // 0x00111624 (Thumb)
    // (Thumb) the villagers and the data after them are cleared (ClearVillager for the ten, the sickness, the records of
    // unk_0x173A4.., the two bit sets of the villager ids, the indices unk_0x19765.. -1, the years 2011)
    void ClearVillagers(); // 0x00310A88 (Thumb)
    // (Thumb) the villager of the ten whose villager id is the id (Func302050 must hold); NULL if there is none
    SvNpc* FindNpcByVillagerId(u32 villagerId); // 0x00308C88 (Thumb)
    // on a day without an event, when nobody has the record unk_0x1764E yet (unk_0x1764E.villager is -1): the chance in percent grows
    // with the days since its time ((days - 2) * 5, at most 50; with unk_0x9 2: (days - 7) * 20), then a random villager of the
    // set gets it (Func5BCAE0) and is removed from the set; nothing without a free unit in the town (the lost item is placed
    // on the field)
    void Func10CBD0(BitSet32* villagers, bool hasFreeUnit); // 0x0010CBD0 (Thumb)
    void Func10CCA8(); // 0x0010CCA8 (Thumb)
    s32 Func10D754(s32 days); // 0x0010D754 (Thumb)
    // (Func10CCA8 is declared in Sv/dSvProcExtern.h)
    // (the functions of the table 0x0095D264 g_NpcDayStateFuncs are members of SvNpc, see Sv/dSvNpc.h)
    // clears the values Func10E22C sets
    void Func10DB28(); // 0x0010DB28 (Thumb)
    void Func10DB4C(u32 saveNo); // 0x0010DB4C (Thumb)
    // (SvNpc::Func10DEE4 0x0010DEE4: the villager states 14/15 are given to a random villager when the record unk_0x173A4
    // is not set and no event is active; called through g_NpcDayStateFuncs)
    // the record unk_0x173F0 is cleared unless it is set, its player is one of the town and unk_0x9 is 4 with an item
    // (IslandMgr, on the departure to the island)
    void Func10DEA0(); // 0x0010DEA0 (Thumb)
    void Func10DF18(u32 saveNo); // 0x0010DF18 (Thumb)
    void Func10E20C(); // 0x0010E20C (Thumb)
    void Func10E22C(); // 0x0010E22C (Thumb)
    SvNpcDataUnk173A4* Func10E310(AcNpcNml* npc); // 0x0010E310 (Thumb; a copy of Func119010)
    // a villager with a time capsule of the player is chosen (SvNpcData::unk_0x1744C.unk_0x200)
    // (nothing without a free unit in the town)
    void Func10E694(BitSet32* villagers, bool hasFreeUnit); // 0x0010E694 (Thumb)
    void Func10E770(); // 0x0010E770 (Thumb)
    void Func10E7A8(); // 0x0010E7A8 (Thumb)
    void Func10EA0C(s32 days, bool isWhilePlaying); // 0x0010EA0C (Thumb; rebuilds g_BirthdayVillagers)
    // sets SvNpcData::unk_0x19765 if it is not set (< 0): -1 without a valid villager unk_0x19766, else (10 with Func30AA74,
    // else 7) - unk_0x19764 (npcs: SvNpcData::npcs)
    void Func10EEE8(); // 0x0010EEE8 (Thumb)
    void Func10F0AC(s32 days, bool isWhilePlaying); // 0x0010F0AC (Thumb)
    void Func10F11C(); // 0x0010F11C (Thumb)
    // unk_0x19764 counts the days (up to 127), unk_0x19765 counts down (called by 0x005B7F24)
    void Func10F134(u32 days); // 0x0010F134 (Thumb)
    // the index of a villager for the player (10 or more: none)
    u32 Func10F1E4(SvPlayer* player); // 0x0010F1E4 (Thumb)
    void Func10F3CC(s8 index); // 0x0010F3CC (Thumb)
    void Func10F458(); // 0x0010F458 (Thumb)
    void Func10F568(); // 0x0010F568 (Thumb)
    // once a year (the year in SvPlayer::unk_0x8F2A differs; between 6:00 and 23:59, with the player flag unk_0x12_1 and a
    // house that is not the tent) the three villagers with the highest value unk_0xB9_1 in the record of the current player
    // are marked: the NpcNml record flag 5 for the first (not a villager with a birthday today), 6 for the other two (with
    // fewer than three villagers nothing is marked, without a record of one of them the flags are cleared again)
    // (MarkTopVillagersOfYear, declared in Sv/dSvNpcDay.h; called on the birthday of the player)
    // a random villager (not the ones of SvNpcData::unk_0x19767[1] / unk_0x19769, not moved out and not boxed, not
    // Func30E3E0, no bit of Func30E90C(2, 0, 0, 1), no birthday in the week up to today + 7 days; preferably one whose
    // unk_0x2508 is not 4 or 5; -1: none) is passed to Func10F3CC
    void Func110448(); // 0x00110448 (Thumb)
    // the record (Func2FE4A0) of the villager SvNpcData::unk_0x1744C.unk_0x200 gets the topic 3; without an event (Func308E74) and
    // with friends (FriendList::m_FriendNum), when the current player's unk_0x8E08 is not set and one player has the flag
    // unk_0xC_6 and one unk_0xC_7: with 20 % a random villager of the set gets the state 20; without an event (also
    // Func30BA74) and with unk_0x173F0.unk_0x46 not set: with 25 % the state 18 (AssignRandomVillagerState)
    void Func110580(BitSet32* villagers); // 0x00110580 (Thumb)
    // (Thumb, in another part) called by UpdateVillagersAtHome without an event
    void Func110A7C(); // 0x00110A7C (Thumb)
    // (Thumb) clears a bit of the records of the villagers
    void Func110DD4(); // 0x00110DD4
    // (Thumb, in another part) the candidates and the chosen ones of the villagers who stay at home (left: the number still to
    // pick)
    void Func110E38(BitSet32* candidates, BitSet32* chosen, s32* left); // 0x00110E38 (Thumb)
    void Func111064(); // 0x00111064 (Thumb)
    // (Thumb, in another part) a villager (index into npcs) offers an item for Re-Tail; false: none
    bool Func111114(s32* villager, SvFgName* item); // 0x00111114
    // (Thumb, in another part) with the mask of the villagers of Func10EA0C
    void Func1119C0(SvPlayer* player, u32 villagers); // 0x001119C0 (Thumb)
    // (Thumb) the index of the villager of a reference in npcs (-1: none)
    s32 Func118CB4(const SvNpcRef* npc); // 0x00118CB4
    // (Thumb) the first villager whose record has the bit 4 of unk_0x44 (-1: none; npcs is not read)
    s32 Func119244(); // 0x00119244 (Thumb)
    // (Thumb; meaning unknown) a test of the villagers (with SvNpcData::unk_0x1767A: the camper's tent stays)
    bool Func11926C(); // 0x0011926C (Thumb)
    // the day state mask and the villager ids of g_Unknown95D250 are reset from the villagers (0x00119298 is its ARM veneer)
    void Func1192A0(); // 0x001192A0 (Thumb)
    // (Thumb) the number of something of the villagers (shown in "_FreeD_Moving")
    s32 Func119320(); // 0x00119320
    // (used by BsNpcMgr::Func69ED50; meanings unknown)
    // the first villager whose record has the bit 3 of unk_0x44 (-1: none; npcs is not read)
    s32 Func119378(); // 0x00119378 (Thumb)
    // UpdateInitialize
    // (Thumb) the items of the rooms of all villagers are set again (Func1199C4 with the layout of each room)
    void Func1193A0(); // 0x001193A0
    // (Thumb; the day change code 0x103A18..0x11AC64, not decompiled yet) the index of the villager id in the town (10: none)
    u32 Func1193E8(u16 villagerId) const; // 0x001193E8 (Thumb)
    bool Func119474(s32 value); // 0x00119474 (Thumb)
    s32 Func1194F8(u32 index); // 0x001194F8 (Thumb)
    // the villager of the town with that value (NULL: none; Thumb)
    SvNpc* Func305AC0(s32 value); // 0x00305AC0
    // with a birthday villager: the bits 8, 9 and 10 of the records of the villagers on the field are cleared, then
    // Func30BF78/Func30C174 run with all ten villagers
    void Func309100(); // 0x00309100 (Thumb)
    // (Thumb; no caller in code.bin) the kind (unk_0x8 of unk_0x16) of unk_0x173CA with Func318A5C 8 or of unk_0x173A4 with
    // Func318A5C 7 if it is valid, not Func3097CC and its villager (unk_0x16.villager) is the villager; 33 for none
    u8 Func30B848(const SvNpcRef* npc) const; // 0x0030B848 (Thumb)
    // (Thumb; no caller in code.bin) the first index 0..2 of unk_0x56 of unk_0x173F0 whose villager is the villager (with the
    // kind 18 of unk_0x46); 3 for none
    u8 Func30B9F4(const SvNpcRef* npc) const; // 0x0030B9F4 (Thumb)
    // (0x00308870: BitSet32::Clear, Sv/dSvInsectConventionExtern.h)
    // (outside this list, not written) two functions of the day change with the villagers, the bit set of the villagers and -1
    void Func30BF78(BitSet32* villagers, s32 value); // 0x0030BF78 (Thumb)
    void Func30C174(BitSet32* villagers, s32 value); // 0x0030C174 (Thumb)
    // (Thumb) the bit of the villager id is set in both bit sets SvNpcData::unk_0x19700 / unk_0x19732
    void Func30C3A0(u32 id); // 0x0030C3A0 (Thumb)
    void Func30C97C(u32 a, u32 b); // 0x0030C97C (Thumb)
    Bits64 Func30E90C(SvNpc* npc, u32 a, u32 b, u32 c, u32 d); // 0x0030E90C (Thumb)
    // (Thumb, in another part) a thing of the villager is cancelled (kind 0, 1, 3, 4 or 11)
    void Func30ECEC(s32 index, u32 kind); // 0x0030ECEC (Thumb)
    // (Thumb) the villagers that may move or get a state of the day (see the definition)
    BitSet32 Func310334(); // 0x00310334 (Thumb)
    // (Thumb) while the set has villagers, the seven functions of g_NpcDayStateFuncs are called once each in a random order
    void Func3104EC(BitSet32* villagers); // 0x003104EC (Thumb)
    // (Thumb, src/Other/dHelpers31Thumb.cpp) the villager leaves the town: the players give up its kept letters (when
    // npcs[index] is a valid villager), SendMoveOutLetters, the town history, ClearNpcStatusUnk2_0, four flags of its records,
    // PushMovedOutVillager, ClearVillager, its house (structure index + 8), unk_0x19764 = 0 unless flag, its Re-Tail items
    void Func3110F4(s32 index, SvNpc* npc, bool flag); // 0x003110F4 (Thumb)
    void Func5B7CA4(s32 days); // 0x005B7CA4
    // (ARM, in another part; through the veneer 0x003089E4) SvNpcData::unk_0x196F6[player] becomes the year
    void Func5B7F10(u32 player, u16 year); // 0x005B7F10
    // (ARM; the moved-in villagers, Func10F134 and more with days at least 1) / (ARM) / (ARM, the time capsules)
    bool Func5B7F24(s32 days); // 0x005B7F24
    // (Thumb, src/Sv/dSvNpcGiftsThumb.cpp; name is ours) another villager can come to the town: unk_0x196F4 is 0xFFFF and fewer
    // than ten of the villagers, unk_0x1767A (with unk_0x172F4_4), the kept villager unk_0x1976C[2] (with Func3111FC) and
    // unk_0x185F6 are set
    bool HasRoomForVillager(); // 0x00118BDC (Thumb)
    // (Thumb, in another part) on the birthday of the player, once a year: the three villagers the current player gets
    // along best with are marked (see Sv/dSvNpcMove.h)
    void MarkTopVillagersOfYear(); // 0x00110218 (Thumb)
    // (Thumb) two villagers are picked from the set (and removed) and become each other's partner (unk_0x2515, with isSecond
    // unk_0x2516)
    void PairRandomVillagers(BitSet32* set, bool isSecond); // 0x0030E404 (Thumb)
    void PushMovedOutVillager(u16 villagerId); // 0x0010D68C (Thumb)
    // the villager of SvNpcData::unk_0x19767[0] (then -1) and the first one that is boxed and has not moved (or Func3111FC)
    // are removed from the town (Func3110F4; with the move state 0 first kept in GetNpcData()->unk_0x1976C by Func310C48);
    // the second one only when unk_0x19764 is 1 or more (a move state sets it to 1); true: one was removed
    bool RemoveMovingOutVillager(); // 0x001118A0 (Thumb)
    // the ten fields of the bits at 0x1E of the records of the villagers on the field are cleared (after days also the bits of
    // Func51E8B8); with Func51D728 the bit 18 is set (npcs is not used)
    void ResetNpcNmlRecordBits(s32 days); // 0x0010D8CC (Thumb)
    // (Thumb, src/Sv/dSvNpcDayThumb.cpp) called by Func3110F4 with the villagers and the leaving villager / its id: the
    // players with a record at the villager get its letter NPC_LETTER_MOVE (npcs is not used) / the id goes to the front of
    // SvNpcData::unk_0x1765A, the list of the villagers that left (newest first)
    void SendMoveOutLetters(SvNpc* npc); // 0x0010EDD0 (Thumb)
    // the birthday letters of the villagers (isClearSent: first the flag unk_0x7_3 of all records is cleared): for each player
    // whose birthday is today (IsPlayerBirthday) and who got none this year (SvNpcData::unk_0x196F6), the (up to) two villagers
    // with the highest value unk_0x3_1 in the record of the player (a band of Func1141BC up to 2; the record of the current
    // player with unk_0x6_7, without unk_0x5_2 / unk_0x8_1 / unk_0x8_2, a band up to 3, from 6:00; not a villager with a
    // birthday today, not boxed, not sick, without the NpcNml record bits 5/6) write "Mail_<personality>_Bday" (label 1..3)
    // with a paper of Func30DE0C and the present PickVillagerGift(1); a sent letter sets unk_0x7_3 of the record and the year
    void SendNpcBirthdayLetters(bool isClearSent); // 0x00110668 (Thumb)
    // each player of the town (finishedFirstDay, unk_0x8F28 set) whose record at a villager has unk_0x6_7 gets the letter
    // "Mail_<personality>_Npcbday" of the villager in the week before its birthday (once a birthday year: SvNpc::birthdayLetterYears
    // of the player and the record flag unk_0x5_1); not the villagers unk_0x19766 / unk_0x19767[0], not moving or boxed
    void SendVillagerBirthdayLetters(); // 0x0010FF58 (Thumb)
    // (hidden start, no caller in code.bin) a villager starts to move out (isToAnotherTown: it moves to another town, the bit
    // 5 of SvNpcData+0x172F4 and Func5B8C58): boxed, unk_0x19767[0] = index, its NpcNml record and the birthday marks
    // (record bits 9/10, the birthday list) are cleared, and the things of the bit set of Func30E90C(2) that belong to it
    // (requests of players, the data unk_0x1764E/0x173A4/0x173CA/0x173F0, the sickness) are cancelled
    void StartVillagerMoveOut(s32 index, bool isToAnotherTown); // 0x0010F678 (Thumb)
    // the villagers that moved in are boxed and enter the town history (days: at least 1)
    void UpdateMovedInVillagers(s32 days); // 0x0010DF60 (Thumb)
    // with 10 % (current player with finishedFirstDay and without unk_0x8F77.unk_0x1_0, no active event, not the events 36 and
    // 35 (unless Func30FCCC >= 10)): of the villagers with a partner (unk_0x2515; not boxed or moved, not sick, not asleep, no
    // bit of Func30E90C(0, 1, 0, 0), NpcNmlRecord::unk_0x44 0) a random villager and its partner both in the set get
    // unk_0x250F 2 and 3 and the NpcNml record flags 4 and 3
    // (declared in Sv/dSvNpcDay.h as Func110A7C)
    // the day states of the villagers (not with the events 2 / 36): the topics are cleared, SvNpcData::unk_0x1744C.unk_0x200 becomes
    // -1, the candidates of Func310334; with days the sickness is rolled and Func10E694 / Func10CBD0 get whether the town has a
    // free unit (16..95 x 16..79: empty, not HasPart95E93E / IsAttribute02_03_04_A2_A5_F8); then Func110580, Func3104EC and
    // the date is kept (Func31055C)
    void UpdateNpcDailyStates(s32 days); // 0x00110CFC (Thumb)
    // the place of each villager of the day (SvNpc::unk_0x250F: 0, 2 at home, 3, 5 Re-Tail, 6 the cafe, 23 asleep, 24 none, or a
    // state of Func30A270): the fixed cases first (records, birthdays, asleep, moving), then a random kind of 0..4
    void UpdateVillagerDayStates(); // 0x0010CCB8 (Thumb)
    // the item the villager carries for the day (0: nothing to do, 1: already carried, 2: changed)
    u32 UpdateVillagerHeldItem(s32 index); // 0x0010E388 (Thumb)
    // the day change of the records of the villagers (the sickness, unk_0x173CA, unk_0x173A4, unk_0x173F0, unk_0x1764E) and of
    // the records of the valid players (unk_0x8D4C .. unk_0x8E08)
    void UpdateVillagerRecordsDay(s32 days); // 0x0010D980 (Thumb)
    // the villagers who stay at home today (SvNpc::unk_0x250E 0): with isNewDay the bits unk_0x44 of their records are cleared;
    // half of the villagers (rounded up) are picked, the ones of Func110E38 first; then the bits unk_0x44 of their records are
    // set (1 on an event of Func308E74 0/5/8/12, 4 for the villager of unk_0x173CA (then unk_0x250F 2 with Func309DDC), 2 for
    // the one of unk_0x173A4) and Func10F458, Func110A7C (not on such an event), Func309100 and Func10F568 run
    void UpdateVillagersAtHome(bool isNewDay); // 0x0010DBA0 (Thumb)
    // the daily places of the villagers (unk_0x250F): who is not busy stays in the town, at most three free ones go out
    void UpdateVillagersStayAtHome(); // 0x0010DFE0 (Thumb)

    /* 0x00000 */ SvNpc npcs[0xA];
    // (UpdatePublicWorks: with unk_0x172F0_0 == 2 the camper's tent stays; unk_0x172F0_2 becomes 1 from 0 when the
    // campsite is built)
    /* 0x172F0 */ u32 unk_0x172F0_0 : 2;
    /* 0x172F0 */ u32 unk_0x172F0_2 : 2;
    // (set by Func10F11C; with a camper Func11926C tests it)
    /* 0x172F0 */ u32 unk_0x172F0_4 : 1;
    // the villager who moves out (unk_0x19763[0]) moves to another town (StartVillagerMoveOut)
    /* 0x172F0 */ u32 isMovingToAnotherTown : 1;
    /* 0x172F0 */ u32 unk_0x172F0_6 : 26;
    /* 0x172F4 */ SvNpcSickness sickness;
    /* 0x173A0 */ SvNpcDataUnk173A4 unk_0x173A0;
    /* 0x173C6 */ SvNpcDataUnk173A4 unk_0x173C6;
    /* 0x173EC */ SvNpcDataUnk173F0 unk_0x173EC;
    /* 0x17448 */ SvTimeCapsuleList unk_0x17448;
    // (the lost item of a villager: the items of kind KIND_LOST_QUEST, see src/Sv/dSvNpcRequests.cpp)
    /* 0x1764A */ SvNpcDataUnk1764E unk_0x1764A;
    /* 0x17656 */ u16 unk_0x17656[16]; // villager ids (0xFFFF: none)
    /* 0x17676 */ SvNpcDataUnk1767A unk_0x17676; // (the research named its SvNpcRef parts townId1/townId2: campsite?)
    /* 0x185F2 */ SvNpcDataUnk1767A unk_0x185F2;
    /* 0x1956E */ u8 unk_0x1956E[2];
    /* 0x19570 */ SvNpcDataUnk19574 unk_0x19570[0x10];
    /* 0x19630 */ SvNpcDataUnk19574 unk_0x19630[0x10];
    /* 0x196F0 */ u16 unk_0x196F0; // 0xFFFF after ClearVillagers
    /* 0x196F2 */ u16 unk_0x196F2[4]; // a year each, 2011 after the constructor (an element type with the
                                     // constructor 0x006137E4, like SvPlayer::unk_0x8F2A)
    /* 0x196FA */ u16 unk_0x196FA; // an item (SvFgName::Name; NAME_EMPTY: none), with the villager unk_0x19767
    // two bit sets of the villager ids (one bit for each of the 399 ids; Func1138BC, PickNewVillager)
    /* 0x196FC */ u8 unk_0x196FC[50];
    /* 0x1972E */ u8 unk_0x1972E[50];
    /* 0x19760 */ s8 unk_0x19760; // a counter of days of the move-out (0 after AcNpcNml::TalkRcpt::Func64660C)
    /* 0x19761 */ u8 unk_0x19761;
    /* 0x19762 */ s8 unk_0x19762; // a villager index (-1 after AcNpcNml::TalkRcpt::Func64660C)
    /* 0x19763 */ s8 unk_0x19763[2]; // villager indices ([0]: the villager who moves out)
    /* 0x19765 */ u8 unk_0x19765; // (an index of a villager in the town: AcNpcNml::TalkRcpt::Func64660C)
    /* 0x19766 */ s8 unk_0x19766; // the days without a camper (0..5; Func5B7CA4)
    /* 0x19767 */ s8 unk_0x19767; // a villager index (-1: none), with the item unk_0x196FA
};
ASSERT_SIZE(SvVillagers, 0x19768);

struct SvNpcData {
    // (the constructor of the save data builds it; src/Sv/dSvNpcMoveThumb.cpp)
    SvNpcData(); // 0x00112598 (Thumb)

    // the checksum of the data behind it (names are ours; isLogged: passed, not used)
    DECOMP_NOINLINE void UpdateChecksum(); // 0x00119870 (Thumb)
    DECOMP_NOINLINE bool IsChecksumValid(bool isLogged); // 0x0011988C (Thumb)
    void Func112550(); // 0x00112550 (Thumb)

    /* 0x0000 */ u32 checksum; // Checksum of the 0x22BC8 of this data
    /* 0x0004 */ SvVillagers villagers;
    /* 0x1976C */ SvNpc unk_0x1976C[4];
    /* 0x22BCC */ u8 unk_0x22BCC[0x14];
};
ASSERT_SIZE(SvNpcData, 0x22BE0);
ASSERT_OFFSET(SvVillagers, unk_0x17448, 0x17448);
ASSERT_OFFSET(SvVillagers, unk_0x1764A, 0x1764A);
ASSERT_OFFSET(SvVillagers, unk_0x17656, 0x17656);
ASSERT_OFFSET(SvVillagers, unk_0x17676, 0x17676);
ASSERT_OFFSET(SvVillagers, unk_0x196F0, 0x196F0);
ASSERT_OFFSET(SvVillagers, unk_0x196FC, 0x196FC);
ASSERT_OFFSET(SvVillagers, unk_0x19760, 0x19760);
ASSERT_OFFSET(SvVillagers, unk_0x19767, 0x19767);
ASSERT_OFFSET(SvNpc, birthdayLetterYears, 0x2492);
ASSERT_OFFSET(SvNpcHomeHistory, playerLetters, 0xA6);
ASSERT_OFFSET(SvNpcDataUnk173A4, unk_0x22, 0x22);
ASSERT_OFFSET(SvNpcDataUnk173F0, unk_0x52, 0x52);

// (Thumb; name is ours) the index of the villager in the villagers (villager id and both towns; -1: not found or not a
// valid villager)
s32 FindVillagerIndex(const SvNpcRef* npc, const SvNpc* npcs, u32 num); // 0x003088F4

