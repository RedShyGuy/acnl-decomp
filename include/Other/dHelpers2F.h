#pragma once

#include "decomp.h"
#include "Sv/dSvPersonalId.h"
#include "field/dFieldTypes.h"
#include "sead/seadCheckedArray.h"

// Game helpers of the area 0x2F.. (names are ours unless noted).

struct SvCensus;
struct SvFgBlock;
struct SvFgName;
struct SvLostAndFound;
struct SvMail;
struct SvNpc;
struct SvNpcRef;
struct SvTownDayInfo;
struct NpcNmlRecord;

// 1 while the day change runs during play (g_IsDayChangeWhilePlaying)
bool IsDayChangeWhilePlaying(); // 0x002FBA30

// (game code, not decompiled yet; names are ours) the item of a slot of the lost and found (empty for a slot with a
// value) / the letter into the first free place of a mailbox of ten letters (false: no free place) / a value of a
// structure from the byte table 0x0088D62E (0 for no structure; like Func3149CC)
const SvFgName* GetLostAndFoundItem(const SvLostAndFound* lostAndFound, u32 index); // 0x0070C294
bool AddMailboxLetter(SvMail* letters, const SvMail* mail); // 0x002C0468
s8 Func314A90(u8 structure); // 0x00314A90

// (Thumb) a turnip of the town becomes a spoiled turnip (item function of ForEachTownItem/ForEachIslandItem)
void SpoilTownTurnip(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z, s32 blockX, s32 blockZ); // 0x0010613C (Thumb)

// the evaluation of the town (Func2FAF88; all names are ours): the ranks are 0 (best) .. 3; the overall rank 0..4
struct TownEvaluation {
    enum TreeState : u8 {
        TREE_STATE_OK = 0,
        TREE_STATE_TOO_FEW = 1,  // fewer than 110 grown trees
        TREE_STATE_TOO_MANY = 2, // more than 200 grown trees
    };

    /* 0x00 */ u8 overallRank;
    /* 0x01 */ u8 itemRank;      // weeds, items lying around, trash and rafflesias
    /* 0x02 */ u8 rankC;         // the structures after Func314A90
    /* 0x03 */ u8 rankB;         // the trees, the flowers and the structures after Func3149CC
    /* 0x04 */ u8 treeState;     // TreeState
    /* 0x05 */ u8 pad_0x5[3];
    /* 0x08 */ s32 itemScore;
    /* 0x0C */ s32 scoreC;
    /* 0x10 */ s32 scoreB;
};
ASSERT_SIZE(TownEvaluation, 0x14);

// (UnknownA85270 and g_UnknownA85270 0x00A85270 are in Sv/dSvProcExtern.h)

// (in the villager manager of the game at 0x00A83B90, not decompiled yet) the records of the villagers on the field (at
// +200) and a villager index (at +2040, written by Func2FE520)
extern NpcNmlRecord g_NpcNmlRecords[10];
// (in the villager manager 0x00A83B90 +0x7B8, meaning unknown) eleven ids (Func51D8B4)
extern sead::CheckedArray<u16, 11> g_UnknownA84348;
extern s32 g_UnknownA84388;
// (in the villager manager 0x00A83B90 +0x80F, meaning unknown; cleared by Func51D8B4)
extern u8 g_UnknownA8439F;
// (A83B90+0x7FC: a random value of the villager manager, Func51DE78)
extern s32 g_UnknownA8438C;

// the flower genes of the 14 first furniture items of the 88 bytes from the shirt of a villager (SvNpc::shirt: shirt,
// song, wallpaper, carpet, umbrella, furniture[16], ...; SvFgName::InitFlowerGenes on furniture[0..13])
void InitFurnitureFlowerGenes(SvFgName* shirt); // 0x002FA3D8
// a word is set (callers: Thumb 0x1039FA, 0x118380; meaning unknown)
void Func2FAE94(u32* word, u32 value); // 0x002FAE94
// the umbrella of a villager (SvNpc::umbrella; falls into the copy constructor of SvFgName)
SvFgName GetNpcUmbrella(const SvNpc* npc); // 0x002FC9B8
// (the ordinance setters 0x002FB98C..0x002FB9D4 are SvTownFlags::Set*Ordinance, Sv/dSvTownFlags.h)
// the town is evaluated (object: a TownEvaluation; Func2FAF88 is declared in Sv/dSvDayChange.h)
// the turnips of the town, the islands, the players (inventory, island box, dressers, secret storage), the houses and
// the museum rooms and the lost and found spoil (become NAME_SPOILED_TURNIPS)
void SpoilAllTurnips(); // 0x002FB714 (Thumb)
// (SvFgName::GetPerfectFruitCount 0x002FE724 and the census values of the fruits SvCensus::AddPerfectFruitGrownTotal /
// AddFruitGrownTotal / AddFruitsGrownOnTheBeachTotal 0x002FE758.. are declared in Sv/dSvFgName.h and Sv/dSvCensus.h)
// none of the two units north of a unit has the attribute FIELD_ATTRIBUTE_UNKNOWN_03 (tested twice in the original)
// and the attribute of the unit has GetAttribute95EB3C 0
bool Func2FE848(s32 x, s32 z, FieldName field); // 0x002FE848
// the item (without bit 15) is one of the ten grown fruit trees (apple .. persimmon)
bool IsGrownFruitTree(const SvFgName* item); // 0x002FF5E8
