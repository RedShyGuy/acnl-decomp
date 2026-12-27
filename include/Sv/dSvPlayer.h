#pragma once

// One player of the town (4 per save).
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include <string.h>

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPlayerInventory.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayerFlags.h"
#include "Sv/dSvPlayerActivity.h"

struct SvEmoticons {
    // (copy for the game; name is ours) the player has an emotion
    bool HasAny() const // 0x00717478
    {
        for (u32 i = 0; i < 0x28; i++) {
            if (emoticons[i] != 0) {
                return true;
            }
        }
        return false;
    }
    // (copies for the game; names are ours) the slot holds a reaction
    bool IsSet(u32 slot) const // 0x0071742C
    {
        return emoticons[slot] != 0;
    }
    // the index of the name of a reaction id (STR_Emoticon: id - 1) when it is one of the 40 reactions, else -1
    s32 GetNameIndex(u8 id) const // 0x00717354
    {
        for (s32 i = 0; i < 0x28; i++) {
            if (s_ReactionIds[i] == id) {
                return id - 1;
            }
        }
        return -1;
    }
    // two slots trade their reactions (the reaction menu; name is ours)
    void Swap(u32 a, u32 b); // 0x0024E35C
    // (copies in the collection area; names are ours) the id (below 47) is one of the 40 reactions / the place of the
    // reaction in slot among the 40 reactions (-1: none) / all 40 reactions are in the slots (initiative JokesOnYou)
    bool IsReaction(u8 id) const; // 0x00717398
    s32 GetListIndex(u32 slot) const; // 0x007173E4
    bool HasAllReactions() const; // 0x007172B4

    // the ids of the 40 reactions (name is ours)
    static const u8 s_ReactionIds[0x28];

    /* 0x0000 */ u8 emoticons[0x28];
};
ASSERT_SIZE(SvEmoticons, 0x28);

struct SvMannequin {
    // (the constructor of the save data builds it) all parts are empty
    SvMannequin(); // 0x001DFA80
    // (name is ours) all six parts become empty (the Thumb code of Gracie's shop 0x1088D4/0x108ACC calls it for
    // gracieMannequins)
    void Clear(); // 0x00302F04
    // (game code) the item of the part if it fits there (else SvFgName::s_Empty; names are ours)
    const SvFgName* GetTops() const; // 0x0030313C
    const SvFgName* GetBottom() const; // 0x00303160
    const SvFgName* GetAccessory() const; // 0x003031F4
    const SvFgName* GetHat() const; // 0x00303218
    const SvFgName* GetShoes() const; // 0x0070FB60 (a copy in the shared code)
    const SvFgName* GetSocks() const; // 0x0070FB84 (a copy in the shared code)

    /* 0x0000 */ SvFgName hat; // Item ID < 0xXXXX
    /* 0x0004 */ SvFgName accessory; // Item ID < 0xXXXX
    /* 0x0008 */ SvFgName topWear; // Item ID < 0xXXXX
    /* 0x000C */ SvFgName bottomWear; // Item ID < 0xXXXX
    /* 0x0010 */ SvFgName socks; // Item ID < 0xXXXX
    /* 0x0014 */ SvFgName shoes; // Item ID < 0xXXXX
};
ASSERT_SIZE(SvMannequin, 0x18);

// the four mannequins of a player and the flags of the letters with mannequins from the museum (names are ours). The
// game passes the address of the four mannequins and reaches the flags behind them (SendMannequinLetters 0x002A783C);
// the methods below work on the same block.
struct SvPlayerMannequins {
    // (names are ours; in src/Other/dDayHelpers.cpp) the mannequin of the index (an index out of range gives the first:
    // the checked array access of ARMCC)
    SvMannequin* Get(u32 index); // 0x002A775C
    // (called by the player code 0x0020C8AC..) a loop over the four mannequins with an empty body
    void Func2A776C(); // 0x002A776C
    // (called by the player code 0x0020C8AC..) all parts of the four mannequins are empty and the letter flags cleared
    void Clear(); // 0x002A7780

    /* 0x0000 */ SvMannequin items[4];
    /* 0x0060 */ u8 letterFlags; // bit i: send the letter with mannequin i of the table 0x0095D024 (SendMannequinLetters)
    /* 0x0061 */ u8 pad_0x61;
};
ASSERT_SIZE(SvPlayerMannequins, 0x62);

struct SvPlayerBadges {
    static const u32 BADGE_NUM = 24;
    // the level of a badge (badges[])
    enum Level {
        LEVEL_NONE = 0,
        LEVEL_BRONZE = 1,
        LEVEL_SILVER = 2,
        LEVEL_GOLD = 3,
    };

    void AddBadgesUnkE0(u32 value); // 0x0024BEE0
    // (names are ours; the badge parameters are GetBadgeParameterFile, src/Sv/dSvPlayer.cpp) the value of the badge
    // (badgeValues or what the switch reads) reaches the threshold of its next level (false at gold or for an index of
    // 24 or more) / the first badge that reaches it goes up one level (no caller in code.bin) / the first badge that
    // reaches it (BADGE_NUM: none; no caller in code.bin) / any badge reaches it
    bool IsLevelReached(u8 index) const; // 0x007168FC
    void RaiseFirstReachedLevel(); // 0x0024BE84
    u8 FindReachedLevel() const; // 0x00716C38
    bool IsAnyLevelReached() const; // 0x00716C78
    // (names are ours) the number of the hole pane (P_hole_NN) of the badge in the badge layout of the passport / the
    // message number of the badge at a level (1..3) / the number of the pane at a level (0 the hole pane, 1..3 the icon
    // textures bdg_NN)
    u32 GetHolePane(u32 index) const; // 0x00716B94
    u32 GetMessage(u32 index, u32 level) const; // 0x00716CB8
    u32 GetPane(u32 index, u32 level) const; // 0x00716CDC
    // (name is ours) the badges as a score (each badge 50000 at bronze, 150000 at silver, 350000 at gold); the counts
    // of the levels go to the PlayerScoreRecord
    u32 CalcScore() const; // 0x00716BB0
    // (game code, not decompiled yet; called with 15 and the player) a value of a player is changed
    void Func24BE64(u32 index, u32 value); // 0x0024BE64

    /* 0x0000 */ SvEncValue badgeValues[0x18]; // 24 badges
    /* 0x00C0 */ u8 badges[0x18]; // 24 badges
    /* 0x00D8 */ SvEncValue unk_0xD8;
    /* 0x00E0 */ SvEncValue unk_0xE0;
};
ASSERT_SIZE(SvPlayerBadges, 0xE8);

struct SvHhaEvaluation {
    // (names are ours; src/Sv/dSvHhaEvaluation.cpp) currentHouseTheme without a theme (the themes are 0..7,
    // hha::THEME_NUM); the awards and the gold exteriors that the points unlock, and their smallest points (index 1..)
    static const u8 THEME_NONE = 8;
    static const u32 AWARD_NUM = 8;
    static const u32 GOLD_EXTERIOR_NUM = 5;
    static const u32 s_AwardPoints[AWARD_NUM + 1];
    static const u32 s_GoldExteriorPoints[GOLD_EXTERIOR_NUM + 1];

    /* 0x0000 */ s32 hhaHousePoints;
    /* 0x0004 */ u16 hhaItem1; // Only used if no theme
    /* 0x0006 */ u16 hhaItem2; // Only used if no theme
    /* 0x0008 */ u16 hhaItem3; // Only used if no theme
    /* 0x000A */ u16 hhaItem4; // Only used if no theme
    /* 0x000C */ u16 hhaItem5; // Only used if no theme
    /* 0x000E */ u16 itemExterior; // Only used if you have a theme
    /* 0x0010 */ u16 itemInterior; // Only used if you have a theme
    /* 0x0012 */ u16 hhaItem7; // Only used if you have a theme
    /* 0x0014 */ u8 currentHouseTheme;
    /* 0x0015 */ u8 evaluationType;
    /* 0x0016 */ u8 houseUnk0; // Valid values: 0, 1, 2, 3
    /* 0x0017 */ u8 houseUnk1;
    /* 0x0018 */ u8 houseUnk2; // Read if HouseUnk0==3
    /* 0x0019 */ u8 houseUnk3;
    /* 0x001A */ u8 houseUnk4;
    /* 0x001B */ u8 houseUnk5;
    /* 0x001C */ u8 houseUnk6;
    /* 0x001D */ u8 houseUnk7;
    /* 0x001E */ u8 houseUnk8;
    /* 0x001F */ u8 houseUnk9;
    /* 0x0020 */ u8 houseUnk10;
    /* 0x0021 */ u8 houseExteriorObeyingTheme; // Not Verified; 5 is max, 0 = Not obeying(?); higher better(?)
    /* 0x0022 */ u8 houseInteriorObeyingTheme; // Not Verified; 5 is max, 0 = Not obeying(?); higher better(?)
    /* 0x0023 */ u8 whichFloorWasImpressive; // Not Verified; 5 is max
    /* 0x0024 */ u8 houseUnk14;
    /* 0x0025 */ u8 houseUnk15;
    /* 0x0026 */ u8 futureAdvice; // Values: 0 - 10
    /* 0x0027 */ u8 hhaAwardsUnlocked; // Not Verified; 8 is max
    /* 0x0028 */ u8 hhaAwardsReceived; // Not Verified; 8 is max; 0 = None
    /* 0x0029 */ u8 goldExteriorsUnlocked; // 5 is max
    /* 0x002A */ u8 goldExteriorsApplied; // Not Verified; 5 is max
    /* 0x002B */ u8 houseUnk21;

    // (names are ours) the house has a theme (currentHouseTheme 0..7; THEME_NONE: none; the copy in the shared code) /
    // the theme ends
    bool HasTheme() const; // 0x0070FA0C
    void ClearTheme(); // 0x001DF6FC
    // (name is ours) the house points of the evaluation; marks the evaluation as done (evaluationType bits 0/1) and
    // unlocks the gold exteriors (with a theme) or the awards by the points
    void SetHousePoints(u32 points); // 0x001DF708
    // (names are ours) the results of the evaluation are cleared (the items empty, the comment ranks 5 = none, ...) /
    // the bits of houseUnk15: 1 a room of the theme challenge has deductions, 2 the necessities are there, 4 they are
    // of one series (hha::EvaluateThemeChallenge)
    void ResetResult(); // 0x001DF54C
    void SetDeductionFlag(); // 0x001DF53C
    void SetNecessitiesFlag(); // 0x001DF5BC
    void SetNecessitySeriesFlag(); // 0x001DF52C
    // (names are ours; copies in the shared code, Lyle's comment on the necessities) the bits of houseUnk15
    bool HasDeductionFlag() const; // 0x0070F9F0
    bool HasNecessitiesFlag() const; // 0x0070F9FC
    bool HasNecessitySeriesFlag() const; // 0x0070F9E0
    // (names are ours) hhaItem1 / houseUnk10 (hha::ChooseRuleComment/ChooseBonusComment)
    void SetHhaItem1(u16 item); // 0x001DF5D4
    void SetHouseUnk10(u8 value); // 0x001DF5CC
    // (names are ours) the theme, the points and the results are cleared (the awards and the gold exteriors are kept) /
    // all of it with the awards and the gold exteriors (two functions with the same body; the player code calls
    // Reset for one new player and Clear in two other places)
    void ResetEvaluation(); // 0x001DF7B0
    void Reset(); // 0x001DF5DC
    void Clear(); // 0x001DF66C
};
ASSERT_SIZE(SvHhaEvaluation, 0x2C);

// The Dream Address of a player (the code of 40 bits and dcPart3 above it make the address of 48 bits that Func77131C
// returns; the method names are ours).
struct SvDreamAddress {
    // flags: the address is set (Func771358)
    static const u8 FLAG_IS_SET = 1;

    SvDreamAddress(); // 0x006F0874
    // from the address of 48 bits (the code in the low 40 bits, dcPart3 above), set or not (ModuleDream)
    SvDreamAddress(const SvU64& address, bool isSet); // 0x006F0844
    // empty (only the modules call it)
    ~SvDreamAddress(); // 0x006F088C
    SvDreamAddress& operator=(const SvDreamAddress& other); // 0x006F077C
    // all zero (the code of the constructor)
    void Clear(); // 0x006F082C
    // the address is no longer set (the code stays)
    void ClearIsSet(); // 0x006F0728
    // the address is set to the code; when it changes and isResetPart3, dcPart3 becomes 0
    void Set(u64 code, bool isResetPart3); // 0x006F0738
    // dcPart3 for a new address: the high four bits a random number of the range of the region of the town (Japan
    // 1..3, the Americas 4..5, Europe 6..7, Korea 8, other regions 9), the low four bits a random 10..15
    void InitPart3(); // 0x006F0798

    /* 0x0000 */ SvU64 code; // (research names: dcPart1, dcPart2; the code checks that the high word is 0)
    /* 0x0008 */ u8 flags; // FLAG_*
    /* 0x0009 */ u8 dcPart3;
    /* 0x000A */ u16 pad_0xA;
};
ASSERT_SIZE(SvDreamAddress, 0xC);

// Starting Point, Top Left
// Naming Convention: Field_X_Y -> X = Row, Y = Column
struct SvSnowmanBingoCard {
    /* 0x0000.0 */ u8 field00 : 1;
    /* 0x0000.1 */ u8 field01 : 1;
    /* 0x0000.2 */ u8 field02 : 1;
    /* 0x0000.3 */ u8 field03 : 1;
    /* 0x0000.4 */ u8 field04 : 1;
    /* 0x0000.5 */ u8 field10 : 1;
    /* 0x0000.6 */ u8 field11 : 1;
    /* 0x0000.7 */ u8 field12 : 1;
    /* 0x0001.0 */ u8 field13 : 1;
    /* 0x0001.1 */ u8 field14 : 1;
    /* 0x0001.2 */ u8 field20 : 1;
    /* 0x0001.3 */ u8 field21 : 1;
    /* 0x0001.4 */ u8 field22 : 1;
    /* 0x0001.5 */ u8 field24 : 1;
    /* 0x0001.6 */ u8 field30 : 1;
    /* 0x0001.7 */ u8 field31 : 1;
    /* 0x0002.0 */ u8 field32 : 1;
    /* 0x0002.1 */ u8 field33 : 1;
    /* 0x0002.2 */ u8 field34 : 1;
    /* 0x0002.3 */ u8 field40 : 1;
    /* 0x0002.4 */ u8 field41 : 1;
    /* 0x0002.5 */ u8 field42 : 1;
    /* 0x0002.6 */ u8 field43 : 1;
    /* 0x0002.7 */ u8 field44 : 1;
    /* 0x0003.0 */ u8 field50 : 1;
    /* 0x0003.1 */ u8 field51 : 1;
    /* 0x0003.2 */ u8 field52 : 1;
    /* 0x0003.3 */ u8 field53 : 1;
    /* 0x0003.4 */ u8 field54 : 1;
    /* 0x0003.5 */ u8 pad_0x3_5 : 3;
};
ASSERT_SIZE(SvSnowmanBingoCard, 0x4);

// an entry of SvPlayerSpecialMail::entries (set in a loop by game code not decompiled yet; names are ours)
struct SvPlayerSpecialMailEntry {
    /* 0x0 */ u8 flags; // bits 0-3 the kind, bit 5, bit 6
    /* 0x1 */ u8 pad_0x1;
    /* 0x2 */ u16 value;
};
ASSERT_SIZE(SvPlayerSpecialMailEntry, 0x4);

// 24CA98 31F2FA5C, 0
#pragma pack(push, 1)
struct SvPlayerSpecialMail {
    // (game code, not decompiled yet)
    SvPlayerSpecialMail(); // 0x0024DEB8
    // (game code, not decompiled yet; name is ours) the number of the field index of the bingo card (BsMenuBingoCard;
    // 0: punched, or index >= 25)
    u32 Func24CA98(u32 index); // 0x0024CA98

    static const u32 ENTRY_NUM = 7;
    static const u32 HARVEST_DISH_NUM = 20;
    static const u32 HARVEST_INGREDIENT_NUM = 4;
    // the four ingredients of each dish of the Harvest Festival (STR_Harvest; names are ours)
    static const u16 s_HarvestIngredients[HARVEST_DISH_NUM][HARVEST_INGREDIENT_NUM];

    // (copies in the shared area, called by ModuleIndoor; names are ours) the value / bit 5 / bit 6 of the entry of the
    // kind (0 / false if there is none)
    u16 GetEntryValue(u32 kind) const; // 0x00716D78
    bool IsEntryFlag5Set(u32 kind) const; // 0x00716F90
    bool IsEntryFlag6Set(u32 kind) const; // 0x00716FD0
    // the last ingredient of the Harvest Festival dish (harvestDish; NAME_EMPTY for a dish out of range; ModuleIndoor)
    SvFgName GetLastHarvestIngredient() const; // 0x00716D00
    // a random ingredient of the dish that is no fish (KIND_FISH, KIND_DIVE_FISH), not exclude and not in the pockets
    // of the current player (NAME_EMPTY if there is none; Func24C24C)
    SvFgName PickHarvestIngredient(const SvFgName& exclude) const; // 0x00716DB0

    /* 0x0000 */ u32 unk_0x0; // Set to 0 in Player ctor
    /* 0x0004 */ SvFgName gulliverGift;
    /* 0x0008 */ u8 gulliverLetter; // SvGulliverMail::Name / received the next day
    /* 0x0009 */ u8 unk_0x9; // Set to 0x80 in Player ctor
    /* 0x000A */ u16 unk_0xA; // Set to 0 in Player ctor
    // the dish of the Harvest Festival (STR_Harvest (dish & 7) * 5 + ((dish & 0x38) >> 3); 0xFF in the player constructor)
    /* 0x000C */ u8 harvestDish;
    /* 0x000D */ u32 unk_0xD; // Set to 0 in Player ctor (Set later, before 1st loop)
    /* 0x0011 */ u8 unk_0x11; // Set to 0 in Player ctor
    /* 0x0012 */ SvPlayerSpecialMailEntry entries[ENTRY_NUM];
    /* 0x002E */ u8 unk_0x2E; // Set to 0 in Player ctor
    /* 0x002F */ u8 unk_0x2F; // Set to 0 in Player ctor
    /* 0x0030 */ u16 unk_0x30; // research name: UnknownCurrentYear / not sure for what
    /* 0x0032 */ u16 unk_0x32; // research name: UnknownYear2 / not sure for what
    /* 0x0034 */ u32 unk_0x34; // Set to 0 in Player ctor
    /* 0x0038 */ u8 jingleLetter; // received the next day / 1 for receiving, 0 for not receiving
    /* 0x0039 */ u8 unk_0x39; // Set to 0 in Player ctor
    /* 0x003A */ u16 unk_0x3A; // Set to 0 in Player ctor
    /* 0x003C */ u8 unk_0x3C; // Set to 0 in Player ctor
    /* 0x003D */ u8 unk_0x3D; // Set to 0 in Player ctor
    /* 0x003E */ u16 unk_0x3E; // Set to 0 in Player ctor
    /* 0x0040 */ SvPrizeMailFlags chipLetter; // received the next day
    /* 0x0041 */ u8 unk_0x41; // Set to 1 in Player ctor
    /* 0x0042 */ u16 unk_0x42; // Set to 0 in Player ctor
    /* 0x0044 */ SvPrizeMailFlags natLetter; // received the next day
    /* 0x0045 */ SvSnowmanMailFlags snowmanLetter; // received the next day
    /* 0x0046 */ SvFgName snowmanGift; // only used if the item is dynamic (like snowboy gifts)
    /* 0x004A */ s16 bingoCardYear; // the season year (of January/February: the year before) the bingo cards in the pockets
    //                                 belong to; at another year they become dust (Func24C7A4, read signed;
    //                                 research name: UnknownYear3 / Set to 0 in Player ctor)
    /* 0x004C */ SvSnowmanBingoCard bingoCard;
    /* 0x0050 */ u8 currentBingoCard; // BingoCards are not random, they are calculated based on this number (0 - 255)
    /* 0x0051 */ u8 unk_0x51; // Set to 0 in Player ctor
    /* 0x0052 */ u16 unk_0x52; // Set to 0 in Player ctor
    /* 0x0054 */ u8 unk_0x54; // Set to 0 in Player ctor
    /* 0x0055 */ u8 unk_0x55; // Set to 0 in Player ctor
    /* 0x0056 */ u8 unk_0x56; // Set to 0 in Player ctor
    /* 0x0057 */ u8 unk_0x57; // Set to 0 in Player ctor
    /* 0x0058 */ u8 unk_0x58; // Set to 5 in Player ctor
    /* 0x0059 */ u8 unk_0x59; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x005A */ u8 unk_0x5A; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x005B */ u8 unk_0x5B; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x005C */ u8 unk_0x5C; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x005D */ u8 unk_0x5D; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x005E */ u8 unk_0x5E; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x005F */ u8 unk_0x5F; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x0060 */ u8 unk_0x60; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x0061 */ u8 unk_0x61; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x0062 */ u8 unk_0x62; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x0063 */ u8 unk_0x63; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x0064 */ u8 unk_0x64; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x0065 */ u8 unk_0x65; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x0066 */ u8 unk_0x66; // Set to 0 in Player ctor (Set in 2nd loop, BIC R2 R2 0xF)
    /* 0x0067 */ u8 katieLetter; // if 9 letter will be received the next day
    /* 0x0068 */ u8 unk_0x68; // Set to 0 in Player ctor
    /* 0x0069 */ u8 unk_0x69; // Set to 0 in Player ctor
    /* 0x006A */ SvTownId katieTraveledToTownData; // Will be shown in katies letter
};
#pragma pack(pop)
ASSERT_SIZE(SvPlayerSpecialMail, 0x80);

// The requests of the villagers to a player (SvPlayerUnk8D4C .. SvPlayerUnk8E08) start with the record SvNpcDataUnk1764E
// (Sv/dSvNpc.h: the time, three state bytes and a villager index): their constructors run its constructor (SvTime() and
// the bytes 33, 0xFF, 9; the inlined copy of 0x005BCFD0) and then clear the head again, and the code passes them to the
// functions of SvNpcDataUnk1764E (Func309DC8, Func3097A8, Func30E498, ...). The structs with an empty destructor of their
// own in the binary (ModuleTrain/ModulePlSelect import them for the destructor of a SvPlayer) declare it.
struct SvPlayerUnk8D4C : SvNpcDataUnk1764E {
    // (game code, not decompiled yet)
    SvPlayerUnk8D4C(); // 0x005BDD04
    ~SvPlayerUnk8D4C(); // 0x005BDD6C

    void Func5BDB2C(); // 0x005BDB2C
    // the requests Q01/Q02 of the villager are kept for the player
    void Func5BDB70(u8 kind, u32 value, s32 villager); // 0x005BDB70
    void Func5BDC5C(s32 days); // 0x005BDC5C

    // (0x000B: SvNpcDataUnk1764E::villager, not set by the constructor)
    /* 0x000C */ u16 unk_0xC; // ???; Set to 0x0000 in player ctor
    /* 0x000E */ u8 unk_0xE; // ???; Set to 0x6 in player ctor
    /* 0x000F */ s8 unk_0xF; // ???; Set to 0xFF in player ctor; a villager index (read signed, -1: none)
};
ASSERT_SIZE(SvPlayerUnk8D4C, 0x10);

// Probably exact same struct as UnknownStruct3 but is set differently
struct SvPlayerUnk8D5C : SvNpcDataUnk1764E {
    // (game code, not decompiled yet)
    SvPlayerUnk8D5C(); // 0x005BDECC
    ~SvPlayerUnk8D5C(); // 0x005BDF38

    void Func5BDD70(); // 0x005BDD70
    void Func5BDDB8(u8 kind, const SvFgName& item, s32 villager); // 0x005BDDB8
    void Func5BDE58(s32 days); // 0x005BDE58

    // (0x000B: SvNpcDataUnk1764E::villager, not set by the constructor)
    /* 0x000C */ u16 unk_0xC; // ???; Set to 0x7ffe in player ctor
    /* 0x000E */ u8 unk_0xE; // ???; Set to 0x4 in player ctor
    /* 0x000F */ s8 unk_0xF; // ???; Set to 0xFF in player ctor; a villager index (read signed, -1: none)
};
ASSERT_SIZE(SvPlayerUnk8D5C, 0x10);

// Similar to UnknownStruct3
// (the destructor is implicit: ARMCC's copy 0x00139844 destroys the two items)
struct SvPlayerUnk8D6C : SvNpcDataUnk1764E {
    // (game code, not decompiled yet)
    SvPlayerUnk8D6C(); // 0x005BE570

    // sends packet 4 {the id of unk_0xC, value} and sets unk_0x9 (1: value != 0, else 2)
    void Func5BE220(u32 value); // 0x005BE220
    // (tail-called by 0x0051E240) the item of a finished request (state 2) goes to the villager (unk_0x14) at the index
    // unk_0x16 (an item there is given back first), the result 1 is sent and the state becomes 1
    void Func5BE25C(); // 0x005BE25C
    void Func5BE334(); // 0x005BE334
    void Func5BE390(s32 index); // 0x005BE390
    void Func5BE444(); // 0x005BE444

    // (0x000B: SvNpcDataUnk1764E::villager, not set by the constructor)
    /* 0x000C */ SvFgName unk_0xC; // ???; Set to 0x00007ffe (empty) in player ctor; an item (the villager talk places it in the room, 0x0063D4F4)
    /* 0x0010 */ SvFgName unk_0x10; // ???; Set to 0x00007ffe in player ctor; an item (the villager gives it back, Slot108Q05Give)
    /* 0x0014 */ s8 unk_0x14; // ???; Set to 0xFF in player ctor; a villager index (read signed, -1: none)
    /* 0x0015 */ u8 unk_0x15; // ???; Set to 0x7 in player ctor
    /* 0x0016 */ s8 unk_0x16; // ???; Set to 0xFF in player ctor; the item index of the room for it (read as s8, BranchQ05Give)
    /* 0x0017 */ u8 pad_0x17; // Padding: Not set in ctor;
};
ASSERT_SIZE(SvPlayerUnk8D6C, 0x18);

// (the destructor is implicit: ARMCC's copy 0x00139860 destroys the two items)
#pragma pack(push, 1)
struct SvPlayerUnk8D84 : SvNpcDataUnk1764E {
    // (game code, not decompiled yet)
    SvPlayerUnk8D84(); // 0x005BEC6C
    // (game code) mini1 (index 0) or mini2 (index 1) (name is ours)
    SvNpcRef* GetMini(u32 index); // 0x00758A74

    // the day change of the record of a player (days since the last update): a mail item of the inventory that is the item
    // of the record is wrapped (appearance 3) and both minis get Func112FB0 (-7 and -1) - at once when going back in time,
    // otherwise only after 18 hours (one day more with unk_0xA 4) from the time of the record; then Func5BEBCC
    void Func30AC84(SvPlayer* player, s32 days); // 0x0030AC84
    // true when the request is started
    bool Func5BE840(AcNpc* npc, u32 value); // 0x005BE840
    void Func5BEB3C(SvPlayer* player); // 0x005BEB3C
    void Func5BEBCC(); // 0x005BEBCC
    // sets the bit (0..4) of the flags at +0x74
    void Func5BEC34(u32 bit); // 0x005BEC34
    // sets the bit (0..5) of the flags at +0x75
    void Func5BEC50(u32 bit); // 0x005BEC50
    bool Func758858(const SvTime* time); // 0x00758858

    // (0x000B: SvNpcDataUnk1764E::villager, not set by the constructor)
    /* 0x000C */ SvNpcRef mini1;
    /* 0x003C */ SvNpcRef mini2;
    /* 0x006C */ SvFgName unk_0x6C; // ???; Set to 0x00007ffe (empty) in player ctor; an item (ItemDragIconNode compares it)
    /* 0x0070 */ SvFgName unk_0x70; // ???; Set to 0x00007ffe in player ctor; an item (AcNpcNml::TalkRcpt::BranchQ06BOpen sets a random one)
    /* 0x0074 */ u8 unk_0x74; // ???; Set to 0 in player ctor
    /* 0x0075 */ u8 unk_0x75; // ???; Set to 0 in player ctor
};
#pragma pack(pop)
ASSERT_SIZE(SvPlayerUnk8D84, 0x76);

// Probably exact same struct as UnknownStruct4 but is set differently
#pragma pack(push, 1)
struct SvPlayerUnk8DFA : SvNpcDataUnk1764E {
    // (game code, not decompiled yet)
    SvPlayerUnk8DFA(); // 0x005BC4C0
    ~SvPlayerUnk8DFA(); // 0x005BC51C

    // (ARM, in the Thumb area) the day change of the request unk_0x8DFA of the player of the index
    void Func112E48(s32 days, s32 player); // 0x00112E48
    void Func30A834(); // 0x0030A834
    void Func5BC320(); // 0x005BC320
    // (called by ModuleIndoor) the request unk_0x8DFA is started (the state bytes 4, 0, 3; the time now; the value at
    // unk_0xB); a villager index of the old request that equals Func51D8A4 is given up (Func2FE520(-1))
    void Func5BC43C(u8 value); // 0x005BC43C

    // (0x000B: SvNpcDataUnk1764E::villager, set to -1 by the constructor)
    /* 0x000C */ s8 unk_0xC; // ???; Set to 0xFF in player ctor (a villager index, read signed)
    /* 0x000D */ u8 pad_0xD; // Padding: Not set in ctor
};
#pragma pack(pop)
ASSERT_SIZE(SvPlayerUnk8DFA, 0xE);

// a signature of the petition of a villager (SvPlayerUnk8E08; names are ours): the town and the id of the villager
struct SvPetitionSignature {
    /* 0x00 */ SvTownId town; // the town of the villager (not valid: the place is free)
    /* 0x16 */ u16 villagerId; // 0xFFFF: none
};
ASSERT_SIZE(SvPetitionSignature, 0x18);

// Similar to UnknownStruct3
// (game code, not decompiled; name after the address) the number of valid persons in the six signatures (the
// signatures shown on the icon of a signature sheet)
struct SvPlayerUnk8E08;
u32 Func7580CC(const SvPlayerUnk8E08* data); // 0x007580CC

// the petition of a villager that the player carries (the request asks for six signatures; names are ours). It reaches
// up to filledWithFF of the player (the research fields unk_0x8E14, requestExteriorToRealtor 0x8E6A, unk_0x8E6E and
// unk_0x8E72 of SvPlayer lie in it)
#pragma pack(push, 2)
struct SvPlayerUnk8E08 : SvNpcDataUnk1764E {
    // (game code, not decompiled yet)
    SvPlayerUnk8E08(); // 0x005BDAEC
    ~SvPlayerUnk8E08(); // 0x005BDB28

    void Func5BD6CC(SvPlayer* player); // 0x005BD6CC
    void Func5BD81C(s32 days, SvPlayer* player); // 0x005BD81C
    void Func5BD8D4(SvPlayer* player); // 0x005BD8D4
    // (writes the petition up to unk_0xB4)
    void Func5BD9F4(SvPlayer* player, AcNpcNml* npc); // 0x005BD9F4
    void Func5BDA70(AcNpcNml* npc); // 0x005BDA70
    // the villager is the one of the data unk_0x8E08 of a player (its town and villager id after the state)
    bool IsVillagerOfPlayerUnk8E08(const SvNpcRef* npc) const; // 0x0030E864

    // (0x000B: SvNpcDataUnk1764E::villager, not set by the constructor)
    /* 0x000C */ SvPetitionSignature asker; // the villager who asked for the signatures
    /* 0x0024 */ SvPetitionSignature signatures[6]; // the signatures (Func7580CC counts the valid ones)
    /* 0x00B4 */ u8 unk_0xB4; // set with Func51DE28 when the request starts (AcNpcNml::TalkRcpt reads it as a number)
    /* 0x00B5 */ u8 pad_0xB5;
};
#pragma pack(pop)
ASSERT_SIZE(SvPlayerUnk8E08, 0xB6);

#pragma pack(push, 1)
struct SvPlayerUnk8EE0 {
    // (game code, not decompiled yet)
    SvPlayerUnk8EE0(); // 0x0020C484

    /* 0x0000 */ u16 unk_0x0; // ???; Set to 0 in player ctor
    /* 0x0002 */ u8 unk_0x2; // ???; Set to 0 in player ctor
    /* 0x0003 */ u8 unk_0x3; // ???; Set to 0 in player ctor
    /* 0x0004 */ u32 unk_0x4; // ???; Set to 0 in player ctor
    /* 0x0008 */ u32 unk_0x8; // ???; Set to 0 in player ctor
    /* 0x000C */ u32 unk_0xC; // ???; Set to 0 in player ctor
    /* 0x0010 */ u32 unk_0x10; // ???; Set to 0 in player ctor
    /* 0x0014 */ u32 unk_0x14; // ???; Set to 0 in player ctor
    /* 0x0018 */ u16 unk_0x18; // ???; Set to 0 in player ctor
    /* 0x001A */ u32 unk_0x1A; // ???; Set to 0 in player ctor
    /* 0x001E */ u32 unk_0x1E; // ???; Set to 0 in player ctor
    /* 0x0022 */ u32 unk_0x22; // ???; Set to 0 in player ctor
    /* 0x0026 */ u16 unk_0x26; // ???; Set to 0 in player ctor
    /* 0x0028 */ u8 unk_0x28; // ???; Set to 0 in player ctor
    /* 0x0029 */ u8 pad_0x29; // Padding: Not set in ctor
};
#pragma pack(pop)
ASSERT_SIZE(SvPlayerUnk8EE0, 0x2A);

struct SvCampgroundOrder {
    // (the empty item and 0)
    SvCampgroundOrder(); // 0x006BDBB0

    /* 0x0000 */ SvFgName item; // the ordered item (empty: a free entry)
    /* 0x0004 */ u16 unk_0x4; // ???; Set to 0 in player ctor
};
ASSERT_SIZE(SvCampgroundOrder, 0x6);

struct SvHhaLyleFlags {
    /* 0x0000.0 */ u8 hasHeardEvaluation : 1; // Set when asking about home evaluation
    /* 0x0000.1 */ u8 hasAskedWhatsNew : 1;
    /* 0x0000.2 */ u8 hasHeardFirstEvaluation : 1; // Set when asking about home evaluation
    /* 0x0000.3 */ u8 lyleWhatsNew : 5;
};
ASSERT_SIZE(SvHhaLyleFlags, 0x1);

struct SvMiiData {
    /* 0x0000 */ u8 miiFace[0x5C]; // Based on https: / 3dbrew.org/wiki/Mii#Mii_format
    /* 0x005C */ u16 pad_0x5C; // U16 Zero Padding; Always 0x0000
    /* 0x005E */ u16 miiCrc16;
    /* 0x0060 */ u32 aesCcmMac[4];
    /* 0x0070 */ u8 unk_0x70[0x18]; // Gets written to when getting a Mii form Harriet. Never read(?)
    /* 0x0088 */ u8 pad_0x88[0x1E];
    /* 0x00A6 */ u16 pad_0xA6;
};
ASSERT_SIZE(SvMiiData, 0xA8);

// the Mii of a player with the byte behind it (the Mii functions of the game, e.g. Func583784/Func753C84, read and
// write both; PlayerSendMii sends both; names are ours)
#pragma pack(push, 1)
struct SvPlayerMii {
    SvPlayerMii(); // 0x005838A0 (game code; clears hasMii only)

    /* 0x0000 */ SvMiiData data;
    /* 0x00A8 */ u8 hasMii; // Values: 0 = No Mii, 1 = Has Mii, <1 = Has Mii, face doesn't show
};
#pragma pack(pop)
ASSERT_SIZE(SvPlayerMii, 0xA9);

struct SvEncyclopediaSizes {
    /* 0x0000 */ u16 insects[0x48]; // range 1 to 0x3FFF
    /* 0x0090 */ u16 fish[0x48]; // range 1 to 0x3FFF
    /* 0x0120 */ u16 seaCreatures[0x1E]; // range 1 to 0x3FFF
};
ASSERT_SIZE(SvEncyclopediaSizes, 0x15C);

// the numbers of the hair styles, hair colors and eye colors (names are ours)
static const u32 SV_HAIR_STYLE_NUM = 34;
extern const u32 SV_HAIR_COLOR_NUM; // 16
extern const u32 SV_EYE_COLOR_NUM;  // 6

struct SvPlayerFeatures {
    // (game code) the color is set when it is valid (names are ours)
    void SetHairColor(u32 color); // 0x0020D43C
    void SetEyeColor(u32 color); // 0x0020D430

    /* 0x0000 */ u8 hairStyle;
    /* 0x0001 */ u8 hairColor; // Values: 0x0 -> 0xF
    /* 0x0002 */ u8 face; // Values: 0x0 -> 0xB
    /* 0x0003 */ u8 eyeColor; // Values: 0x0 -> 0x5
    /* 0x0004 */ u16 tan; // Values: 0x0 -> 0xF
};
ASSERT_SIZE(SvPlayerFeatures, 0x6);

// (not packed: 0x22 with the tail padding, as in the arrays of PlayerWork and the copies of ShopNpcTalkRecept)
struct SvPlayerOutfit {
    // the items in their order (the slots of AcPlayer::ActionChangeOutfit; names are ours)
    enum Slot {
        SLOT_HAT = 0,
        SLOT_ACCESSORY = 1,
        SLOT_TOP_WEAR = 2,
        SLOT_UNDER_TOP_WEAR = 3,
        SLOT_BOTTOM_WEAR = 4,
        SLOT_SOCKS = 5,
        SLOT_SHOES = 6,
        SLOT_HELD_ITEM = 7,
        SLOT_NUM = 8,
    };

    // (game code) all items empty, unk_0x20 = 1 (PlayerModel builds its copy with it)
    SvPlayerOutfit(); // 0x0027B9E4
    // (inline; the copy is the element destructor of the arrays of PlayerWork; only the members are destroyed)
    ~SvPlayerOutfit() // 0x0027BA9C
    {
    }
    // (game code) the outfit of the items (underTopWear empty, unk_0x20 = 1)
    SvPlayerOutfit(const SvFgName& hat, const SvFgName& accessory, const SvFgName& topWear, const SvFgName& bottomWear,
                   const SvFgName& socks, const SvFgName& shoes, const SvFgName& heldItem); // 0x0027B964
    // (game code; name is ours) all items empty, unk_0x20 = 1 (as the constructor)
    void Clear(); // 0x0027B138
    // (game code) the tops are set (underTopWear is cleared; a wet suit is handled apart; name is ours)
    void SetTopWear(const SvFgName& item); // 0x0027B1F4
    // (game code; name is ours) the tops below the wet suit are worn again (SetTopWear with underTopWear)
    void RestoreUnderTopWear(); // 0x0027B1EC
    // (game code; name is ours) the outfit and the mannequin swap their clothes (the shoes and the socks only with
    // withShoes); a Mii mask stays on when the mannequin has neither a hat nor an accessory
    void SwapWithMannequin(SvMannequin* mannequin, bool withShoes); // 0x0027B318
    // (game code; name after the address) SvFgName::Func6BC820 for the items of the outfit
    void Func27B744(u32 value); // 0x0027B744
    // (game code, Thumb) the copy of all items (the member-wise copy; written out so that the one copy can be emitted)
    SvPlayerOutfit& operator=(const SvPlayerOutfit& other) // 0x0010AC4D
    {
        hat = other.hat;
        accessory = other.accessory;
        topWear = other.topWear;
        underTopWear = other.underTopWear;
        bottomWear = other.bottomWear;
        socks = other.socks;
        shoes = other.shoes;
        heldItem = other.heldItem;
        unk_0x20 = other.unk_0x20;
        return *this;
    }
    // (game code; name after the address) the bottoms are cleared when the tops are of item::ParamKind 7 (PARAM_KIND_DANDELION_PUFFS; no tops has it)
    void Func27B1AC(); // 0x0027B1AC
    // the item of a slot when it is of the matching item::ClothesPart, else SvFgName::s_Empty (out-of-line copies in
    // the collection of inline functions; names are ours): the hat also when it is a Mii mask, the held item when
    // Func30BB68 accepts it
    const SvFgName* GetHat() const; // 0x0071B33C
    const SvFgName* GetAccessory() const; // 0x0071B370
    const SvFgName* GetTopWear() const; // 0x0071B3B8
    const SvFgName* GetUnderTopWear() const; // 0x0071B0C8
    const SvFgName* GetBottomWear() const; // 0x0071B208
    const SvFgName* GetSocks() const; // 0x0071B1E4
    const SvFgName* GetShoes() const; // 0x0071B3DC
    const SvFgName* GetHeldItem() const; // 0x0071B394
    // the bottoms / the socks that are shown: none under a wet suit as tops (GetTopWear is of item::KIND_TOPS_WET_SUIT),
    // else as GetBottomWear / GetSocks (names are ours)
    const SvFgName* GetShownBottomWear() const; // 0x0071AEF8
    const SvFgName* GetShownSocks() const; // 0x0071B400

    /* 0x0000 */ SvFgName hat; // Item ID < 0xXXXX
    /* 0x0004 */ SvFgName accessory; // Item ID < 0xXXXX
    /* 0x0008 */ SvFgName topWear; // Item ID < 0xXXXX
    /* 0x000C */ SvFgName underTopWear; // Item ID < 0xXXXX
    /* 0x0010 */ SvFgName bottomWear; // Item ID < 0xXXXX
    /* 0x0014 */ SvFgName socks; // Item ID < 0xXXXX
    /* 0x0018 */ SvFgName shoes; // Item ID < 0xXXXX
    /* 0x001C */ SvFgName heldItem; // Item ID < 0xXXXX
    /* 0x0020 */ u8 unk_0x20; // Inverted gender(?): 1 for male, 0 for female. Default = 1 in PlayerConstructor (EUR 1.5 0x20D27C)
};
ASSERT_SIZE(SvPlayerOutfit, 0x22);

struct SvPlayerAppearance {
    /* 0x0000 */ SvPlayerFeatures playerFeatures;
    /* 0x0006 */ SvPlayerOutfit playerOutfit;
};
ASSERT_SIZE(SvPlayerAppearance, 0x28);
// the hair style (below 34), the eye color (below 6) and the hair color (below 16) of an appearance (0 otherwise;
// inline functions with copies in the shared code; names are ours)
u8 GetValidHairStyle(const SvPlayerAppearance* appearance); // 0x00713768
u8 GetValidEyeColor(const SvPlayerAppearance* appearance); // 0x00713778
u8 GetValidHairColor(const SvPlayerAppearance* appearance); // 0x00713788
// the face (below 12, else 0) / the tan level (the tan below 16 halved, 0..7) of an appearance (copies in the shared
// code; names are ours)
u8 GetValidFace(const SvPlayerAppearance* appearance); // 0x00713758
u8 GetTanLevel(const SvPlayerAppearance* appearance); // 0x00713798

// UnknownNotSetYetX = Not set by player ctor
// (the parts of the player with their own constructors; names are ours)
// the bit field of the unlocked items (one bit per item index)
struct SvPlayerUnlockedItems {
    // (inline; the copy is for the array constructor of the code 0x002D4538)
    SvPlayerUnlockedItems() { Clear(); } // 0x006F0714
    // the copy word by word (a loop in the original, inline in SvFgNameSet::KeepUnlocked/RemoveUnlocked)
    SvPlayerUnlockedItems(const SvPlayerUnlockedItems& other) { *this = other; }
    SvPlayerUnlockedItems& operator=(const SvPlayerUnlockedItems& other) // 0x0024AC40
    {
        for (u32 i = 0; i < 0xBA; i++) {
            bits[i] = other.bits[i];
        }
        return *this;
    }
    // all bits are cleared (names are ours)
    void Clear(); // 0x0024ABA8
    // (a copy in the shared code) the bit of the item is set (false: the item has no index)
    bool IsUnlocked(SvFgName item) const; // 0x007711D4
    // (a copy in the shared code) true when all items of the kind are unlocked: builds the list g_UnlockedKindList of
    // the kind and tests its last place (AcPlayer::HasCaughtAllInsects)
    bool IsKindComplete(u8 kind) const; // 0x00770D54
    // the number of unlocked items of the kind (with isMarkedOnly only the items with bit 4 of
    // ParamItemEntry::unk_0x1B[1], meaning unknown; the census counts the villager pictures with item::KIND_BROMIDE;
    // inline copy in the shared code; name is ours)
    u32 CountOfKind(u8 kind, bool isMarkedOnly) const; // 0x00770E84
    // (a copy in the shared code) the bit of the item of kind and index (SvFgName::GetNameOfKind) is set
    bool IsUnlockedOfKind(u8 kind, s32 index) const; // 0x00771214
    // sets the bit of the item (not for kinds without parameters, and without always not for insects and fish); false
    // when it was not set
    bool Unlock(const SvFgName& item, bool always); // 0x006F02A4
    // (names are ours) the bit of the item is set / cleared (false: the item has no index)
    bool Set(const SvFgName& item); // 0x0024ABB0
    bool Reset(const SvFgName& item); // 0x0024ABF8
    // the villager pictures, the insects, the fish and the sea creatures are removed (s_RemovedKinds; a copy of the
    // unlocked items of the players in code 0x002D42AC)
    void RemovePicturesAndCreatures(); // 0x006F0230

    /* 0x0000 */ u32 bits[0xBA];
};
ASSERT_SIZE(SvPlayerUnlockedItems, 0x2E8);

// the texts of the letters of the player (cleared, both indents 0xFF)
struct SvPlayerLetterTexts {
    // (src/Sv/dSvPlayer.cpp) the constructor / the same as a function
    SvPlayerLetterTexts(); // 0x001B2C28
    void Clear(); // 0x001B2C08
    // (name is ours) the texts of a letter that was written are kept: the signature, and the header and the indent of
    // the name of the receiver for a letter to the future (receiver kind 6) or a usual one
    void SetFromLetter(const SvMail* mail); // 0x002F859C
    // (name is ours; from SvMail 0x005CC7C0 when no texts are set) the texts of the letters "Mail_SP_First" 3 (usual)
    // and 4 (to the future, with the current player) become the texts; both indents 0 first
    void SetDefault(); // 0x001B29AC

    // 32 characters and the terminator each, like SvMail::header / signature (copied as a whole)
    /* 0x0000 */ char16 letterHeader[0x21];
    /* 0x0042 */ char16 futureLetterHeader[0x21];
    /* 0x0084 */ char16 letterSignature[0x21];
    /* 0x00C6 */ u8 defaultLtrReceiverNameIndent;
    /* 0x00C7 */ u8 defaultFutureLtrReceiverNameIndent; // Cannot be >= 0x20
};
ASSERT_SIZE(SvPlayerLetterTexts, 0xC8);

struct SvPlayerUnk89FA {
    SvPlayerUnk89FA()
    {
        for (s32 i = 0; i < 0x20; i++) {
            ids[i] = 0xFFFF;
        }
    }

    /* 0x0000 */ u16 ids[0x20]; // Not Verified; 0xFFFF is default, then 0xXXXX is ID of DLC recieved
};
ASSERT_SIZE(SvPlayerUnk89FA, 0x40);

// the meow coupons and five values that 0x002BF528 adds to them
struct SvPlayerMeowCoupons {
    SvPlayerMeowCoupons() { Clear(); }
    // (game code, not decompiled yet) all six values become 0 / the five values are added to the meow coupons (at most
    // 99999)
    void Clear(); // 0x002BF5BC
    void Func2BF528(); // 0x002BF528
    // (name is ours) the sum of the five values (the coupons that were not added yet; SvPlayer 0x0076EC04 adds the
    // pending coupons of the initiatives)
    u32 GetPendingTotal() const; // 0x0071E4F0

    /* 0x0000 */ SvEncValue meowCoupons;
    /* 0x0008 */ SvEncValue unk_0x8[5];
};
ASSERT_SIZE(SvPlayerMeowCoupons, 0x30);

// the presents that villagers keep for the player (names are ours; Func30D960 sets one, Func5BECC4 sends its letter): for
// each kind the villager id (0xFFFF: none) and a byte (bit 0 a value; from bit 1 the present: 4 bits for the kinds 2/3,
// 2 bits for 1/5/6/8, 1 bit for 7)
struct SvPlayerUnk8EBE {
    // (game code, not decompiled yet) all 11 halfwords become 0xFFFF / a function on it (0x005BF34C)
    SvPlayerUnk8EBE(); // 0x005BF390
    ~SvPlayerUnk8EBE(); // 0x005BF3D4
    void Func5BF34C(); // 0x005BF34C

    void Func30D960(u32 kind, u16 villagerId, u32 present, u32 value); // 0x0030D960
    // (ARM, in another part; no function start in symbols.json) per player and index 0..10 of the data unk_0x8EBE
    void Func5BECC4(SvPlayer* player, u8 index, s32 days); // 0x005BECC4
    // the kept letters of the villager are given up (every kind with the villager becomes 0xFFFF)
    void Func5BF314(u16 villagerId); // 0x005BF314

    /* 0x0000 */ u16 villagerIds[11]; // the constructor sets all to 0xFFFF ([3]: AcNpcNml::TalkRcpt::BranchApproach
    //                                   compares it with the villager id of AcNpc::m_Info)
    /* 0x0016 */ u8 flags[11]; // the byte of each kind (not set by the constructor)
    /* 0x0021 */ u8 pad_0x21;
};
ASSERT_SIZE(SvPlayerUnk8EBE, 0x22);

// The value IDs of SvPlayerUnk8F77::GetValue/SetFlag (a second set of flags and small counters of the player like
// SvPlayerFlags; names after the bit positions until the meanings are known)
enum SvPlayerUnk8F77Id {
    PLAYER_8F77_UNK_0x0_0 = 0,
    PLAYER_8F77_UNK_0x0_1 = 1,
    PLAYER_8F77_UNK_0x0_2 = 2,
    PLAYER_8F77_UNK_0x0_3 = 3,
    PLAYER_8F77_UNK_0x0_4 = 4,
    PLAYER_8F77_UNK_0x0_5 = 5,
    PLAYER_8F77_UNK_0x0_6 = 6,
    PLAYER_8F77_UNK_0x0_7 = 7,
    PLAYER_8F77_UNK_0x1_0 = 8,
    PLAYER_8F77_UNK_0x1_1 = 9,
    PLAYER_8F77_UNK_0x1_2 = 10,
    PLAYER_8F77_UNK_0x1_3 = 11,
    PLAYER_8F77_UNK_0x1_4 = 12,
    PLAYER_8F77_UNK_0x1_5 = 13,
    PLAYER_8F77_UNK_0x1_6 = 14,
    PLAYER_8F77_UNK_0x1_7 = 15,
    PLAYER_8F77_UNK_0x2_0 = 16,
    PLAYER_8F77_UNK_0x2_1 = 17,
    PLAYER_8F77_UNK_0x2_2 = 18,
    PLAYER_8F77_UNK_0x2_3 = 19,
    PLAYER_8F77_UNK_0x2_4 = 20,
    PLAYER_8F77_UNK_0x2_5 = 21,
    PLAYER_8F77_UNK_0x2_6 = 22,
    PLAYER_8F77_UNK_0x2_7 = 23,
    PLAYER_8F77_UNK_0x3_0 = 24,
    PLAYER_8F77_UNK_0x3_1 = 25,
    PLAYER_8F77_UNK_0x3_2 = 26,
    PLAYER_8F77_UNK_0x3_3 = 27,
    PLAYER_8F77_UNK_0x3_4 = 28,
    PLAYER_8F77_UNK_0x3_5 = 29,
    PLAYER_8F77_UNK_0x3_6 = 30,
    PLAYER_8F77_UNK_0x3_7 = 31,
    PLAYER_8F77_UNK_0x4_0 = 32,
    PLAYER_8F77_UNK_0x4_1 = 33,
    PLAYER_8F77_UNK_0x4_2 = 34,
    PLAYER_8F77_UNK_0x4_3 = 35,
    PLAYER_8F77_UNK_0x4_4 = 36,
    PLAYER_8F77_UNK_0x4_5 = 37,
    PLAYER_8F77_UNK_0x4_6 = 38,
    PLAYER_8F77_UNK_0x4_7 = 39,
    PLAYER_8F77_UNK_0x5_0 = 40,
    PLAYER_8F77_UNK_0x5_1 = 41,
    PLAYER_8F77_UNK_0x5_2 = 42,
    PLAYER_8F77_UNK_0x5_3 = 43,
    PLAYER_8F77_UNK_0x5_4 = 44,
    PLAYER_8F77_UNK_0x5_5 = 45,
    PLAYER_8F77_UNK_0x5_6 = 46,
    PLAYER_8F77_UNK_0x5_7 = 47,
    PLAYER_8F77_UNK_0x6_0 = 48,
    PLAYER_8F77_UNK_0x6_1 = 49,
    PLAYER_8F77_UNK_0x6_2 = 50,
    PLAYER_8F77_UNK_0x6_3 = 51,
    PLAYER_8F77_UNK_0x6_4 = 52,
    PLAYER_8F77_UNK_0x6_5 = 53,
    PLAYER_8F77_UNK_0x6_6 = 54,
    PLAYER_8F77_UNK_0x6_7 = 55,
    PLAYER_8F77_UNK_0x7_0 = 56, // 5 bits
    PLAYER_8F77_UNK_0x7_5 = 57,
    PLAYER_8F77_UNK_0x7_6 = 58,
    PLAYER_8F77_UNK_0x7_7 = 59,
    PLAYER_8F77_UNK_0x8_0 = 60,
    PLAYER_8F77_UNK_0x8_1 = 61,
    PLAYER_8F77_UNK_0x8_2 = 62,
    PLAYER_8F77_UNK_0x8_3 = 63,
    PLAYER_8F77_UNK_0x8_4 = 64,
    PLAYER_8F77_UNK_0x8_5 = 65,
    PLAYER_8F77_UNK_0x8_6 = 66,
    PLAYER_8F77_UNK_0x8_7 = 67,
    PLAYER_8F77_UNK_0x9_0 = 68,
    PLAYER_8F77_UNK_0x9_1 = 69,
    PLAYER_8F77_UNK_0x9_2 = 70,
    PLAYER_8F77_UNK_0x9_3 = 71,
    PLAYER_8F77_UNK_0x9_4 = 72,
    PLAYER_8F77_UNK_0x9_5 = 73,
    PLAYER_8F77_UNK_0x9_6 = 74,
    PLAYER_8F77_UNK_0x9_7 = 75,
    PLAYER_8F77_UNK_0xA_0 = 76,
    PLAYER_8F77_UNK_0xA_1 = 77,
    PLAYER_8F77_UNK_0xA_2 = 78,
    PLAYER_8F77_UNK_0xA_3 = 79,
    PLAYER_8F77_UNK_0xA_4 = 80,
    PLAYER_8F77_UNK_0xA_5 = 81,
    PLAYER_8F77_UNK_0xA_6 = 82,
    PLAYER_8F77_UNK_0xA_7 = 83,
    PLAYER_8F77_UNK_0xB_0 = 84,
    PLAYER_8F77_UNK_0xB_1 = 85,
    PLAYER_8F77_UNK_0xB_2 = 86,
    PLAYER_8F77_UNK_0xB_3 = 87,
    PLAYER_8F77_UNK_0xB_4 = 88,
    PLAYER_8F77_UNK_0xB_5 = 89,
    PLAYER_8F77_UNK_0xB_6 = 90,
    PLAYER_8F77_UNK_0xB_7 = 91,
    PLAYER_8F77_UNK_0xC_0 = 92,
    PLAYER_8F77_UNK_0xC_1 = 93,
    PLAYER_8F77_UNK_0xC_2 = 94,
    PLAYER_8F77_UNK_0xC_3 = 95,
    PLAYER_8F77_UNK_0xC_4 = 96,
    PLAYER_8F77_UNK_0xC_5 = 97,
    PLAYER_8F77_UNK_0xC_6 = 98,
    PLAYER_8F77_UNK_0xC_7 = 99,
    PLAYER_8F77_UNK_0xD_0 = 100,
    PLAYER_8F77_UNK_0xD_1 = 101,
    PLAYER_8F77_UNK_0xD_2 = 102,
    PLAYER_8F77_UNK_0xD_3 = 103,
    PLAYER_8F77_UNK_0xD_4 = 104,
    PLAYER_8F77_UNK_0xD_5 = 105,
    PLAYER_8F77_UNK_0xD_6 = 106,
    PLAYER_8F77_UNK_0xD_7 = 107,
    PLAYER_8F77_UNK_0xE_0 = 108,
    PLAYER_8F77_UNK_0xE_1 = 109,
    PLAYER_8F77_UNK_0xE_2 = 110,
    PLAYER_8F77_UNK_0xE_3 = 111,
    PLAYER_8F77_UNK_0xE_4 = 112,
    PLAYER_8F77_UNK_0xE_5 = 113,
    PLAYER_8F77_UNK_0xE_6 = 114,
    PLAYER_8F77_UNK_0xE_7 = 115,
    PLAYER_8F77_UNK_0xF_0 = 116,
    PLAYER_8F77_UNK_0xF_1 = 117,
    PLAYER_8F77_UNK_0xF_2 = 118,
    PLAYER_8F77_UNK_0xF_3 = 119,
    PLAYER_8F77_UNK_0xF_4 = 120,
    PLAYER_8F77_UNK_0xF_5 = 121,
    PLAYER_8F77_UNK_0xF_6 = 122,
    PLAYER_8F77_UNK_0xF_7 = 123,
    PLAYER_8F77_UNK_0x10_0 = 124,
    PLAYER_8F77_UNK_0x10_1 = 125,
    PLAYER_8F77_UNK_0x10_2 = 126,
    PLAYER_8F77_UNK_0x10_3 = 127,
    PLAYER_8F77_UNK_0x10_4 = 128,
    PLAYER_8F77_UNK_0x10_5 = 129,
    PLAYER_8F77_UNK_0x10_6 = 130,
    PLAYER_8F77_UNK_0x10_7 = 131,
    PLAYER_8F77_UNK_0x11_0 = 132,
    PLAYER_8F77_UNK_0x11_1 = 133,
    PLAYER_8F77_UNK_0x11_2 = 134, // 4 bits
    PLAYER_8F77_UNK_0x11_6 = 135,
    PLAYER_8F77_UNK_0x11_7 = 136,
    PLAYER_8F77_UNK_0x12_0 = 137,
    PLAYER_8F77_UNK_0x12_1 = 138, // 10 bits
    PLAYER_8F77_UNK_0x13_3 = 139, // 10 bits
    PLAYER_8F77_UNK_0x14_5 = 140, // 5 bits
    PLAYER_8F77_UNK_0x15_2 = 141, // 8 bits
    PLAYER_8F77_UNK_0x16_2 = 142, // 8 bits
    PLAYER_8F77_UNK_0x17_2 = 143, // 8 bits
    PLAYER_8F77_UNK_0x18_2 = 144, // 9 bits
    PLAYER_8F77_UNK_0x19_3 = 145, // 4 bits
    PLAYER_8F77_UNK_0x19_7 = 146, // 5 bits
    PLAYER_8F77_UNK_0x1A_4 = 147,
    PLAYER_8F77_UNK_0x1A_5 = 148,
    PLAYER_8F77_UNK_0x1A_6 = 149,
    PLAYER_8F77_UNK_0x1A_7 = 150,
    PLAYER_8F77_UNK_0x1B_0 = 151,
    PLAYER_8F77_UNK_0x1B_1 = 152,
    PLAYER_8F77_UNK_0x1B_2 = 153,
    PLAYER_8F77_UNK_0x1B_3 = 154,
    PLAYER_8F77_UNK_0x1B_4 = 155,
    PLAYER_8F77_UNK_0x1B_5 = 156,
    PLAYER_8F77_UNK_0x1B_6 = 157,
    PLAYER_8F77_UNK_0x1B_7 = 158,
    PLAYER_8F77_UNK_0x1C_0 = 159,
    PLAYER_8F77_UNK_0x1C_1 = 160,
    PLAYER_8F77_UNK_0x1C_2 = 161,
    PLAYER_8F77_UNK_0x1C_3 = 162,
    PLAYER_8F77_UNK_0x1C_4 = 163,
    PLAYER_8F77_UNK_0x1C_5 = 164,
    PLAYER_8F77_UNK_0x1C_6 = 165,
    PLAYER_8F77_UNK_0x1C_7 = 166,
    PLAYER_8F77_UNK_0x1D_0 = 167,
    PLAYER_8F77_UNK_0x1D_1 = 168,
    PLAYER_8F77_UNK_0x1D_2 = 169,
    PLAYER_8F77_UNK_0x1D_3 = 170,
    PLAYER_8F77_UNK_0x1D_4 = 171, // 10 bits
    PLAYER_8F77_UNK_0x1E_6 = 172,
    PLAYER_8F77_UNK_0x1E_7 = 173,
    PLAYER_8F77_UNK_0x1F_0 = 174,
    PLAYER_8F77_UNK_0x1F_1 = 175,
    PLAYER_8F77_UNK_0x1F_2 = 176,
    PLAYER_8F77_UNK_0x1F_3 = 177,
    PLAYER_8F77_UNK_0x1F_4 = 178,
    PLAYER_8F77_UNK_0x1F_5 = 179,
    PLAYER_8F77_UNK_0x1F_6 = 180,
    PLAYER_8F77_UNK_0x1F_7 = 181,
    PLAYER_8F77_UNK_0x20_0 = 182,
    PLAYER_8F77_UNK_0x20_1 = 183,
    PLAYER_8F77_UNK_0x20_2 = 184,
    PLAYER_8F77_UNK_0x20_3 = 185,
    PLAYER_8F77_UNK_0x20_4 = 186,
    PLAYER_8F77_UNK_0x20_5 = 187,
    PLAYER_8F77_NUM = 188,
};

#pragma pack(push, 1)
struct SvPlayerUnk8F77 {
    SvPlayerUnk8F77()
    {
        std::memset(static_cast<void*>(this), 0, sizeof(*this));
        Init();
    }
    // (game code, not decompiled yet)
    void Init(); // 0x002C0614
    // (names are ours, after SvPlayerFlags) the flag or the counter of the number (0xFFFFFFFF: no value ID) / a flag is
    // set or cleared (game code, not decompiled yet) (index: SvPlayerUnk8F77Id, passed as u32 like in the original)
    u32 GetValue(u32 index) const; // 0x0071E9A4
    void SetFlag(u32 index, bool value); // 0x002C1304

    /* 0x0000.0 */ u8 unk_0x0_0 : 1;
    /* 0x0000.1 */ u8 unk_0x0_1 : 1;
    /* 0x0000.2 */ u8 unk_0x0_2 : 1;
    /* 0x0000.3 */ u8 unk_0x0_3 : 1;
    /* 0x0000.4 */ u8 unk_0x0_4 : 1;
    /* 0x0000.5 */ u8 unk_0x0_5 : 1;
    /* 0x0000.6 */ u8 unk_0x0_6 : 1;
    /* 0x0000.7 */ u8 unk_0x0_7 : 1;
    /* 0x0001.0 */ u8 unk_0x1_0 : 1;
    /* 0x0001.1 */ u8 unk_0x1_1 : 1;
    /* 0x0001.2 */ u8 unk_0x1_2 : 1;
    /* 0x0001.3 */ u8 unk_0x1_3 : 1;
    /* 0x0001.4 */ u8 unk_0x1_4 : 1;
    /* 0x0001.5 */ u8 unk_0x1_5 : 1;
    /* 0x0001.6 */ u8 unk_0x1_6 : 1;
    /* 0x0001.7 */ u8 unk_0x1_7 : 1;
    /* 0x0002.0 */ u8 unk_0x2_0 : 1;
    /* 0x0002.1 */ u8 unk_0x2_1 : 1;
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
    /* 0x0004.0 */ u8 unk_0x4_0 : 1;
    /* 0x0004.1 */ u8 unk_0x4_1 : 1;
    /* 0x0004.2 */ u8 unk_0x4_2 : 1;
    /* 0x0004.3 */ u8 unk_0x4_3 : 1;
    /* 0x0004.4 */ u8 unk_0x4_4 : 1;
    /* 0x0004.5 */ u8 unk_0x4_5 : 1;
    /* 0x0004.6 */ u8 unk_0x4_6 : 1;
    /* 0x0004.7 */ u8 unk_0x4_7 : 1;
    /* 0x0005.0 */ u8 unk_0x5_0 : 1;
    /* 0x0005.1 */ u8 unk_0x5_1 : 1;
    /* 0x0005.2 */ u8 unk_0x5_2 : 1;
    /* 0x0005.3 */ u8 unk_0x5_3 : 1;
    /* 0x0005.4 */ u8 unk_0x5_4 : 1;
    /* 0x0005.5 */ u8 unk_0x5_5 : 1;
    /* 0x0005.6 */ u8 unk_0x5_6 : 1;
    /* 0x0005.7 */ u8 unk_0x5_7 : 1;
    /* 0x0006.0 */ u8 unk_0x6_0 : 1;
    /* 0x0006.1 */ u8 unk_0x6_1 : 1;
    /* 0x0006.2 */ u8 unk_0x6_2 : 1;
    /* 0x0006.3 */ u8 unk_0x6_3 : 1;
    /* 0x0006.4 */ u8 unk_0x6_4 : 1;
    /* 0x0006.5 */ u8 unk_0x6_5 : 1;
    /* 0x0006.6 */ u8 unk_0x6_6 : 1;
    /* 0x0006.7 */ u8 unk_0x6_7 : 1;
    /* 0x0007.0 */ u8 unk_0x7_0 : 5;
    /* 0x0007.5 */ u8 unk_0x7_5 : 1;
    /* 0x0007.6 */ u8 unk_0x7_6 : 1;
    /* 0x0007.7 */ u8 unk_0x7_7 : 1;
    /* 0x0008.0 */ u8 unk_0x8_0 : 1;
    /* 0x0008.1 */ u8 unk_0x8_1 : 1;
    /* 0x0008.2 */ u8 unk_0x8_2 : 1;
    /* 0x0008.3 */ u8 unk_0x8_3 : 1;
    /* 0x0008.4 */ u8 unk_0x8_4 : 1;
    /* 0x0008.5 */ u8 unk_0x8_5 : 1;
    /* 0x0008.6 */ u8 unk_0x8_6 : 1;
    /* 0x0008.7 */ u8 unk_0x8_7 : 1;
    /* 0x0009.0 */ u8 unk_0x9_0 : 1;
    /* 0x0009.1 */ u8 unk_0x9_1 : 1;
    /* 0x0009.2 */ u8 unk_0x9_2 : 1;
    /* 0x0009.3 */ u8 unk_0x9_3 : 1;
    /* 0x0009.4 */ u8 unk_0x9_4 : 1;
    /* 0x0009.5 */ u8 unk_0x9_5 : 1;
    /* 0x0009.6 */ u8 unk_0x9_6 : 1;
    /* 0x0009.7 */ u8 unk_0x9_7 : 1;
    /* 0x000A.0 */ u8 unk_0xA_0 : 1;
    /* 0x000A.1 */ u8 unk_0xA_1 : 1;
    /* 0x000A.2 */ u8 unk_0xA_2 : 1;
    /* 0x000A.3 */ u8 unk_0xA_3 : 1;
    /* 0x000A.4 */ u8 unk_0xA_4 : 1;
    /* 0x000A.5 */ u8 unk_0xA_5 : 1;
    /* 0x000A.6 */ u8 unk_0xA_6 : 1;
    /* 0x000A.7 */ u8 unk_0xA_7 : 1;
    /* 0x000B.0 */ u8 unk_0xB_0 : 1;
    /* 0x000B.1 */ u8 unk_0xB_1 : 1;
    /* 0x000B.2 */ u8 unk_0xB_2 : 1;
    /* 0x000B.3 */ u8 unk_0xB_3 : 1;
    /* 0x000B.4 */ u8 unk_0xB_4 : 1;
    /* 0x000B.5 */ u8 unk_0xB_5 : 1;
    /* 0x000B.6 */ u8 unk_0xB_6 : 1;
    /* 0x000B.7 */ u8 unk_0xB_7 : 1;
    /* 0x000C.0 */ u8 unk_0xC_0 : 1;
    /* 0x000C.1 */ u8 unk_0xC_1 : 1;
    /* 0x000C.2 */ u8 unk_0xC_2 : 1;
    /* 0x000C.3 */ u8 unk_0xC_3 : 1;
    /* 0x000C.4 */ u8 unk_0xC_4 : 1;
    /* 0x000C.5 */ u8 unk_0xC_5 : 1;
    /* 0x000C.6 */ u8 unk_0xC_6 : 1;
    /* 0x000C.7 */ u8 unk_0xC_7 : 1;
    /* 0x000D.0 */ u8 unk_0xD_0 : 1;
    /* 0x000D.1 */ u8 unk_0xD_1 : 1;
    /* 0x000D.2 */ u8 unk_0xD_2 : 1;
    /* 0x000D.3 */ u8 unk_0xD_3 : 1;
    /* 0x000D.4 */ u8 unk_0xD_4 : 1;
    /* 0x000D.5 */ u8 unk_0xD_5 : 1;
    /* 0x000D.6 */ u8 unk_0xD_6 : 1;
    /* 0x000D.7 */ u8 unk_0xD_7 : 1;
    /* 0x000E.0 */ u8 unk_0xE_0 : 1;
    /* 0x000E.1 */ u8 unk_0xE_1 : 1;
    /* 0x000E.2 */ u8 unk_0xE_2 : 1;
    /* 0x000E.3 */ u8 unk_0xE_3 : 1;
    /* 0x000E.4 */ u8 unk_0xE_4 : 1;
    /* 0x000E.5 */ u8 unk_0xE_5 : 1;
    /* 0x000E.6 */ u8 unk_0xE_6 : 1;
    /* 0x000E.7 */ u8 unk_0xE_7 : 1;
    /* 0x000F.0 */ u8 unk_0xF_0 : 1;
    /* 0x000F.1 */ u8 unk_0xF_1 : 1;
    /* 0x000F.2 */ u8 unk_0xF_2 : 1;
    /* 0x000F.3 */ u8 unk_0xF_3 : 1;
    /* 0x000F.4 */ u8 unk_0xF_4 : 1;
    /* 0x000F.5 */ u8 unk_0xF_5 : 1;
    /* 0x000F.6 */ u8 unk_0xF_6 : 1;
    /* 0x000F.7 */ u8 unk_0xF_7 : 1;
    /* 0x0010.0 */ u8 unk_0x10_0 : 1;
    /* 0x0010.1 */ u8 unk_0x10_1 : 1;
    /* 0x0010.2 */ u8 unk_0x10_2 : 1;
    /* 0x0010.3 */ u8 unk_0x10_3 : 1;
    /* 0x0010.4 */ u8 unk_0x10_4 : 1;
    /* 0x0010.5 */ u8 unk_0x10_5 : 1;
    /* 0x0010.6 */ u8 unk_0x10_6 : 1;
    /* 0x0010.7 */ u8 unk_0x10_7 : 1;
    /* 0x0011.0 */ u8 unk_0x11_0 : 1;
    /* 0x0011.1 */ u8 unk_0x11_1 : 1;
    /* 0x0011.2 */ u8 unk_0x11_2 : 4;
    /* 0x0011.6 */ u8 unk_0x11_6 : 1;
    /* 0x0011.7 */ u8 unk_0x11_7 : 1;
    /* 0x0012.0 */ u8 unk_0x12_0 : 1;
    /* 0x0012.1 */ u16 unk_0x12_1 : 10;
    /* 0x0013.3 */ u16 unk_0x13_3 : 10;
    /* 0x0014.5 */ u16 unk_0x14_5 : 5;
    /* 0x0015.2 */ u16 unk_0x15_2 : 8;
    /* 0x0016.2 */ u16 unk_0x16_2 : 8;
    /* 0x0017.2 */ u16 unk_0x17_2 : 8;
    /* 0x0018.2 */ u16 unk_0x18_2 : 9;
    /* 0x0019.3 */ u8 unk_0x19_3 : 4;
    /* 0x0019.7 */ u16 unk_0x19_7 : 5;
    /* 0x001A.4 */ u8 unk_0x1A_4 : 1;
    /* 0x001A.5 */ u8 unk_0x1A_5 : 1;
    /* 0x001A.6 */ u8 unk_0x1A_6 : 1;
    /* 0x001A.7 */ u8 unk_0x1A_7 : 1;
    /* 0x001B.0 */ u8 unk_0x1B_0 : 1;
    /* 0x001B.1 */ u8 unk_0x1B_1 : 1;
    /* 0x001B.2 */ u8 unk_0x1B_2 : 1;
    /* 0x001B.3 */ u8 unk_0x1B_3 : 1;
    /* 0x001B.4 */ u8 unk_0x1B_4 : 1;
    /* 0x001B.5 */ u8 unk_0x1B_5 : 1;
    /* 0x001B.6 */ u8 unk_0x1B_6 : 1;
    /* 0x001B.7 */ u8 unk_0x1B_7 : 1;
    /* 0x001C.0 */ u8 unk_0x1C_0 : 1;
    /* 0x001C.1 */ u8 unk_0x1C_1 : 1;
    /* 0x001C.2 */ u8 unk_0x1C_2 : 1;
    /* 0x001C.3 */ u8 unk_0x1C_3 : 1;
    /* 0x001C.4 */ u8 unk_0x1C_4 : 1;
    /* 0x001C.5 */ u8 unk_0x1C_5 : 1;
    /* 0x001C.6 */ u8 unk_0x1C_6 : 1;
    /* 0x001C.7 */ u8 unk_0x1C_7 : 1;
    /* 0x001D.0 */ u8 unk_0x1D_0 : 1;
    /* 0x001D.1 */ u8 unk_0x1D_1 : 1;
    /* 0x001D.2 */ u8 unk_0x1D_2 : 1;
    /* 0x001D.3 */ u8 unk_0x1D_3 : 1;
    /* 0x001D.4 */ u16 unk_0x1D_4 : 10;
    /* 0x001E.6 */ u8 unk_0x1E_6 : 1;
    /* 0x001E.7 */ u8 unk_0x1E_7 : 1;
    /* 0x001F.0 */ u8 unk_0x1F_0 : 1;
    /* 0x001F.1 */ u8 unk_0x1F_1 : 1;
    /* 0x001F.2 */ u8 unk_0x1F_2 : 1;
    /* 0x001F.3 */ u8 unk_0x1F_3 : 1;
    /* 0x001F.4 */ u8 unk_0x1F_4 : 1;
    /* 0x001F.5 */ u8 unk_0x1F_5 : 1;
    /* 0x001F.6 */ u8 unk_0x1F_6 : 1;
    /* 0x001F.7 */ u8 unk_0x1F_7 : 1;
    /* 0x0020.0 */ u8 unk_0x20_0 : 1;
    /* 0x0020.1 */ u8 unk_0x20_1 : 1;
    /* 0x0020.2 */ u8 unk_0x20_2 : 1;
    /* 0x0020.3 */ u8 unk_0x20_3 : 1;
    /* 0x0020.4 */ u8 unk_0x20_4 : 1;
    /* 0x0020.5 */ u8 unk_0x20_5 : 1;
    /* 0x0020.6 */ u8 unk_0x20_6 : 1; // no value ID
    /* 0x0020.7 */ u8 unk_0x20_7 : 1; // no value ID
    /* 0x0021.0 */ u8 unk_0x21_0 : 1; // no value ID
    /* 0x0021.1 */ u8 unk_0x21_1 : 1; // no value ID
    /* 0x0021.2 */ u8 unk_0x21_2 : 1; // no value ID
    /* 0x0021.3 */ u8 unk_0x21_3 : 1; // no value ID
    /* 0x0021.4 */ u8 unk_0x21_4 : 1; // no value ID
    /* 0x0021.5 */ u8 unk_0x21_5 : 1; // no value ID
    /* 0x0021.6 */ u8 unk_0x21_6 : 1; // no value ID
    /* 0x0021.7 */ u8 unk_0x21_7 : 1; // no value ID
};
#pragma pack(pop)
ASSERT_SIZE(SvPlayerUnk8F77, 0x22);

struct SvPlayerUnk8F99 {
    // (the byte is cleared, then the bits 0..2 one by one)
    SvPlayerUnk8F99()
    {
        value = 0;
        for (s32 i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                value &= ~1;
                break;
            case 1:
                value &= ~2;
                break;
            case 2:
                value &= ~4;
                break;
            }
        }
    }

    /* 0x0000 */ u8 value;
};
ASSERT_SIZE(SvPlayerUnk8F99, 0x1);

struct SvPlayerUnk8FD0 {
    // (game code, not decompiled yet) cleared
    SvPlayerUnk8FD0(); // 0x0024AB28

    // (copies in the shared area; names are ours) the value is in the list (never 0; the search stops at the first free
    // place) / the number of values before the first free place
    bool Contains(s64 value) const; // 0x00716468
    s32 GetCount() const; // 0x007164BC

    // (names are ours) SvStorageDataUnk14CB4::AddUnk208ToCurrentPlayer puts values here (not twice; when all are set,
    // the oldest is dropped); 0 is a free place
    /* 0x0000 */ SvS64 unk_0x0[100];
};
ASSERT_SIZE(SvPlayerUnk8FD0, 0x320);

struct SvPlayerUnk9604 {
    // (ARMCC's out-of-line implicit constructor: the letters are built)
    // (implicit) SvPlayerUnk9604(); // 0x00332ED8

    /* 0x0000 */ SvMail unk_0x0[5];
};
ASSERT_SIZE(SvPlayerUnk9604, 0xC80);

struct SvPlayerTownFruit {
    // (a copy of the empty item)
    SvPlayerTownFruit(); // 0x00304CF8

    /* 0x0000 */ SvFgName item;
};
ASSERT_SIZE(SvPlayerTownFruit, 0x4);

// the ten designs of a player and the order the design menus show them in (SvPlayer +0x2C, a copy in BsReturnSaveMgr;
// names are ours). The original has two copies of GetDesign each (an out-of-line one and one in the shared code).
struct SvPlayerDesigns {
    static const u32 NUM = 10;

    // (the designs are built)
    SvPlayerDesigns(); // 0x0020C5E0
    // the design of an index (the first one for an index of NUM or more)
    SvMyDesign* GetDesign(u32 index); // 0x0020C4C8
    const SvMyDesign* GetDesign(u32 index) const; // 0x0020C50C
    // the design of an index becomes a copy of src (false: no such index)
    bool SetDesign(u32 index, const SvMyDesign* src); // 0x0020C4E0
    // all flags isGuestDesign are cleared
    void ClearGuestDesignFlags(); // 0x0020C524
    // whether a design has the flag isGuestDesign
    bool HasGuestDesign() const; // 0x007133CC
    // every design becomes the template (kind 22) and the order becomes 0..9
    void Reset(); // 0x0020C570
    // the places a and b of the order change
    void SwapOrder(u32 a, u32 b); // 0x0020C5B4
    // the index of the design at a place of the order
    u8 GetOrderedIndex(u32 place) const; // 0x007133A0

    /* 0x0000 */ SvMyDesign patterns[NUM];
    /* 0x5460 */ u8 patternOrder[NUM]; // the indices of the designs in the order the menus show them
    /* 0x546A */ u16 pad_0x546A; // (always 0; SvMyDesign is word aligned in the original)
};
ASSERT_SIZE(SvPlayerDesigns, 0x546C);

// the first part of the player (checksum1 and the data it covers); the player constructor builds it first
// (name is ours)
struct SvPlayerUnk0 {
    // (game code, not decompiled yet)
    SvPlayerUnk0(); // 0x0020D1AC

    /* 0x0000 */ u32 checksum1; // Checksum of the first 0x6b84 of player data
    /* 0x0004 */ SvPlayerAppearance playerAppearance;
    /* 0x002C */ SvPlayerDesigns designs; // 10 Patterns and their order (the u16 at 0x5496 is its tail padding)
    /* 0x5498 */ SvPlayerMii playerMii;
    /* 0x5541 */ u8 pad_0x5541; // Not Verified: U8 Zero Padding; Always 0x00
    /* 0x5542 */ u16 pad_0x5542; // Not Verified: U16 Zero Padding; Always 0x0000
    /* 0x5544 */ SvPlayerMannequins mannequins; // (the constructor builds the four mannequins as one array)
    /* 0x55A6 */ SvPersonalId playerInfo;
    /* 0x55D4 */ u8 birthMonth;
    /* 0x55D5 */ u8 birthDay;
    /* 0x55D6 */ u16 yearRegistered;
    /* 0x55D8 */ u8 monthRegistered;
    /* 0x55D9 */ u8 dayRegistered;
    /* 0x55DA */ u16 pad_0x55DA; // Zero Padding; Always 0x0000
    /* 0x55DC */ SvPlayerBadges badges;
    /* 0x56C4 */ SvHhaEvaluation hhaHouse;
    /* 0x56F0 */ SvDreamAddress dreamCode;
    /* 0x56FC */ u32 pad_0x56FC;
    /* 0x5700 */ SvPlayerFlags playerFlags;
    /* 0x5734 */ u32 hasTpcPic;
    /* 0x5738 */ u8 tpcPic[0x1400];
    /* 0x6B38 */ char16 tpcText[0x21];
    /* 0x6B7A */ u8 townSlot; // bits 0-1: the slot of the player in its own town (0 = first player), stored so that copies (players of other towns in a network game) keep it; the player creation writes it, the census arrays are indexed with it (0x005C7ED8)
    /* 0x6B7B */ u8 unk_0x6B7B;
    /* 0x6B7C */ u32 unk_0x6B7C;
    /* 0x6B80 */ u32 unk_0x6B80;
    /* 0x6B84 */ u32 pad_0x6B84;
};
ASSERT_SIZE(SvPlayerUnk0, 0x6B88);

#pragma pack(push, 1)
struct SvPlayer : SvPlayerUnk0 {
    // (the members are built one after the other; the constructor of the save data builds it)
    SvPlayer(); // 0x006BEBB0
    // (a copy in the shared code; name is ours) the worn hat or accessory (SvPlayerOutfit::GetHat/GetAccessory) has the
    // bit 0x20 of ParamItemEntry::unk_0x1B[1] (asked by the flows when the player has a bee sting)
    bool HasHatOrAccessoryFlag20() const; // 0x00713404
    // (game code of dSvPlayer.cpp; names are ours) the debt from 0x0076E7CC / a value as the debt, the bit 0x10 of
    // unk_0x8F77[12] each / the Mii part (0x0058381C) / the bit of an item of the kind 44 / bells from Reese are
    // added / the bits of the kind 44 are cleared / the meow coupons get the value of the initiative / a bit below
    // 0x18F
    // the play time goes up (at most to the largest time); every full minute goes to SvAddActivity(SV_ACTIVITY_PLAY_MINUTES, minutes), the
    // seconds are collected over the calls (name is ours, after SvGardenData::AddPlaytime)
    void AddPlaytime(s64 time); // 0x006BD504
    void UpdateDebt(); // 0x006BD90C
    void SetDebt(u32 value); // 0x006BDB84
    // before / after the player is sent in a network game (0x005836A8 / 0x0058381C, JoinMgr) (names are ours)
    void PrepareSend(); // 0x006BD500
    void FinishSend(); // 0x006BD940
    void Func6BD9A0(const SvFgName& item); // 0x006BD9A0
    void AddBellsFromReese(u32 value); // 0x006BD9FC
    void Func6BDA0C(); // 0x006BDA0C
    void CollectInitiativeCoupons(); // 0x006BDB48
    // the initiatives of the player are updated (SvPlayerInitiative::Update; Thumb; name is ours)
    void UpdateInitiative(const nn::fnd::DateTimeParameters* date, u8 townSlot); // 0x001187CC
    void Func6BDBCC(u32 index); // 0x006BDBCC
    // when the player leaves the island (tested by the user): the pockets are sold, money at full value, the other
    // items at 1/80 of their price (fruit 1/400, see Func76A018; the held item unless IsRentalItem holds for it), the sum
    // goes to bankAmount (the ABD account), then the pockets are emptied; returns the sum
    s32 SellPocketsToBank(); // 0x006BDA24
    // each usual item of campgroundOrders is sent in a letter "Mail_SP_Autocamp" into the letter pool of the shared data, then
    // the remaining entries are moved to the front
    void SendCampgroundOrders(); // 0x006BDC0C
    // the size in the encyclopedia of an insect, fish or sea creature (0: none) / unk_0x8F28 goes up by a positive value
    // / the item and the value go into the first entry of campgroundOrders without a usual item / the first such entry is
    // cleared (false: none) / a bit of unk_0xA3E4 / of unk_0xA424 (not for 0xFFFF) / the bits of unk_0x8F3C are cleared
    // / unk_0x8D84 if Func76EE94 holds for the villager, else NULL
    u16 GetCreatureSize(const SvFgName& item) const; // 0x006BDE18
    void Func6BDF08(s32 value); // 0x006BDF08
    void AddCampgroundOrder(const SvFgName& item, u16 value); // 0x006BDF34
    bool HasFreeCampgroundOrder(); // 0x006BDFA0
    void Func6BE028(u32 index); // 0x006BE028
    void Func6BE05C(u32 index); // 0x006BE05C
    void Func6BE090(); // 0x006BE090
    SvPlayerUnk8D84* Func6BE0A0(const SvNpcRef* npc, s32 index); // 0x006BE0A0
    // the size of an insect, fish or sea creature becomes the one of the item (Func76981C) if it is larger / a new
    // random unk_0xA464 / the sizes of the encyclopedia are cleared / the player is created again (Clear first,
    // then Func20C8AC with the arguments, the town, the start values; the census of the town slot goes up by 10)
    void UpdateCreatureSize(const SvFgName& item); // 0x006BE0BC
    void Func6BE210(); // 0x006BE210
    void ClearCreatureSizes(); // 0x006BE254
    void InitializeNew(u32 a, u32 b, u32 c, const SvTownId* town, u32 townSlot); // 0x006BE2C4
    // the player is cleared and the parts get their start values (unk_0x8F2A becomes 2011, bunnyDayYear too unless
    // keepBunnyDayYear)
    void Clear(bool keepBunnyDayYear); // 0x006BE460
    // the debt goes down by a value (to 0 if it is smaller) / medals are added (up to 99999) / hasBeeSting and three
    // other flags are cleared (two of them only if PlayerSendStarMail/PlayerSendAnniversaryMail hold) / medals go down / the player is
    // taken over (Func20CBD8 and the parts with the arguments; letters with bit 7 of letterType are cleared, the
    // others go through Func6BC774)
    void PayDebt(u32 value); // 0x006BE8E8
    // the savings of the bank go up (at most 999,999,999) / down (the ATM; names are ours)
    void AddSavings(u32 value); // 0x00305B84
    void SubSavings(u32 value); // 0x00614804
    // the loan still to pay: 0 when the house upgrade is finished (copy in the common area, always called; name is ours)
    u32 GetDebt() const; // 0x0076F0E8
    void AddMedals(u32 value); // 0x006BE928
    // progress of a Badge of the player (SvPlayerInitiative::AddProgress; name is ours)
    void AddInitiativeProgress(u32 id, s32 value) { initiative.AddProgress(id, value); }
    // (a copy in the collection area; name is ours) debtAmount (unlike GetDebt also after the upgrade)
    u32 GetDebtAmount() const; // 0x0076E7C0
    // (open) only SvApplyGameStart: the bee sting is gone, the flags 0x20.3/0x18.3/0x26.7 are reset under conditions
    void Func6BE93C(); // 0x006BE93C
    void SubMedals(u32 value); // 0x006BE9E8
    void Func6BE9F4(const SvTownId* town, u32 b, u8 c); // 0x006BE9F4

    // (inline in dSvPlayer.cpp; name is ours) the size of an entry of the encyclopedia (0: none)
    u16 GetEncyclopediaSize(item::Kind kind, u32 index) const;

    // the checksum of the first part of the player (checksum1; names are ours, index and isLogged are not used)
    void UpdateChecksum1(u32 index); // 0x007136FC
    bool IsChecksum1Valid(u32 index, bool isLogged); // 0x00713724
    // both checksums (a copy in the shared area; name is ours)
    void UpdateChecksums(u32 index); // 0x0076F0B4

    // the flag of each mannequin the player has received (playerFlags) but owns no more (pockets, island box, dressers,
    // first layer of the rooms) is set
    void FindLostMannequins(void* rooms); // 0x002A7988 (name is ours)
    bool Func76EE94(const SvNpcRef* npc, s32 index); // 0x0076EE94
    // the letter of Blanca ("_SP_Mysterycat", the paper NAME_BUTTERFLY_PAPER, with NAME_PIC_OF_BLANCA) is sent to the player;
    // not sent: kept with kind 9 (called through the veneer 0x0030CCB0)
    void SendMysteryCatLetter(); // 0x005BC064

    /* 0x6B88 */ u32 checksum2;
    /* 0x6B8C */ SvEncValue bankAmount;
    /* 0x6B94 */ SvEncValue debtAmount;
    /* 0x6B9C */ SvEncValue medalAmount;
    /* 0x6BA4 */ SvEncValue bellsFromReeseAmount;
    /* 0x6BAC */ u32 pad_0x6BAC;
    /* 0x6BB0 */ SvS64 playtime;
    /* 0x6BB8 */ SvTownId townData2;
    /* 0x6BCE */ u16 pad_0x6BCE;
    /* 0x6BD0 */ SvPlayerInventory inventory;
    /* 0x6C20 */ SvPlayerUnlockedItems unlockedItems; // Game uses one big bitfield for items 'unlocked'. Bits correspond to item ids. Used for catalog, encyclopedia, etc
    /* 0x6F08 */ SvEncValue pocketMoney;
    /* 0x6F10 */ SvFgName islandBox[0x28];
    /* 0x6FB0 */ SvFgName islandInventory[0x10];
    /* 0x6FF0 */ u8 islandInventoryItemLocks[0x10]; // may be Padding also, needs testing
    /* 0x7000 */ SvFgName unk_0x7000;
    /* 0x7004 */ SvFgName unk_0x7004;
    /* 0x7008 */ SvMail letters[0xA];
    /* 0x8908 */ SvPlayerLetterTexts letterTexts;
    /* 0x89D0 */ SvEmoticons emotes; // Players Emotes (40 slots)
    /* 0x89F8 */ s8 emotePage; // 0xFF = Page 1, 0x00 = Page 2
    /* 0x89F9 */ u8 pad_0x89F9;
    /* 0x89FA */ SvPlayerUnk89FA spotpassDlcReceivedIds; // Not Verified; 0xFFFF is default, then 0xXXXX is ID of DLC recieved
    /* 0x8A3A */ u16 pad_0x8A3A;
    /* 0x8A3C */ SvPlayerSpecialMail specialMail;
    /* 0x8ABC */ u16 pad_0x8ABC;
    /* 0x8ABE */ SvHhaLyleFlags lyleFlag;
    /* 0x8ABF */ u8 hasDeductions; // Not 100% sure; something to do with items facing a wall, therefore deductions; Reads HouseUnk9 later in code
    /* 0x8AC0 */ u8 hhaAwardsUnlockedDupe;
    /* 0x8AC1 */ u8 goldExteriorsUnlockedDupe;
    /* 0x8AC2 */ u8 hhaUnk1;
    /* 0x8AC3 */ u8 hhaUnk2; // READU8(CurrentHouseTheme+1) | 0x80; Only When Exterior/Theme???
    /* 0x8AC4 */ SvPlayerActivity activity; // the counters of the week (research name: hhaUnk3)
    /* 0x8AE0 */ SvPlayerInitiative initiative;
    /* 0x8D1C */ SvPlayerMeowCoupons meowCouponData;
    /* 0x8D4C */ SvPlayerUnk8D4C unk_0x8D4C;
    /* 0x8D5C */ SvPlayerUnk8D5C unk_0x8D5C;
    /* 0x8D6C */ SvPlayerUnk8D6C unk_0x8D6C;
    /* 0x8D84 */ SvPlayerUnk8D84 unk_0x8D84;
    /* 0x8DFA */ SvPlayerUnk8DFA unk_0x8DFA;
    /* 0x8E08 */ SvPlayerUnk8E08 unk_0x8E08;
    /* 0x8EBE */ SvPlayerUnk8EBE filledWithFF; // (research name; the villager ids are 0xFFFF after the constructor)
    /* 0x8EE0 */ SvPlayerUnk8EE0 unk_0x8EE0;
    /* 0x8F0A */ SvFgName unk_0x8F0A;
    /* 0x8F0E */ SvFgName unk_0x8F0E;
    /* 0x8F12 */ SvTownId unk_0x8F12; // (cleared by the constructor)
    /* 0x8F28 */ u16 unk_0x8F28; // a counter up to 0xFFFF (Func6BDF08)
    /* 0x8F2A */ u16 unk_0x8F2A; // Set to 0x7DB in player ctor
    /* 0x8F2C */ u16 bunnyDayYear; // the year of the last Bunny Day things of the player (UpdateFieldDay); 2011 in the player ctor
    /* 0x8F2E */ SvDate unk_0x8F2E; // research name: UnknownDate / Does get set when Katrina tells lucky item
    /* 0x8F32 */ u8 unk_0x8F32[2];
    /* 0x8F34 */ u32 unk_0x8F34; // set to 0 by Clear
    /* 0x8F38 */ u32 unk_0x8F38; // set to 0 after a load (0x005CB274)
    /* 0x8F3C */ u8 unk_0x8F3C[0x32]; // a bit for each index below 0x18F (Func6BDBCC)
    /* 0x8F6E */ u8 unk_0x8F6E[9]; // a bit for each index below 67 of the items of the kind 44 (Func6BD9A0)
    /* 0x8F77 */ SvPlayerUnk8F77 unk_0x8F77; // ctor unsets every bit except in last byte in buffer, it only unsets bits 0 to 5
    /* 0x8F99 */ SvPlayerUnk8F99 unk_0x8F99; // Set to 0 in player ctor
    /* 0x8F9A */ u16 pad_0x8F9A;
    /* 0x8F9C */ u32 addedSongs[3]; // Bitfield for added songs
    /* 0x8FA8 */ SvFgName santaBagInv[0xA];
    /* 0x8FD0 */ SvPlayerUnk8FD0 unk_0x8FD0; // (cleared by the constructor)
    /* 0x92F0 */ SvFgName dressers[0xB4]; // Each dresser is 60 long
    /* 0x95C0 */ char16 bDayWish[0x22];
    /* 0x9604 */ SvPlayerUnk9604 unk_0x9604;
    /* 0xA284 */ u8 unk_0xA284[4];
    /* 0xA288 */ SvEncyclopediaSizes encyclopediaSizes;
    /* 0xA3E4 */ u8 unk_0xA3E4[0x40]; // a bit for each index below 512 (Func6BE028)
    /* 0xA424 */ u8 unk_0xA424[0x40]; // a bit for each index below 512 (Func6BE05C)
    /* 0xA464 */ s32 unk_0xA464; // a random value 0..4, another one than before (Func6BE210)
    /* 0xA468 */ SvCampgroundOrder campgroundOrders[3];
    /* 0xA47A */ SvPlayerTownFruit townFruit; // the fruit of the own town (ScStage copies it to the players; a guest plants with it)
    /* 0xA47E */ u16 pad_0xA47E;
};
#pragma pack(pop)
ASSERT_SIZE(SvPlayer, 0xA480);

// the four players of the town (name after libgarden)
struct SvPlayerData {
    // the player (NULL for an index of 4 or more)
    SvPlayer* Get(u32 index); // 0x002FB9EC (name is ours)
    // the checksums of the players / all of them are right (names are ours)
    void UpdateChecksums(); // 0x0071AE00
    bool AreChecksumsValid(bool isLogged); // 0x0071AE60
    // the player with a player id (IsSamePlayer: only the player part of a personal id is compared; NULL: none; name is
    // ours)
    SvPlayer* Find(const SvPlayerId* id); // 0x0071AC00
    // the number of players with a valid personal id (name is ours)
    u32 CountValid(); // 0x0071AC58
    // (game code, not decompiled yet; name is ours) the index of a player (4: none)
    u32 GetIndex(const SvPlayer* player); // 0x0030A1FC
    // (only ModuleTrain calls it; name is ours) a random player id (MakeRandomPlayerPid) that no valid player has
    u16 MakeUniquePid(); // 0x0071ACA0
    // (only ModuleVillage calls it; name is ours) the index of the first player without a valid personal id (4: none)
    u8 GetFreeIndex(); // 0x0071AD24
    // the first valid player whose flag SvPlayerFlags::playerSetNameAndTownName is set (NULL: none; name is ours)
    SvPlayer* FindFirstNamedPlayer(); // 0x0071AD8C
    // the initiatives of the players with a valid personal id are updated (no caller in code.bin; name is ours)
    void UpdateInitiatives(const nn::fnd::DateTimeParameters* date); // 0x0027ABB4

    /* 0x0000 */ SvPlayer players[4];
};
ASSERT_SIZE(SvPlayerData, 0x29200);

// (game code that the functions of the player call, not decompiled yet; names after the addresses)
u32 Func76E7CC(SvPlayer* player); // 0x0076E7CC
// (open) a player of the save data (starts like SvPlayerData::FindFirstNamedPlayer; the reaction menu on
// the amiibo Camera stage takes it, else the first player)
SvPlayer* Func27AC0C(SvPlayerData* players); // 0x0027AC0C
// the player of an index of the town (NULL: index >= 4)
SvPlayer* Func302030(SvPlayerData* players, u8 index); // 0x00302030
// (game code, not decompiled yet; name is ours) a random player id: 0x8000 | a random value below 0x8000
u16 MakeRandomPlayerPid(); // 0x0027AA1C
void Func58381C(SvPlayer* player); // 0x0058381C
void Func5836A8(SvPlayer* player); // 0x005836A8
// (open) the value of an item when the pockets are sold on leaving the island: KIND_MONEY at full value, the others
// price * priceMultiplier / 80 (fruit and KIND_MT_FRUIT a fifth of it, times the count), at least 1 when there is a price
s32 Func76A018(const SvFgName* item); // 0x0076A018
// (name is ours) the item is a rental tool (SvFgName::NAME_RENTAL_*: axe, net, rod, shovel, can, slingshot, toy hammer,
// wet suit; the wrapped bit 0x8000 is ignored)
bool IsRentalItem(const SvFgName* item); // 0x00769644
u8 Func61643C(const SvFgName& item); // 0x0061643C
void Func617740(s32* index, item::Kind* kind, s32 id); // 0x00617740
u16 Func76981C(const SvFgName& item); // 0x0076981C
void Func20C8AC(SvPlayer* player, u32 a, u32 b, u32 c, const SvTownId* town, u32 townSlot); // 0x0020C8AC
void Func24E2B4(SvEmoticons* emoticons); // 0x0024E2B4
void Func24CE14(SvPlayerSpecialMail* mail); // 0x0024CE14
// (the parts of the player when it is cleared, Clear)
void Func20CABC(SvPlayer* player); // 0x0020CABC
void Func5C7230(); // 0x005C7230
void Func24E2D0(SvEmoticons* emoticons); // 0x0024E2D0
void Func24CE90(SvPlayerSpecialMail* mail); // 0x0024CE90
void Func20C3D8(SvPlayerUnk8EE0* data); // 0x0020C3D8
void Func6CD8A4(SvFgName* dressers); // 0x006CD8A4
// (name is ours) points towards the mayor permit; false: none were added (before the name of the player is set, after
// the permit, or for none). Before Isabelle explained the permit only the points of the villagers count (at most 50),
// afterwards up to 100, the points of the villagers 2 more (isFromVillager: the villager code passes true)
bool AddPermitPoints(SvPlayer* player, s32 points, bool isFromVillager); // 0x00312558
// one point (an entry that sets the arguments and falls into AddPermitPoints; name is ours)
bool AddPermitPoint(SvPlayer* player); // 0x0031254C
void Func20CBD8(SvPlayer* player, const SvTownId* town, u32 b, u8 c); // 0x0020CBD8
void Func3238AC(SvPlayerInventory* inventory, u32 b); // 0x003238AC
void Func6CD8D0(SvFgName* dressers, u32 b); // 0x006CD8D0
// (src/Sv/dSvSantaBag.cpp; names are ours) the slot BsMenuMgr::s_SantaBagIndex of the bag is emptied (the index
// becomes -1) / all slots are emptied (the index -1) / (from ModuleWinter) the bag is emptied and gets the wished
// item (SvNpc::unk_0x8EA) of each villager, then 20 random pairs of the first slots (one per villager) are swapped
void SvRemoveSantaBagItem(SvFgName* bag); // 0x001B513C
void SvClearSantaBag(SvFgName* bag); // 0x001B5184
void SvFillSantaBag(SvFgName* bag); // 0x001B51E0
// (copies in the collection area; names are ours) the item of a slot (a usual item or one of SvFgName::Func769190; else,
// and for an invalid slot, the empty item) / the slot holds no such item / the item of the slot BsMenuMgr::s_SantaBagIndex
const SvFgName* SvGetSantaBagItem(const SvFgName* bag, u32 index); // 0x0070CB28
bool SvIsSantaBagSlotEmpty(const SvFgName* bag, u32 index); // 0x0070CA88
const SvFgName* SvGetSelectedSantaBagItem(const SvFgName* bag); // 0x0070CAD0
// (game code, not decompiled yet; names are ours) the dressers (three holders of six pages of ten items) and the secret
// storage (four holders of nine pages): the first empty slot of a page (-1: none) and an item is put into a slot (the
// item that was there is returned)
s32 Func76FE90(const SvFgName* dressers, u32 holder, u32 page); // 0x0076FE90
SvFgName Func6CD864(SvFgName* dressers, u32 holder, u32 page, u32 slot, const SvFgName* item); // 0x006CD864
s32 Func76FFE4(void* storage, u32 holder, u32 page); // 0x0076FFE4
struct SvSecretStorage;
void Func2D5004(SvFgName* islandBox, u32 b); // 0x002D5004
// (game code, not decompiled yet; names are ours) the island box of a player (islandBox, pages of ten items): an item
// (the empty item for an invalid one), the first empty slot of a page (-1: none) and an item is put into a slot (false:
// the item cannot be stored)
const SvFgName* Func720E88(const SvFgName* islandBox, u32 index); // 0x00720E88
s32 Func720DB4(const SvFgName* islandBox, u32 page); // 0x00720DB4
bool Func2D4FA4(SvFgName* islandBox, u32 index, const SvFgName& item); // 0x002D4FA4
struct SvSharedData;
void Func6CDB2C(void* data, u32 b); // 0x006CDB2C
void Func332E88(SvPlayerUnk9604* data, const SvTownId* town, SvPersonalId* player, u32 b); // 0x00332E88
// (game code, not decompiled yet; meaning unknown) an order of the Happy Home Showcase is added (false: the daily limit)
bool Func332DD4(SvPlayerUnk9604* data, const SvPersonalId* player, const SvFgName* item); // 0x00332DD4
void Func6BC774(SvMail* mail, const SvTownId* town, SvPersonalId* player, u32 b); // 0x006BC774
void Func24DD34(SvPlayerSpecialMail* mail); // 0x0024DD34
// (checks of a player for the initiative 32, AcPlayer::EndInitialize: the first reads the date and +0x55BA, the second
// the outfit, the third the inventory; NULL is passed to the second and third without a player)
bool Func23DF58(SvPlayer* player); // 0x0023DF58
bool Func23E810(SvPlayer* player); // 0x0023E810
bool Func23E79C(SvPlayer* player); // 0x0023E79C

// (src/anonymous/dSvPlayer.cpp) the letters of the Happy Home Designer import of the player at the day change (called
// for each player with a valid personal id; index: its number 0..3; only the player is read)
void Func6BD5A8(SvPlayer* player, s32 days, const nn::fnd::DateTimeParameters* today, u32 index); // 0x006BD5A8

