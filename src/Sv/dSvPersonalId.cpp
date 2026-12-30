#include "Sv/dSvPersonalId.h"

#include <string.h>

#include "Sv/dSvNpcRef.h"
#include "netgame/dGameFunctions.h"
#include "nn/cfg/CTR/CTR_Api.h"
#include "script/dCmpEngine.h"
#include "script/dScriptExtern.h"
#include "script/dWordCPtr.h"
#include "script/dWordFix.h"
#include "script/dWordPtrSv.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Item/item_Api.h"
#include "Other/dCatalogList.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvFgName.h"
#include "decomp.h"
#include "nn/cfg/CTR/cfg_Types.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"

// 0x0076D6F0 (name is ours)
bool SvTownId::IsValid() const
{
    return tid != 0;
}

// 0x002FBE08 (name is ours)
bool SvPersonalId::IsValid() const
{
    if (playerData.pid != 0 && townData.IsValid()) {
        return true;
    }
    return false;
}

namespace {
// (inline) the town id is cleared and gets the name (the name is copied and then cut with the word functions)
inline void SetTownName(SvTownId* town, const char16* name)
{
    std::memset(town->dataTownName, 0, sizeof(town->dataTownName));
    town->tid = 0;
    town->region = 10;
    town->unk_0x15 = 0;
    std::memcpy(town->dataTownName, name, sizeof(town->dataTownName));
    const script::WordCPtr source(name, 9);
    script::WordPtrSv word(town->dataTownName, 9);
    static_cast<script::IWord&>(word).Copy(source);
}
} // namespace

// 0x006BC944 (name is ours)
void MakeTownId(SvTownId* town, const char16* name, u32 region)
{
    SetTownName(town, name);
    town->tid = 0xFFFF;
    town->region = region;
}

// 0x006BCA08 (name is ours)
void MakeNewTownId(SvTownId* town, const char16* name, u32 region)
{
    const u16 tid = GetRandom(0x7FFF) | 0x8000;
    SetTownName(town, name);
    town->tid = tid;
    town->region = region;
}

// 0x006BCADC (name is ours)
void MakeTownId(SvTownId* town, const char16* name, u16 tid, u32 region)
{
    SetTownName(town, name);
    town->tid = tid;
    town->region = region;
}

// 0x001B5048 (name is ours)
void netgame::AssignPersonalId(SvPersonalId* id, const SvPersonalId* other)
{
    std::memcpy(id, other, sizeof(SvPersonalId));
}

// 0x001B5050 (name is ours)
void netgame::MakePersonalId(SvPersonalId* id, const char16* name, u16 playerId, u32 gender, const SvTownId* town)
{
    id->playerData.pid = playerId;
    {
        const script::WordCPtr source(name, 9);
        script::WordPtrSv word(id->playerData.playerName, 9);
        static_cast<script::IWord&>(word).Copy(source);
    }
    id->playerData.gender = gender;
    id->playerData.pad_0x15 = 0;
    if (town != NULL) {
        id->townData.AssignTownId(town);
    }
}

// 0x001B50DC (name is ours)
void AssignPersonalIdTown(SvPersonalId* id, const SvTownId* town)
{
    id->townData = *town;
    nn::cfg::CTR::SimpleAddressId address;
    nn::cfg::CTR::GetSimpleAddressId(&address);
    id->tpcCountry = address.id >> 24;
    id->tpcCounty = address.id >> 16;
}

// 0x00305A94 (name is ours)
void ClearTownId(SvTownId* town)
{
    std::memset(town->dataTownName, 0, sizeof(town->dataTownName));
    town->tid = 0;
    town->region = 10;
    town->unk_0x15 = 0;
}

// 0x003053D4 (name is ours)
void ClearPersonalId(SvPersonalId* id)
{
    id->playerData.pid = 0;
    std::memset(id->playerData.playerName, 0, sizeof(id->playerData.playerName));
    id->playerData.gender = 0;
    id->playerData.pad_0x15 = 0;
    ClearTownId(&id->townData);
    id->tpcCountry = 0;
    id->tpcCounty = 0;
}

// 0x007137D8
bool IsSamePlayerName(const char16* name, const char16* other)
{
    script::WordFix<9> word;
    MakePlayerName(&word, name, 0);
    script::WordFix<9> otherWord;
    MakePlayerName(&otherWord, other, 0);
    return script::IsEqualWord(&word, &otherWord);
}

// 0x00311B44
bool IsSamePlayer(const SvPlayerId* id, const SvPlayerId* other)
{
    return id->pid == other->pid && (id->gender & 1) == (other->gender & 1) &&
           IsSamePlayerName(id->playerName, other->playerName);
}

// 0x002FF684
bool IsSameTownId(const SvTownId* town, const SvTownId* other)
{
    return town->tid == other->tid && town->region == other->region &&
           std::memcmp(town->dataTownName, other->dataTownName, sizeof(town->dataTownName)) == 0;
}

// 0x0030208C
u16 SvNpcRef::GetVillagerId() const
{
    return villagerId;
}

namespace {
const u32 PRESENT_PERSONALITY_NUM = 8;

const u32 PRESENT_ROW_NUM = 10;

// the kind of present (the cases of Func166CE8; names are ours) of a personality and a row
// 0x0088FCC0
const u32 s_PresentKinds[PRESENT_PERSONALITY_NUM][PRESENT_ROW_NUM] = {
    {1, 1, 15, 0, 22, 22, 15, 23, 0, 22},   {15, 25, 29, 27, 22, 1, 1, 22, 2, 22},
    {1, 15, 4, 34, 22, 7, 10, 28, 32, 2},   {16, 35, 36, 37, 38, 0, 12, 6, 42, 42},
    {22, 21, 30, 23, 4, 2, 5, 1, 31, 34},   {22, 15, 1, 31, 33, 1, 24, 23, 22, 15},
    {16, 35, 36, 38, 39, 18, 3, 12, 9, 13}, {26, 40, 19, 8, 39, 11, 20, 41, 14, 17},
};

// (inline) only the items below the price (and with a price) stay
inline void KeepPriceRange(SvFgNameSet* set, u32 priceBelow)
{
    set->KeepPriceBelow(priceBelow);
    set->KeepPriceAtLeast(1);
}

// (inline) the clothes of the sex and those of both sexes, only the tops of the clothes group (the personalities 4 and
// 5 send these instead of other tops)
inline void AddTopsOfSex(SvFgNameSet* set, u32 sex)
{
    set->AddOfClothesSex(sex);
    set->AddOfClothesSex(2);
    set->KeepKind(item::KIND_TOPS);
    set->Func302A90(item::GROUP_CLOTHES);
}

// (inline) the tops of the clothes group (or AddTopsOfSex for the personalities 4 and 5)
inline void AddPresentTops(SvFgNameSet* set, u32 personality, u32 sex)
{
    if (personality == 4 || personality == 5) {
        AddTopsOfSex(set, sex);
    } else {
        set->AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, false);
    }
}

// (inline) an item is added to the set
inline void AddPresentItem(SvFgNameSet* set, SvFgName::Name name)
{
    SvFgName item(static_cast<SvFgName::ID>(name));
    set->Func302F80(&item);
}

// (inline) an item is taken out of the set
inline void RemovePresentItem(SvFgNameSet* set, SvFgName::Name name)
{
    SvFgName item(static_cast<SvFgName::ID>(name));
    set->RemoveFgName(&item);
}
} // namespace

// 0x00166CE8
SvFgName SvPersonalId::Func166CE8(u32 personality, u32 row, const SvFgName* paper) const
{
    if (personality >= PRESENT_PERSONALITY_NUM || row >= PRESENT_ROW_NUM) {
        return SvFgName::s_Empty;
    }
    const u32 sex = ~playerData.gender & 1;
    SvFgNameSet set;
    switch (s_PresentKinds[personality][row]) {
    case 0:
        set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_0, false);
        KeepPriceRange(&set, 2001);
        break;
    case 1:
        set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_1, false);
        set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_2, false);
        KeepPriceRange(&set, 2001);
        break;
    case 2:
        set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_3, false);
        KeepPriceRange(&set, 2001);
        break;
    case 3:
        set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_BY_SHARE, false);
        KeepPriceRange(&set, 2001);
        break;
    case 4:
        // (the original skips the types 1..4 in a loop from 1)
        for (u32 type = 5; type < 14; type++) {
            set.AddTownFurniture(type, SvFgNameSet::PICK_RANK_1);
            set.AddTownFurniture(type, SvFgNameSet::PICK_RANK_2);
        }
        KeepPriceRange(&set, 2001);
        break;
    case 5:
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_1, false, false, true, true);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_2, false, false, true, true);
        KeepPriceRange(&set, 2001);
        break;
    case 6:
        set.AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_RANK_0, false);
        KeepPriceRange(&set, 2001);
        break;
    case 7:
        set.AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_RANK_1, false);
        set.AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_RANK_2, false);
        KeepPriceRange(&set, 2001);
        break;
    case 8:
        set.AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_RANK_1, false);
        set.AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_RANK_2, false);
        KeepPriceRange(&set, 1201);
        break;
    case 9:
        set.AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_BY_SHARE, false);
        KeepPriceRange(&set, 2001);
        break;
    case 10:
        set.AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_RANK_1, false);
        set.AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_RANK_2, false);
        KeepPriceRange(&set, 2001);
        break;
    case 11:
        set.AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_RANK_1, false);
        set.AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_RANK_2, false);
        KeepPriceRange(&set, 1201);
        break;
    case 12:
        set.AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_BY_SHARE, false);
        KeepPriceRange(&set, 2001);
        break;
    case 13:
        set.AddInteriorOfPick(SvFgNameSet::PICK_BY_SHARE, false, true, true, true);
        KeepPriceRange(&set, 2001);
        break;
    case 14:
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_1, false, true, true, true);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_2, false, true, true, true);
        KeepPriceRange(&set, 1201);
        break;
    case 15:
        AddPresentTops(&set, personality, sex);
        KeepPriceRange(&set, 501);
        break;
    case 16:
        set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, false);
        set.KeepClothesSex(2);
        KeepPriceRange(&set, 501);
        break;
    case 17:
        set.AddOfClothesType(1);
        set.KeepKind(item::KIND_TOPS);
        set.Func302A90(item::GROUP_CLOTHES);
        set.KeepClothesSex(2);
        KeepPriceRange(&set, 701);
        break;
    case 18:
        if (Func5666E4() < 0.5f) {
            set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, false);
            set.KeepParamKind(item::PARAM_KIND_TOPS_SLEEVELESS);
        } else {
            set.AddOfKind(item::KIND_ONE_PIECE_OUTFIT, item::GROUP_CLOTHES, false);
            set.KeepParamKind(item::PARAM_KIND_DRESS_SLEEVELESS);
        }
        KeepPriceRange(&set, 501);
        break;
    case 19:
        set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, false);
        set.KeepColor(2);
        KeepPriceRange(&set, 701);
        break;
    case 20:
        set.AddOfClothesPattern(3);
        set.AddOfClothesPattern(4);
        set.AddOfClothesPattern(5);
        set.Func302A90(item::GROUP_CLOTHES);
        KeepPriceRange(&set, 701);
        break;
    case 21:
        AddPresentTops(&set, personality, sex);
        set.KeepPriceBelow(501);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_0, false, true, true, true);
        KeepPriceRange(&set, 2001);
        break;
    case 22:
        AddPresentTops(&set, personality, sex);
        set.KeepPriceBelow(501);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_1, false, true, true, true);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_2, false, true, true, true);
        KeepPriceRange(&set, 2001);
        break;
    case 23:
        AddPresentTops(&set, personality, sex);
        set.KeepPriceBelow(501);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_3, false, true, true, true);
        KeepPriceRange(&set, 2001);
        break;
    case 24:
        AddPresentTops(&set, personality, sex);
        set.KeepPriceBelow(501);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_1, false, true, true, true);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_2, false, true, true, true);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_3, false, true, true, true);
        KeepPriceRange(&set, 2001);
        break;
    case 25:
        AddPresentItem(&set, SvFgName::NAME_MAMA_BEAR);
        AddPresentItem(&set, SvFgName::NAME_BABY_BEAR);
        AddPresentItem(&set, SvFgName::NAME_MAMA_PANDA);
        AddPresentItem(&set, SvFgName::NAME_BABY_PANDA);
        break;
    case 26:
        set.AddOfCategory(8);
        set.KeepByte15(2);
        break;
    case 27:
        AddPresentItem(&set, SvFgName::NAME_LUCKY_CAT);
        AddPresentItem(&set, SvFgName::NAME_PAPER_TIGER);
        AddPresentItem(&set, SvFgName::NAME_LUCKY_FROG);
        break;
    case 28:
        AddPresentItem(&set, SvFgName::NAME_GIANT_DHARMA);
        AddPresentItem(&set, SvFgName::NAME_DHARMA);
        AddPresentItem(&set, SvFgName::NAME_MINI_DHARMA);
        break;
    case 29:
        AddPresentItem(&set, SvFgName::NAME_APPLE);
        AddPresentItem(&set, SvFgName::NAME_ORANGE);
        AddPresentItem(&set, SvFgName::NAME_PEAR);
        AddPresentItem(&set, SvFgName::NAME_PEACH);
        AddPresentItem(&set, SvFgName::NAME_CHERRY);
        break;
    case 30:
        set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_UNKNOWN_28, false);
        set.KeepPriceBelow(2001);
        set.AddOfKind(item::KIND_SEED, item::GROUP_FLOWER_BAGS, false);
        set.Func302978(item::KIND_SEEDLING);
        set.AddOfKind(item::KIND_SEEDLING_BUSH, item::GROUP_BUSH_SHOOTS, false);
        break;
    case 31:
        set.AddOfKind(item::KIND_CAP, item::GROUP_UNKNOWN_45, false);
        set.AddOfKind(item::KIND_ACCE, item::GROUP_UNKNOWN_45, false);
        set.AddOfKind(item::KIND_UMBRELLA, item::GROUP_UNKNOWN_45, false);
        KeepPriceRange(&set, 401);
        break;
    case 32:
        set.AddOfKind(item::KIND_CAP, item::GROUP_UNKNOWN_45, false);
        KeepPriceRange(&set, 401);
        break;
    case 33:
        set.AddOfKind(item::KIND_CAP, item::GROUP_UNKNOWN_45, false);
        set.AddOfKind(item::KIND_ACCE, item::GROUP_UNKNOWN_45, false);
        set.AddOfKind(item::KIND_UMBRELLA, item::GROUP_UNKNOWN_45, false);
        set.KeepPriceBelow(401);
        set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_1, false);
        set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_2, false);
        KeepPriceRange(&set, 2001);
        break;
    case 34:
        // letter paper other than the paper of the letter
        set.Func302978(item::KIND_PAPER);
        set.KeepFunc749288(true);
        RemovePresentItem(&set, SvFgName::NAME_SNOWY_PAPER);
        RemovePresentItem(&set, SvFgName::NAME_FIREWORKS_PAPER);
        RemovePresentItem(&set, SvFgName::NAME_PETAL_PAPER);
        set.RemoveFgName(paper);
        break;
    case 35:
        set.AddOfClothesType(11);
        set.Func302A90(item::GROUP_UNKNOWN_45);
        KeepPriceRange(&set, 1001);
        break;
    case 36:
        set.AddOfClothesType(3);
        set.Func302A90(item::GROUP_UNKNOWN_45);
        KeepPriceRange(&set, 801);
        break;
    case 37:
        set.AddOfKind(item::KIND_SHOES, item::GROUP_KICKS, false);
        KeepPriceRange(&set, 801);
        break;
    case 38:
        set.AddOfKind(item::KIND_BOTTOMS, item::GROUP_CLOTHES, false);
        KeepPriceRange(&set, 801);
        break;
    case 39:
        set.AddOfKind(item::KIND_SOCKS, item::GROUP_KICKS, false);
        KeepPriceRange(&set, 801);
        break;
    case 40:
        AddPresentItem(&set, SvFgName::NAME_ORANGE_LILIES_2951);
        AddPresentItem(&set, SvFgName::NAME_PINK_LILIES_2952);
        AddPresentItem(&set, SvFgName::NAME_ORANGE_ROSES_2946);
        AddPresentItem(&set, SvFgName::NAME_PINK_ROSES_2945);
        AddPresentItem(&set, SvFgName::NAME_ORANGE_COSMOS_2940);
        AddPresentItem(&set, SvFgName::NAME_PINK_COSMOS_293F);
        AddPresentItem(&set, SvFgName::NAME_ORANGE_TULIPS_2935);
        AddPresentItem(&set, SvFgName::NAME_PINK_TULIPS_2932);
        break;
    case 41:
        set.AddTownFurniture(0, 1);
        KeepPriceRange(&set, 2001);
        break;
    case 42:
        set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, false);
        set.KeepPriceBelow(501);
        set.AddOfClothesTypeAndGroup(11, item::GROUP_UNKNOWN_45);
        set.Func302978(item::KIND_BOTTOMS);
        set.KeepPriceBelow(801);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_1, false, true, true, true);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_2, false, true, true, true);
        KeepPriceRange(&set, 2001);
        break;
    }
    return set.PickFgName();
}

// 0x002FEBC4 (name is ours)
bool SvPersonalId::IsSamePersonalId(const SvPersonalId* other) const
{
    return playerData.pid == other->playerData.pid &&
           (playerData.gender & 1) == (other->playerData.gender & 1) &&
           IsSamePlayerName(playerData.playerName, other->playerData.playerName) &&
           townData.tid == other->townData.tid && townData.region == other->townData.region &&
           std::memcmp(townData.dataTownName, other->townData.dataTownName, sizeof(townData.dataTownName)) == 0;
}

// 0x003087CC (name is ours)
script::WordFix<9> SvPlayerId::GetPlayerNameWord() const
{
    script::WordFix<9> word;
    MakePlayerName(&word, playerName, gender & 1);
    return word;
}

// 0x0030F69C (name is ours)
void SvTownId::AssignTownId(const SvTownId* other)
{
    *this = *other;
}

namespace netgame {
// 0x0027AA48
void ClearPlayerId(SvPlayerId* id)
{
    std::memset(id, 0, sizeof(*id));
}
} // namespace netgame

// 0x0070CA80 (name is ours)
u32 HashPersonalId(const SvPersonalId* id)
{
    return CalcCrc32(id, sizeof(SvPersonalId));
}

// 0x00313AE0 (name is ours)
u32 HashTownId(const SvTownId* town)
{
    return CalcCrc32(town, sizeof(SvTownId));
}

// 0x0071ABF0
bool SvPlayerId::IsValid() const
{
    return pid != 0;
}

// 0x001B5138
SvPersonalId::SvPersonalId()
{
    // empty (in the original too)
}
