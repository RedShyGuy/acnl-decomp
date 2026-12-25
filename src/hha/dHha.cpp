#include "hha/dHha.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Ac/dAcFtr.h"
#include "Ac/dAcNpcSpHonmaExtern.h"
#include "Bs/dBsMenuItemExtern.h"
#include "field/dFdInfo.h"
#include "field/field_Extern.h"
#include "ftr/dFtrApi.h"
#include "Item/item_Api.h"
#include "netgame/dGameFunctions.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "decomp.h"
#include "Other/dCatalogList.h"
#include "Sv/dSvTown.h"
#include "Npc/dNpcVillager.h"
#include "Npc/dNpcFeeling.h"

// The globals of the file (names are ours; one base literal 0x00953C14 in the original). The static initializer builds
// the unused f32, the feng shui counts of the players and the three totals.
// 0x0078BB28 (static initializer)

namespace hha {

// 0x00953C14
s32 g_LetterPoints;
// (FdInfo::UNIT_WORLD_SIZE_XF / 5, through u16; nothing in code.bin reads it, like g_Unknown95D36C of dSvProc.cpp)
// 0x00953C1C
f32 g_Unknown953C1C = static_cast<u16>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f);
// the maximum, the sum and the average of the feng shui counts of the players (UpdateFengShuiTotals)
// 0x00953C26
FengShuiCounts g_FengShuiMax;
// 0x00953C2C
FengShuiCounts g_FengShuiSum;
// 0x00953C32
FengShuiCounts g_FengShuiAverage;
// the awards of the academy in the order of their letters (SvHhaEvaluation::hhaAwardsUnlocked/hhaAwardsReceived)
// 0x00953C38
u16 g_AwardItems[8] = {
    SvFgName::NAME_HHA_TEE,           SvFgName::NAME_HHA_PENNANT,      SvFgName::NAME_HHA_JACKET,
    SvFgName::NAME_SILVER_HHA_PLAQUE, SvFgName::NAME_GOLD_HHA_PLAQUE,  SvFgName::NAME_SILVER_HHA_TROPHY,
    SvFgName::NAME_GOLD_HHA_TROPHY,   SvFgName::NAME_GOLD_HOUSE_MODEL,
};
// the feng shui counts of the players
// 0x00A15B30
FengShuiCounts g_FengShuiCounts[4];

namespace {

// the units of the two layers of a room (layer 0: the floor, layer 1: on the furniture)
const s32 FLOOR_UNITS = 10;
const s32 TABLE_UNITS = 8;
// a room needs this many items for the color and theme rules
const u32 MIN_ITEMS = 8;
// the series the series rule checks and the series of the sets (the furniture and the fossils)
const u8 SERIES_LAST = 36;
const u8 SET_SERIES_FIRST = 48;
const u8 SET_SERIES_LAST = 100;
// the bits of the five necessity categories (seats, dressers, wardrobes, tables, beds; EvaluateNecessities)
const u8 NECESSITIES_ALL = (1 << item::FTR_CATEGORY_SEATS) | (1 << item::FTR_CATEGORY_DRESSERS) |
                           (1 << item::FTR_CATEGORY_WARDROBES) | (1 << item::FTR_CATEGORY_TABLES) |
                           (1 << item::FTR_CATEGORY_BEDS);
// the series "none" of STR_Item_series (no series for the necessities rule)
const u8 SERIES_NONE = 101;
// the letters of the academy (Mail_SP_Happyroom: the labels of the awards from 1, of the gold exteriors from 16)
const s32 AWARD_LABEL_FIRST = 1;
const s32 GOLD_EXTERIOR_LABEL_FIRST = 16;

// the categories of the category rule
// 0x00866958
const u8 s_Categories[] = {
    item::FTR_CATEGORY_INSTRUMENTS, item::FTR_CATEGORY_PAINTINGS, item::FTR_CATEGORY_MODELS,
    item::FTR_CATEGORY_PLANTS,      item::FTR_CATEGORY_DOLLS,
};

// the item of a unit of a room
inline const SvFgName* GetItem(SvRoom* room, s32 x, s32 z, u32 layer)
{
    return room->Func721010(x, z, layer);
}

// a mannequin: the function for each of its six clothes (those of the mannequin of the player); false: no mannequin
template <typename T>
inline bool ForEachClothes(const SvFgName* item, u32 saveNo, T& func)
{
    if (!IsMannequin(item)) {
        return false;
    }
    u32 index = GetMannequinIndex(item);
    SvPlayer* player = netgame::Func3038EC(saveNo);
    if (player != NULL) {
        SvMannequin* mannequin = player->mannequins.Get(index);
        func(mannequin->GetHat());
        func(mannequin->GetAccessory());
        func(mannequin->GetTops());
        func(mannequin->GetBottom());
        func(mannequin->GetShoes());
        func(mannequin->GetSocks());
    }
    return true;
}

struct ColorAdder {
    void operator()(const SvFgName* item) { colors->Add(item); }

    ColorCount* colors;
};

struct ThemeAdder {
    void operator()(const SvFgName* item) { themes->Add(item); }

    ThemeCount* themes;
};

struct HappyItemAdder {
    void operator()(const SvFgName* item)
    {
        if (IsHappyItem(item, saveNo)) {
            items->Add(item);
        }
    }

    ItemSet* items;
    u32 saveNo;
};

template <u32 MAX>
struct HappyItemCollector {
    void operator()(const SvFgName* item)
    {
        if (IsHappyItem(item, saveNo) && num < MAX) {
            ids[num++] = item->GetFgNameId();
        }
    }

    u16* ids;
    u32 num;
    u32 saveNo;
};

struct ItemPointsAdder {
    void operator()(const SvFgName* item)
    {
        if (item->IsUsual()) {
            SvFgName copy(*item);
            copy.Func6BB17C();
            const item::ParamItemEntry* entry = item::GetParamItemEntry(copy);
            if (entry != NULL) {
                points->itemPoints += Func74926C(entry);
            }
        }
    }

    RoomPoints* points;
};

struct FengShuiCounter {
    void operator()(const SvFgName* item) { CountFengShuiItem(count, item, color, x, z, x0, z0, x1, z1); }

    u16* count;
    u32 color;
    s32 x;
    s32 z;
    s32 x0;
    s32 z0;
    s32 x1;
    s32 z1;
};

// the items of a room that a series rule counts
inline void AddSeriesItem(ItemSet* items, const SvFgName* item, u32 series)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry != NULL && item::GetSeriesOfEntry(entry) == series) {
        items->Add(item);
    }
}

inline void CollectSeriesItems(ItemSet* items, SvRoom* room, u32 series)
{
    for (s32 x = 0; x < FLOOR_UNITS; x++) {
        for (s32 z = 0; z < FLOOR_UNITS; z++) {
            AddSeriesItem(items, GetItem(room, x, z, 0), series);
        }
    }
    for (s32 x = 0; x < TABLE_UNITS; x++) {
        for (s32 z = 0; z < TABLE_UNITS; z++) {
            AddSeriesItem(items, GetItem(room, x, z, 1), series);
        }
    }
}

// the themes of the items of a room, its wallpaper and its flooring; the flooring matches the wallpaper (1) or not
inline u32 CountThemes(ThemeCount* themes, SvRoom* room, u32 saveNo)
{
    ThemeAdder add = {themes};
    for (s32 x = 0; x < FLOOR_UNITS; x++) {
        for (s32 z = 0; z < FLOOR_UNITS; z++) {
            const SvFgName* item = GetItem(room, x, z, 0);
            if (!ForEachClothes(item, saveNo, add) && item->Func30B658()) {
                themes->Add(item);
            }
        }
    }
    for (s32 x = 0; x < TABLE_UNITS; x++) {
        for (s32 z = 0; z < TABLE_UNITS; z++) {
            const SvFgName* item = GetItem(room, x, z, 1);
            if (item->IsUsual() && item->Func30B658()) {
                themes->Add(item);
            }
        }
    }
    u32 isMatching = 0;
    const SvFgName* wallpaper = room->GetWallpaper();
    themes->Add(wallpaper);
    const SvFgName* flooring = room->GetFlooring();
    themes->Add(flooring);
    if (wallpaper->IsName(flooring->GetFgNameId())) {
        isMatching = 1;
    }
    return isMatching;
}

// an item of a room for the comments of Lyle by its points
inline void AddCommentItem(u16 (*ids)[COMMENT_ITEM_MAX], u32* counts, const SvFgName* item)
{
    SvFgName copy(*item);
    copy.Func6BB17C();
    const item::ParamItemEntry* entry = item::GetParamItemEntry(copy);
    if (entry == NULL || !copy.Func30B658()) {
        return;
    }
    u32 value = Func74926C(entry);
    u32 rank;
    if (value >= 1000) {
        rank = 0;
    } else if (value >= 500) {
        rank = 1;
    } else if (value >= 200) {
        rank = 2;
    } else if (value >= 10) {
        rank = 3;
    } else if (value != 0) {
        rank = 4;
    } else {
        return;
    }
    if (counts[rank] < COMMENT_ITEM_MAX) {
        ids[rank][counts[rank]++] = item->GetFgNameId();
    }
}

// a random rank with items (COMMENT_RANK_NUM: none)
inline u32 PickCommentRank(const u32* counts)
{
    u8 ranks[COMMENT_RANK_NUM];
    u32 num = 0;
    for (u32 rank = 0; rank < COMMENT_RANK_NUM; rank++) {
        if (counts[rank] != 0) {
            ranks[num++] = rank;
        }
    }
    if (num == 0) {
        return COMMENT_RANK_NUM;
    }
    return ranks[GetRandom(num)];
}

// the items a random comment item is chosen from (ChooseRuleComment for the lucky items, ChooseBonusComment)
const u32 CHOICE_ITEM_MAX = 100;
// the series points of the comments COMMENT_KIND_SERIES_2/COMMENT_KIND_SERIES_1
const u32 SERIES_POINTS_2 = 25000;
const u32 SERIES_POINTS_1 = 30000;
// the deductions from which the clutter is a bonus comment (ChooseBonusComment)
const u32 CLUTTER_COMMENT_MIN = 10;
// the choice "happy items" of ChooseBonusComment (the bonus kind follows from the group of the chosen item)
const u8 BONUS_CHOICE_HAPPY_ITEMS = 1;

// the category of the item parameters (out of range: 0)
inline u32 GetCategoryOfEntry(const item::ParamItemEntry* entry)
{
    u32 category = entry->type & 15;
    if (category >= item::FTR_CATEGORY_NUM) {
        category = 0;
    }
    return category;
}

// the items of a color for a comment (not those of Func30F704)
struct ColorItemCollector {
    void operator()(const SvFgName* item)
    {
        if (item->IsUsual() && !item->Func30F704() && (Func769828(item) == color || Func7699C0(item) == color) &&
            num < COMMENT_ITEM_MAX) {
            ids[num++] = item->GetFgNameId();
        }
    }

    u16* ids;
    u32 num;
    u32 color;
};

// the furniture of a category for a comment
inline void AddCategoryItem(u16* ids, u32* num, const SvFgName* item, u32 category)
{
    if (!item->IsUsual() || !item->Func30B658()) {
        return;
    }
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry != NULL && GetCategoryOfEntry(entry) == category && *num < COMMENT_ITEM_MAX) {
        ids[(*num)++] = item->GetFgNameId();
    }
}

// the furniture at x, z of the room faces the wall it stands at (EvaluateClutter)
inline bool IsFacingWall(const SvFgName* item, SvPlayerHouse* house, u32 roomIndex, s32 x, s32 z)
{
    SvFgName copy(*item);
    bool isFacingWall = false;
    if (copy.IsUsual() && copy.Func30B658()) {
        const item::ParamItemEntry* entry = item::GetParamItemEntry(copy);
        if (entry != NULL && (entry->unk_0x1B[2] & 2) != 0) {
            u8 direction = Func76A388(&copy);
            u32 left;
            u32 top;
            u32 right;
            u32 bottom;
            GetRoomItemBounds(house, &left, &top, &right, &bottom, roomIndex);
            if (direction == 0) {
                isFacingWall = static_cast<u32>(z) == bottom - 1;
            } else if (direction == 1) {
                isFacingWall = static_cast<u32>(x) == right - 1;
            } else if (direction == 2) {
                isFacingWall = static_cast<u32>(z) == top;
            } else if (direction == 3) {
                isFacingWall = static_cast<u32>(x) == left;
            }
        }
    }
    return isFacingWall;
}

// the furniture of a necessity category (seats, dressers, wardrobes, tables, beds) of the series (item::SERIES_NUM:
// any series)
inline bool IsNecessityOfSeries(const SvFgName* item, u32 series)
{
    SvFgName copy(*item);
    const item::ParamItemEntry* entry = item::GetParamItemEntry(copy);
    if (entry == NULL) {
        return false;
    }
    u32 category = GetCategoryOfEntry(entry);
    if (series != item::SERIES_NUM && series != item::GetSeriesOfEntry(entry)) {
        return false;
    }
    return category == item::FTR_CATEGORY_SEATS || category == item::FTR_CATEGORY_DRESSERS ||
           category == item::FTR_CATEGORY_WARDROBES || category == item::FTR_CATEGORY_TABLES ||
           category == item::FTR_CATEGORY_BEDS;
}

} // namespace

// 0x006FC1BC (name is ours)
u32 GetHappyKind(const SvFgName* item)
{
    if (!item->IsUsual()) {
        return HAPPY_KIND_NONE;
    }
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL) {
        return HAPPY_KIND_NONE;
    }
    u32 group = entry->group;
    if (group >= item::GROUP_NUM) {
        group = 0;
    }
    switch (group) {
    case item::GROUP_NEW_YEARS_HATS:
        return HAPPY_KIND_LUCKY_COLOR;
    case item::GROUP_BIRTHDAY_ITEMS:
        return HAPPY_KIND_BIRTHDAY;
    case item::GROUP_VILLAGER_PICTURES:
        return HAPPY_KIND_FRIENDSHIP;
    case item::GROUP_LOACH:
        return HAPPY_KIND_SEA_CREATURE_FIRST;
    case item::GROUP_SNAKEHEAD_SWEETFISH_NAPOLEONFISH:
        return HAPPY_KIND_SEA_CREATURE_FIRST + 1;
    case item::GROUP_SALMON:
        return HAPPY_KIND_SEA_CREATURE_FIRST + 2;
    case item::GROUP_BITTERLING_TO_TUNA:
        return HAPPY_KIND_SEA_CREATURE_LAST;
    case item::GROUP_BUTTERFLIES:
        return HAPPY_KIND_BUG_FIRST;
    case item::GROUP_CICADAS:
        return HAPPY_KIND_BUG_FIRST + 1;
    case item::GROUP_RED_DRAGONFLY:
        return HAPPY_KIND_BUG_FIRST + 2;
    case item::GROUP_MOLE_CRICKET_BAGWORM_DUNG_BEETLE:
        return HAPPY_KIND_BUG_LAST;
    case item::GROUP_CHOCOLATE_HEART:
        return HAPPY_KIND_FEBRUARY;
    case item::GROUP_FEATHERS:
        return HAPPY_KIND_MARCH;
    case item::GROUP_PIC_OF_BLANCA:
        return HAPPY_KIND_APRIL;
    case item::GROUP_PINK_CARNATIONS:
        return HAPPY_KIND_MAY;
    case item::GROUP_RED_CARNATIONS:
        return HAPPY_KIND_JUNE;
    case item::GROUP_FIREWORKS:
        return HAPPY_KIND_AUGUST;
    case item::GROUP_HALLOWEEN_MASKS:
        return HAPPY_KIND_OCTOBER;
    case item::GROUP_MUSHROOMS:
        if (item->IsName(SvFgName::NAME_ELEGANT_MUSHROOM) || item->IsName(SvFgName::NAME_RARE_MUSHROOM)) {
            return HAPPY_KIND_NOVEMBER;
        }
        return HAPPY_KIND_NONE;
    case item::GROUP_SANTA_OUTFIT:
        return HAPPY_KIND_DECEMBER;
    default:
        return HAPPY_KIND_NONE;
    }
}

// 0x006FC324 (name is ours)
void SendLetters()
{
    SvPlayerData* players = &GetGardenData()->players;
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (!player->playerInfo.IsValid() || !player->playerFlags.unk_0x11_3) {
            continue;
        }
        SvHhaEvaluation* evaluation = &player->hhaHouse;
        u8 num = evaluation->goldExteriorsUnlocked;
        u8 sent = evaluation->goldExteriorsApplied;
        while (num > sent) {
            s32 points = evaluation->hhaHousePoints;
            SvMail mail;
            SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_ACADEMY_PAPER));
            g_LetterPoints = points;
            if (!mail.LoadPlayer("Mail_SP_Happyroom", sent + GOLD_EXTERIOR_LABEL_FIRST, &player->playerInfo, &paper, 9,
                                 &LetterCallback)) {
                break;
            }
            if (!mail.Func2FF418(7, 2, NULL)) {
                break;
            }
            sent++;
        }
        evaluation->goldExteriorsApplied = sent;

        num = evaluation->hhaAwardsUnlocked;
        u8 received = evaluation->hhaAwardsReceived;
        while (num > received) {
            s32 points = evaluation->hhaHousePoints;
            u16 award = g_AwardItems[received];
            SvMail mail;
            SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_ACADEMY_PAPER));
            g_LetterPoints = points;
            if (!mail.LoadPlayer("Mail_SP_Happyroom", received + AWARD_LABEL_FIRST, &player->playerInfo, &paper, 9,
                                 &LetterCallback)) {
                break;
            }
            if (award != SvFgName::NAME_EMPTY) {
                mail.Func769154(SvFgName(static_cast<SvFgName::ID>(award)), 0);
            }
            if (!mail.Func2FF418(7, 2, NULL)) {
                break;
            }
            received++;
        }
        evaluation->hhaAwardsReceived = received;
    }
}

// 0x006FC5F4 (name is ours)
void EvaluateColor(RoomPoints* points, SvRoom* room, u32 saveNo)
{
    u32 result = 0;
    ColorCount colors;
    ColorAdder add = {&colors};
    for (s32 x = 0; x < FLOOR_UNITS; x++) {
        for (s32 z = 0; z < FLOOR_UNITS; z++) {
            const SvFgName* item = GetItem(room, x, z, 0);
            if (!ForEachClothes(item, saveNo, add)) {
                colors.Add(item);
            }
        }
    }
    for (s32 x = 0; x < TABLE_UNITS; x++) {
        for (s32 z = 0; z < TABLE_UNITS; z++) {
            const SvFgName* item = GetItem(room, x, z, 1);
            if (item->IsUsual() && item->Func30B658()) {
                colors.Add(item);
            }
        }
    }
    if (colors.total >= MIN_ITEMS) {
        u32 best = 0;
        u8 color = 0;
        for (u8 i = 0; i < COLOR_NUM - 1; i++) {
            if (colors.counts[i + 1] > best) {
                color = i + 1;
                best = colors.counts[i + 1];
            }
        }
        if (color != 0) {
            f32 ratio = static_cast<f32>(best) / static_cast<f32>(colors.total);
            if (ratio >= 0.7f) {
                points->color = color;
                result = colors.items.GetNum() * (ratio >= 0.9f ? 600 : 300);
            }
        }
    }
    points->colorPoints += result;
}

// 0x006FC8B0 (name is ours)
void EvaluateHappyItems(u32* points, u32 saveNo)
{
    ItemSet items;
    SvPlayerHouse* house = GetGardenPlus()->data.townData.playerHouses.Get(saveNo);
    HappyItemAdder add = {&items, saveNo};
    for (u32 i = 0; i < 6; i++) {
        SvRoom* room = static_cast<SvRoom*>(Func30521C(house, static_cast<u8>(i)));
        if (!Func305240(room) || i == SV_ROOM_BASEMENT) {
            continue;
        }
        for (s32 x = 0; x < FLOOR_UNITS; x++) {
            for (s32 z = 0; z < FLOOR_UNITS; z++) {
                const SvFgName* item = GetItem(room, x, z, 0);
                if (!ForEachClothes(item, saveNo, add)) {
                    add(item);
                }
            }
        }
        for (s32 x = 0; x < TABLE_UNITS; x++) {
            for (s32 z = 0; z < TABLE_UNITS; z++) {
                add(GetItem(room, x, z, 1));
            }
        }
    }
    *points = items.GetNum() * 7777;
}

// 0x006FCC94 (name is ours)
void Evaluate(SvHhaEvaluation* evaluation, u32 saveNo)
{
    bool isFulfilled[ADVICE_NUM + 1] = {0};
    RoomPoints rooms[6];
    SvPlayerHouse* house = GetGardenPlus()->data.townData.playerHouses.Get(saveNo);
    for (u32 i = 0; i < 6; i++) {
        RoomPoints* points = &rooms[i];
        points->Reset();
        SvRoom* room = static_cast<SvRoom*>(Func30521C(house, static_cast<u8>(i)));
        if (!Func305240(room) || i == SV_ROOM_BASEMENT) {
            continue;
        }
        EvaluateTheme(points, room, saveNo);
        EvaluateCategories(points, room);
        EvaluateSeries(points, room);
        for (u8 series = SET_SERIES_FIRST; series <= SET_SERIES_LAST; series++) {
            EvaluateSet(points, room, series);
        }
        EvaluateColor(points, room, saveNo);
        EvaluateItemPoints(points, room, saveNo);
        EvaluateClutter(points, room, false, house, static_cast<u8>(i));
        FengShuiCounts fengShui;
        CountFengShuiItems(&fengShui, room, saveNo, house, static_cast<u8>(i));
        points->fengShuiPoints = (fengShui.counts[0] + fengShui.counts[1] + fengShui.counts[2]) * 300;
        u32 sum = points->fengShuiPoints + points->itemPoints + points->colorPoints + points->seriesPoints +
                  points->setPoints + points->categoryPoints + points->themePoints;
        u32 deductions = points->clutterNum + points->clutterDeduction;
        points->total = sum > deductions ? sum - deductions : 0;
        if (points->themePoints != 0) {
            isFulfilled[ADVICE_THEMES] = true;
        }
        if (points->setPoints != 0) {
            isFulfilled[ADVICE_SETS] = true;
        }
        if (points->colorPoints != 0) {
            isFulfilled[ADVICE_COLOR] = true;
        }
        if (points->fengShuiPoints != 0) {
            isFulfilled[ADVICE_FENG_SHUI] = true;
        }
        if (points->seriesPoints != 0) {
            isFulfilled[ADVICE_SERIES] = true;
        }
        if (points->categoryPoints != 0) {
            isFulfilled[ADVICE_CATEGORIES] = true;
        }
    }

    u32 necessities = 0;
    u8 necessitySeries;
    EvaluateNecessities(&necessities, &necessitySeries, house, false);
    u32 happyPoints = 0;
    if (necessities != 0) {
        isFulfilled[ADVICE_NECESSITIES] = true;
    }
    EvaluateHappyItems(&happyPoints, saveNo);
    if (happyPoints != 0) {
        isFulfilled[ADVICE_HAPPY_ITEMS] = true;
    }
    u32 total = necessities + happyPoints;
    u32 clutterNum = 0;
    u32 clutterDeduction = 0;
    for (u32 i = 0; i < 6; i++) {
        total += rooms[i].total;
        clutterNum += rooms[i].clutterNum;
        clutterDeduction += rooms[i].clutterDeduction;
    }
    evaluation->SetHousePoints(total);
    if (clutterNum + clutterDeduction == 0) {
        isFulfilled[ADVICE_NEATNESS] = true;
    }

    if (total != 0) {
        u32 best = 0;
        u32 max = rooms[0].total;
        for (u32 i = 1; i < 6; i++) {
            if (rooms[i].total > max) {
                max = rooms[i].total;
                best = i;
            }
        }
        if (max != 0) {
            u8 bestRoom = best;
            evaluation->houseUnk1 = bestRoom;
            f32 ratio = static_cast<f32>(max) / static_cast<f32>(total);
            if (ratio >= 0.8f) {
                evaluation->houseUnk2 = 3;
            } else if (ratio >= 0.5f) {
                evaluation->houseUnk2 = 2;
            } else if (ratio >= 0.3f) {
                evaluation->houseUnk2 = 1;
            } else {
                evaluation->houseUnk2 = 0;
            }
            ChooseRuleComment(evaluation, &rooms[best], static_cast<SvRoom*>(Func30521C(house, bestRoom)), saveNo, 1,
                              house, bestRoom);
            ChooseRuleComment(evaluation, &rooms[best], static_cast<SvRoom*>(Func30521C(house, bestRoom)), saveNo, 0,
                              house, bestRoom);
            ChooseCommentItems(evaluation, static_cast<SvRoom*>(Func30521C(house, bestRoom)));
            ChooseHappyItem(evaluation, static_cast<SvRoom*>(Func30521C(house, bestRoom)), saveNo);
        }
    }
    ChooseBonusComment(evaluation, house, saveNo, necessities, necessitySeries, happyPoints, clutterNum,
                       clutterDeduction);

    u8 advices[ADVICE_NUM];
    u32 num = 0;
    for (u32 advice = ADVICE_THEMES; advice <= ADVICE_NEATNESS; advice++) {
        if (!isFulfilled[advice]) {
            advices[num++] = advice;
        }
    }
    evaluation->futureAdvice = num != 0 ? advices[GetRandom(num)] : static_cast<u8>(ADVICE_POINTS);
}

// 0x006FFA88 (name is ours)
void EvaluateAll()
{
    SvPlayerData* players = &GetGardenData()->players;
    for (u32 i = 0; i < 4; i++) {
        u8 saveNo = i;
        SvPlayer* player = players->Get(saveNo);
        if (!player->playerInfo.IsValid() || !player->playerFlags.unk_0x11_3) {
            continue;
        }
        SvHhaEvaluation* evaluation = &player->hhaHouse;
        evaluation->ResetResult();
        if (evaluation->HasTheme()) {
            EvaluateThemeChallenge(evaluation, saveNo);
        } else {
            Evaluate(evaluation, saveNo);
        }

        // the floor units of the furniture in the impressive room
        SvPlayerHouse* house = GetGardenPlus()->data.townData.playerHouses.Get(saveNo);
        SvRoom* room = static_cast<SvRoom*>(Func30521C(house, evaluation->houseUnk1));
        u32 left;
        u32 top;
        u32 right;
        u32 bottom;
        GetRoomItemBounds(house, &left, &top, &right, &bottom, 0);
        u32 units = 0;
        for (u32 x = left; x < right; x++) {
            for (u32 z = top; z < bottom; z++) {
                const SvFgName* item = GetItem(room, x, z, 0);
                if (!item->IsUsual() || !item->Func30B658()) {
                    continue;
                }
                const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
                if (entry == NULL) {
                    continue;
                }
                u32 shape = entry->shape & 15;
                // (the shapes 3x2 and 3x3 do not count, as in the original)
                if (shape >= AcFtr::SHAPE_NUM || shape == AcFtr::SHAPE_1X1) {
                    units += 1;
                } else if (shape == AcFtr::SHAPE_2X1) {
                    units += 2;
                } else if (shape == AcFtr::SHAPE_2X2) {
                    units += 4;
                }
            }
        }
        u8 fullness = units != 0 ? 1 : 0;
        switch (room->flags.roomSize) {
        case 2:
            if (units >= 10) {
                fullness = 3;
            } else if (units >= 4) {
                fullness = 2;
            }
            break;
        case 3:
            if (units >= 17) {
                fullness = 3;
            } else if (units >= 9) {
                fullness = 2;
            }
            break;
        case 4:
            if (units >= 33) {
                fullness = 3;
            } else if (units >= 17) {
                fullness = 2;
            }
            break;
        }
        evaluation->houseUnk0 = fullness;
    }
}

// 0x006FFCD8 (name is ours)
void EvaluateThemeChallenge(SvHhaEvaluation* evaluation, u32 saveNo)
{
    u32 theme = evaluation->currentHouseTheme;
    bool isFulfilled[ADVICE_NUM + 1];
    memset(isFulfilled, true, sizeof(isFulfilled));
    isFulfilled[ADVICE_THEMES] = false;
    isFulfilled[ADVICE_NECESSITIES] = false;
    isFulfilled[ADVICE_NEATNESS] = true;
    SvPlayerHouse* house = GetGardenPlus()->data.townData.playerHouses.Get(saveNo);

    // the parts of the exterior of the theme
    u16 exteriorIds[5];
    u32 exteriorNum = 0;
    SvFgName part = house->GetDoorItem();
    if (IsItemOfTheme(&part, theme)) {
        exteriorIds[exteriorNum++] = part.GetFgNameId();
    }
    part = house->GetWallItem();
    if (IsItemOfTheme(&part, theme)) {
        exteriorIds[exteriorNum++] = part.GetFgNameId();
    }
    part = house->GetRoofItem();
    if (IsItemOfTheme(&part, theme)) {
        exteriorIds[exteriorNum++] = part.GetFgNameId();
    }
    part = house->GetFenceItem();
    if (IsItemOfTheme(&part, theme)) {
        exteriorIds[exteriorNum++] = part.GetFgNameId();
    }
    part = house->GetMailboxItem();
    if (IsItemOfTheme(&part, theme)) {
        exteriorIds[exteriorNum++] = part.GetFgNameId();
    }
    if (exteriorNum != 0) {
        evaluation->itemExterior = exteriorIds[GetRandom(exteriorNum)];
        evaluation->houseExteriorObeyingTheme = exteriorNum;
    }

    u32 best = 10000;
    RoomPoints rooms[6];
    for (u32 i = 0; i < 6; i++) {
        RoomPoints* points = &rooms[i];
        points->Reset();
        SvRoom* room = static_cast<SvRoom*>(Func30521C(house, static_cast<u8>(i)));
        if (!Func305240(room) || i == SV_ROOM_BASEMENT) {
            continue;
        }
        EvaluateChallengeTheme(points, room, theme, exteriorNum, &best, saveNo);
        EvaluateClutter(points, room, true, house, static_cast<u8>(i));
        u32 deductions = points->clutterNum + points->clutterDeduction;
        points->challengeBalance = points->themePoints - deductions;
        points->challengePoints = points->themePoints > deductions ? points->themePoints - deductions : 0;
        if (points->themePoints != 0) {
            isFulfilled[ADVICE_THEMES] = true;
        }
        if (points->clutterNum + points->clutterDeduction != 0) {
            isFulfilled[ADVICE_NEATNESS] = false;
        }
    }

    u32 necessities = 0;
    u8 necessitySeries;
    EvaluateNecessities(&necessities, &necessitySeries, house, true);
    if (necessities != 0) {
        isFulfilled[ADVICE_NECESSITIES] = true;
        evaluation->SetNecessitiesFlag();
        if (necessities > 100000) {
            evaluation->SetNecessitySeriesFlag();
        }
    }

    s32 total = exteriorNum * best + necessities;
    u32 max = 0;
    u32 bestRoom = 0;
    u32 roomNum = 0;
    u32 maxDeductions = 0;
    u32 worstRoom = 0;
    for (u32 i = 0; i < 6; i++) {
        total += rooms[i].challengeBalance;
        if (rooms[i].challengePoints != 0) {
            roomNum++;
            if (rooms[i].challengePoints > max) {
                bestRoom = i;
                max = rooms[i].challengePoints;
            }
        }
        u32 deductions = rooms[i].clutterNum + rooms[i].clutterDeduction;
        if (maxDeductions < deductions) {
            worstRoom = i;
            maxDeductions = deductions;
        }
    }
    if (max != 0) {
        evaluation->houseInteriorObeyingTheme = roomNum;
        evaluation->whichFloorWasImpressive = bestRoom;
        evaluation->itemInterior =
            ChooseThemeItem(static_cast<SvRoom*>(Func30521C(house, static_cast<u8>(bestRoom))), theme, saveNo);
    }
    if (maxDeductions != 0) {
        evaluation->SetDeductionFlag();
        evaluation->houseUnk14 = worstRoom;
    }
    if (total < 0) {
        total = 0;
    }
    evaluation->SetHousePoints(total);

    u8 advices[ADVICE_NUM];
    u32 num = 0;
    for (u32 advice = ADVICE_THEMES; advice <= ADVICE_NEATNESS; advice++) {
        if (!isFulfilled[advice]) {
            advices[num++] = advice;
        }
    }
    evaluation->futureAdvice = num != 0 ? advices[GetRandom(num)] : static_cast<u8>(ADVICE_POINTS);
}

// 0x006FD1B4 (name is ours)
void EvaluateSeries(RoomPoints* points, SvRoom* room)
{
    for (u8 series = 0; series <= SERIES_LAST; series++) {
        ItemSet items;
        CollectSeriesItems(&items, room, series);
        if (items.GetNum() < 11) {
            continue;
        }
        s32 result = 20000;
        const item::ParamItemEntry* entry = item::GetParamItemEntry(*room->GetWallpaper());
        if (entry != NULL && item::GetSeriesOfEntry(entry) == series) {
            result += result >> 2;
        }
        entry = item::GetParamItemEntry(*room->GetFlooring());
        if (entry != NULL && item::GetSeriesOfEntry(entry) == series) {
            result += 5000;
        }
        if (points->seriesPoints < static_cast<u32>(result)) {
            points->seriesPoints = result;
            points->series = series;
        }
    }
}

// 0x006FD3A4 (name is ours)
void EvaluateSet(RoomPoints* points, SvRoom* room, u32 series)
{
    ItemSet items;
    CollectSeriesItems(&items, room, series);
    u32 num = items.GetNum();
    if (num <= 1) {
        return;
    }
    items = ItemSet();
    for (u32 id = SvFgName::NAME_EXOTIC_BED; id <= SvFgName::NAME_INSTRUCTION_MANUAL; id++) {
        SvFgName item(static_cast<SvFgName::ID>(id));
        AddSeriesItem(&items, &item, series);
    }
    for (u32 id = SvFgName::NAME_AMBER; id <= SvFgName::NAME_ARCHELON_TORSO; id++) {
        SvFgName item(static_cast<SvFgName::ID>(id));
        AddSeriesItem(&items, &item, series);
    }
    u32 setNum = items.GetNum();
    if (setNum != 0 && setNum == num) {
        points->setPoints += num * 1000;
        if (points->setSeries == item::SERIES_NUM || static_cast<s32>(GetRandom(100)) < 40) {
            points->setSeries = series;
        }
    }
}

// 0x006FD684 (name is ours)
void ChooseCommentItems(SvHhaEvaluation* evaluation, SvRoom* room)
{
    u16 ids[COMMENT_RANK_NUM][COMMENT_ITEM_MAX];
    u32 counts[COMMENT_RANK_NUM] = {0};
    for (s32 x = 0; x < FLOOR_UNITS; x++) {
        for (s32 z = 0; z < FLOOR_UNITS; z++) {
            AddCommentItem(ids, counts, GetItem(room, x, z, 0));
        }
    }
    for (s32 x = 0; x < TABLE_UNITS; x++) {
        for (s32 z = 0; z < TABLE_UNITS; z++) {
            AddCommentItem(ids, counts, GetItem(room, x, z, 1));
        }
    }

    u32 rank = PickCommentRank(counts);
    if (rank == COMMENT_RANK_NUM) {
        return;
    }
    u32 index = GetRandom(counts[rank]);
    evaluation->houseUnk7 = rank;
    evaluation->hhaItem3 = ids[rank][index];
    counts[rank] = 0;

    rank = PickCommentRank(counts);
    if (rank == COMMENT_RANK_NUM) {
        return;
    }
    index = GetRandom(counts[rank]);
    evaluation->houseUnk8 = rank;
    evaluation->hhaItem4 = ids[rank][index];
    counts[rank] = 0;
}

// 0x006FDAD0 (name is ours)
void ChooseHappyItem(SvHhaEvaluation* evaluation, SvRoom* room, u32 saveNo)
{
    u16 ids[COMMENT_ITEM_MAX];
    HappyItemCollector<COMMENT_ITEM_MAX> collect = {ids, 0, saveNo};
    for (s32 x = 0; x < FLOOR_UNITS; x++) {
        for (s32 z = 0; z < FLOOR_UNITS; z++) {
            const SvFgName* item = GetItem(room, x, z, 0);
            if (!ForEachClothes(item, saveNo, collect)) {
                collect(item);
            }
        }
    }
    for (s32 x = 0; x < TABLE_UNITS; x++) {
        for (s32 z = 0; z < TABLE_UNITS; z++) {
            collect(GetItem(room, x, z, 1));
        }
    }
    if (collect.num != 0) {
        evaluation->hhaItem7 = ids[GetRandom(collect.num)];
    }
}

// 0x006FDDA8 (name is ours)
void EvaluateCategories(RoomPoints* points, SvRoom* room)
{
    for (u32 i = 0; i < sizeof(s_Categories) / sizeof(s_Categories[0]); i++) {
        u8 category = s_Categories[i];
        u32 num = 0;
        for (s32 x = 0; x < FLOOR_UNITS; x++) {
            for (s32 z = 0; z < FLOOR_UNITS; z++) {
                const SvFgName* item = GetItem(room, x, z, 0);
                if (item->IsUsual() && item->Func30B658()) {
                    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
                    if (entry != NULL) {
                        u32 itemCategory = entry->type & 15;
                        if (itemCategory >= item::FTR_CATEGORY_NUM) {
                            itemCategory = 0;
                        }
                        if (itemCategory == category) {
                            num++;
                        }
                    }
                }
            }
        }
        for (s32 x = 0; x < TABLE_UNITS; x++) {
            for (s32 z = 0; z < TABLE_UNITS; z++) {
                const SvFgName* item = GetItem(room, x, z, 1);
                if (item->IsUsual() && item->Func30B658()) {
                    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
                    if (entry != NULL) {
                        u32 itemCategory = entry->type & 15;
                        if (itemCategory >= item::FTR_CATEGORY_NUM) {
                            itemCategory = 0;
                        }
                        if (itemCategory == category) {
                            num++;
                        }
                    }
                }
            }
        }
        if (num >= 3) {
            points->category = category;
            points->categoryPoints += num * 200;
        }
    }
}

// 0x006FDF10 (name is ours)
void EvaluateTheme(RoomPoints* points, SvRoom* room, u32 saveNo)
{
    ThemeCount themes;
    u32 result = 0;
    u32 isMatching = CountThemes(&themes, room, saveNo);
    if (themes.total >= MIN_ITEMS) {
        u8 best = themes.counts[0];
        u8 theme = 0;
        for (u8 i = 1; i < THEME_NUM; i++) {
            if (themes.counts[i] > best) {
                best = themes.counts[i];
                theme = i;
            }
        }
        f32 ratio = static_cast<f32>(best) / static_cast<f32>(themes.total);
        if (ratio >= 0.9f) {
            points->theme = theme;
            result = (themes.items.GetNum() + isMatching) * 300;
        } else if (ratio >= 0.7f) {
            points->theme = theme;
            result = (themes.items.GetNum() + isMatching) * 100;
        }
    }
    points->themePoints = result;
}

// 0x006FE238 (name is ours)
void EvaluateClutter(RoomPoints* points, SvRoom* room, bool isStrict, SvPlayerHouse* house, u32 roomIndex)
{
    for (s32 x = 0; x < FLOOR_UNITS; x++) {
        for (s32 z = 0; z < FLOOR_UNITS; z++) {
            const SvFgName* item = GetItem(room, x, z, 0);
            if (item->IsUsual() && !item->Func30B658()) {
                if (isStrict) {
                    points->clutterDeduction += 100;
                } else {
                    points->clutterNum += 1;
                }
            }
            SvFgName copy(*item);
            bool isFacingWall = false;
            if (copy.IsUsual() && copy.Func30B658()) {
                const item::ParamItemEntry* entry = item::GetParamItemEntry(copy);
                if (entry != NULL && (entry->unk_0x1B[2] & 2) != 0) {
                    u8 direction = Func76A388(&copy);
                    u32 left;
                    u32 top;
                    u32 right;
                    u32 bottom;
                    GetRoomItemBounds(house, &left, &top, &right, &bottom, roomIndex);
                    if (direction == 0) {
                        isFacingWall = static_cast<u32>(z) == bottom - 1;
                    } else if (direction == 1) {
                        isFacingWall = static_cast<u32>(x) == right - 1;
                    } else if (direction == 2) {
                        isFacingWall = static_cast<u32>(z) == top;
                    } else if (direction == 3) {
                        isFacingWall = static_cast<u32>(x) == left;
                    }
                }
            }
            if (isFacingWall) {
                points->clutterDeduction += isStrict ? 10000 : 100;
            }
        }
    }
}

// 0x006FE40C (name is ours)
void EvaluateChallengeTheme(RoomPoints* points, SvRoom* room, u8 theme, u32 level, u32* best, u32 saveNo)
{
    ThemeCount themes;
    u32 result = 0;
    u32 isMatching = CountThemes(&themes, room, saveNo);
    if (level != 0 && themes.total >= MIN_ITEMS) {
        f32 ratio = static_cast<f32>(themes.counts[theme]) / static_cast<f32>(themes.total);
        if (ratio >= 0.9f) {
            if (level >= 3) {
                if (*best <= 95000) {
                    *best = 95000;
                }
                result = (themes.items.GetNum() + isMatching) * 11000;
            } else {
                if (*best <= 70000) {
                    *best = 70000;
                }
                result = (themes.items.GetNum() + isMatching) * 8000;
            }
        } else if (ratio >= 0.7f) {
            if (*best <= 40000) {
                *best = 40000;
            }
            result = (themes.items.GetNum() + isMatching) * 5000;
        }
    }
    points->themePoints = result;
    points->theme = theme;
}

// 0x006FE740 (name is ours)
void ChooseRuleComment(SvHhaEvaluation* evaluation, RoomPoints* points, SvRoom* room, u32 saveNo, u32 isFirst,
                       SvPlayerHouse* house, u32 roomIndex)
{
    u8 kinds[6];
    u32 num = 0;
    if (points->themePoints != 0) {
        kinds[num++] = COMMENT_KIND_THEME;
    }
    if (points->setPoints != 0) {
        kinds[num++] = COMMENT_KIND_FULL_SET;
    }
    if (points->colorPoints != 0) {
        kinds[num++] = COMMENT_KIND_COLOR;
    }
    if (points->fengShuiPoints != 0) {
        kinds[num++] = COMMENT_KIND_LUCKY;
    }
    if (points->categoryPoints != 0) {
        kinds[num++] = COMMENT_KIND_COLLECTION;
    }
    if (points->seriesPoints != 0) {
        if (points->seriesPoints >= SERIES_POINTS_1) {
            kinds[num++] = COMMENT_KIND_SERIES_1;
        } else if (points->seriesPoints >= SERIES_POINTS_2) {
            kinds[num++] = COMMENT_KIND_SERIES_2;
        } else {
            kinds[num++] = COMMENT_KIND_SERIES_3;
        }
    }
    if (num == 0) {
        return;
    }

    u8 kind = kinds[GetRandom(num)];
    u32 value;
    u16 item;
    if (kind == COMMENT_KIND_NONE) {
        return;
    }
    if (kind == COMMENT_KIND_THEME) {
        value = points->theme;
        item = ChooseThemeItem(room, value, saveNo);
        points->themePoints = 0;
    } else if (kind == COMMENT_KIND_FULL_SET) {
        value = points->setSeries;
        item = ChooseSeriesItem(room, value);
        points->setPoints = 0;
    } else if (kind == COMMENT_KIND_COLOR) {
        value = points->color;
        u16 ids[COMMENT_ITEM_MAX];
        ColorItemCollector collect = {ids, 0, value};
        for (s32 x = 0; x < FLOOR_UNITS; x++) {
            for (s32 z = 0; z < FLOOR_UNITS; z++) {
                const SvFgName* unitItem = GetItem(room, x, z, 0);
                if (!ForEachClothes(unitItem, saveNo, collect)) {
                    collect(unitItem);
                }
            }
        }
        for (s32 x = 0; x < TABLE_UNITS; x++) {
            for (s32 z = 0; z < TABLE_UNITS; z++) {
                collect(GetItem(room, x, z, 1));
            }
        }
        if (collect.num == 0) {
            item = SvFgName::NAME_EMPTY;
        } else {
            item = ids[GetRandom(collect.num)];
        }
        points->colorPoints = 0;
    } else if (kind == COMMENT_KIND_LUCKY) {
        // the items of the lucky colors at their walls: yellow at the west wall, green at the south wall, red at the
        // east wall (the floor, then the layer on the furniture)
        u32 left;
        u32 top;
        u32 right;
        u32 bottom;
        GetRoomItemBounds(house, &left, &top, &right, &bottom, roomIndex);
        u16 ids[CHOICE_ITEM_MAX];
        u8 colors[CHOICE_ITEM_MAX];
        u32 idNum = 0;
        CollectFengShuiItems(room, saveNo, left - 1, top, left + 2, bottom, 0, LUCKY_YELLOW_WEST, CHOICE_ITEM_MAX, ids,
                             colors, &idNum);
        CollectFengShuiItems(room, saveNo, left - 1, top - 1, left + 1, bottom - 1, 1, LUCKY_YELLOW_WEST,
                             CHOICE_ITEM_MAX, ids, colors, &idNum);
        CollectFengShuiItems(room, saveNo, left, bottom - 2, right, bottom + 1, 0, LUCKY_GREEN_SOUTH, CHOICE_ITEM_MAX,
                             ids, colors, &idNum);
        CollectFengShuiItems(room, saveNo, left - 1, bottom - 3, right - 1, bottom - 1, 1, LUCKY_GREEN_SOUTH,
                             CHOICE_ITEM_MAX, ids, colors, &idNum);
        CollectFengShuiItems(room, saveNo, right - 2, top, right + 1, bottom, 0, LUCKY_RED_EAST, CHOICE_ITEM_MAX, ids,
                             colors, &idNum);
        CollectFengShuiItems(room, saveNo, right - 3, top - 1, right - 1, bottom - 1, 1, LUCKY_RED_EAST,
                             CHOICE_ITEM_MAX, ids, colors, &idNum);
        if (idNum == 0) {
            item = SvFgName::NAME_EMPTY;
            value = LUCKY_YELLOW_WEST;
        } else {
            u32 index = GetRandom(idNum);
            item = ids[index];
            value = colors[index];
        }
        points->fengShuiPoints = 0;
    } else if (kind == COMMENT_KIND_COLLECTION) {
        value = points->category;
        u16 ids[COMMENT_ITEM_MAX];
        u32 idNum = 0;
        for (s32 x = 0; x < FLOOR_UNITS; x++) {
            for (s32 z = 0; z < FLOOR_UNITS; z++) {
                AddCategoryItem(ids, &idNum, GetItem(room, x, z, 0), value);
            }
        }
        for (s32 x = 0; x < TABLE_UNITS; x++) {
            for (s32 z = 0; z < TABLE_UNITS; z++) {
                AddCategoryItem(ids, &idNum, GetItem(room, x, z, 1), value);
            }
        }
        if (idNum == 0) {
            item = SvFgName::NAME_EMPTY;
        } else {
            item = ids[GetRandom(idNum)];
        }
        points->categoryPoints = 0;
    } else if (kind == COMMENT_KIND_SERIES_3 || kind == COMMENT_KIND_SERIES_2 || kind == COMMENT_KIND_SERIES_1) {
        value = points->series;
        item = ChooseSeriesItem(room, value);
        points->seriesPoints = 0;
    } else {
        return;
    }

    if (isFirst != 0) {
        evaluation->houseUnk3 = kind;
        evaluation->houseUnk4 = static_cast<u8>(value);
        evaluation->SetHhaItem1(item);
    } else {
        evaluation->houseUnk5 = kind;
        evaluation->houseUnk6 = static_cast<u8>(value);
        evaluation->hhaItem2 = item;
    }
}

// 0x006FF164 (name is ours)
void ChooseBonusComment(SvHhaEvaluation* evaluation, SvPlayerHouse* house, u32 saveNo, u32 necessities,
                        u8 necessitySeries, u32 happyPoints, u32 clutterNum, u32 clutterDeduction)
{
    u8 kinds[3];
    u32 num = 0;
    if (necessities != 0) {
        kinds[num++] = BONUS_KIND_NECESSITIES;
    }
    if (happyPoints != 0) {
        kinds[num++] = BONUS_CHOICE_HAPPY_ITEMS;
    }
    if (clutterNum + clutterDeduction >= CLUTTER_COMMENT_MIN) {
        kinds[num++] = BONUS_KIND_DEDUCTION_FLOOR;
    }
    if (num == 0) {
        return;
    }

    u32 kind = kinds[GetRandom(num)];
    u32 value = 0;
    u16 item;
    u16 ids[CHOICE_ITEM_MAX];
    if (kind == BONUS_KIND_NONE) {
        return;
    }
    if (kind == BONUS_KIND_NECESSITIES) {
        // a necessity of the rooms (of the series if all are of one)
        if (necessitySeries != item::SERIES_NUM) {
            kind = BONUS_KIND_NECESSITIES_MORE;
        }
        value = necessitySeries;
        u32 idNum = 0;
        for (u32 i = 0; i < 6; i++) {
            SvRoom* room = static_cast<SvRoom*>(Func30521C(house, static_cast<u8>(i)));
            if (!Func305240(room) || i == SV_ROOM_BASEMENT) {
                continue;
            }
            for (s32 x = 0; x < FLOOR_UNITS; x++) {
                for (s32 z = 0; z < FLOOR_UNITS; z++) {
                    const SvFgName* unitItem = GetItem(room, x, z, 0);
                    if (IsNecessityOfSeries(unitItem, necessitySeries) && idNum < CHOICE_ITEM_MAX) {
                        ids[idNum++] = unitItem->GetFgNameId();
                    }
                }
            }
        }
        if (idNum == 0) {
            item = SvFgName::NAME_EMPTY;
        } else {
            item = ids[GetRandom(idNum)];
        }
    } else if (kind == BONUS_KIND_DEDUCTION_FLOOR) {
        // the clutter: an item on the floor that is not furniture or furniture that faces its wall
        num = 0;
        if (clutterNum >= CLUTTER_COMMENT_MIN) {
            kinds[num++] = BONUS_KIND_DEDUCTION_FLOOR;
        }
        if (clutterDeduction >= CLUTTER_COMMENT_MIN) {
            kinds[num++] = BONUS_KIND_DEDUCTION_WALL;
        }
        if (num == 0) {
            return;
        }
        kind = kinds[GetRandom(num)];
        if (kind == BONUS_KIND_DEDUCTION_FLOOR) {
            u16 floorIds[CHOICE_ITEM_MAX];
            u8 floorRooms[CHOICE_ITEM_MAX];
            u32 idNum = 0;
            for (u8 i = 0; i < 6; i++) {
                SvRoom* room = static_cast<SvRoom*>(Func30521C(house, i));
                if (!Func305240(room) || i == SV_ROOM_BASEMENT) {
                    continue;
                }
                for (s32 x = 0; x < FLOOR_UNITS; x++) {
                    for (s32 z = 0; z < FLOOR_UNITS; z++) {
                        const SvFgName* unitItem = GetItem(room, x, z, 0);
                        if (unitItem->IsUsual() && !unitItem->Func30B658() && idNum < CHOICE_ITEM_MAX) {
                            floorIds[idNum] = unitItem->GetFgNameId();
                            floorRooms[idNum] = i;
                            idNum++;
                        }
                    }
                }
            }
            if (idNum == 0) {
                item = SvFgName::NAME_EMPTY;
            } else {
                u32 index = GetRandom(idNum);
                item = floorIds[index];
                value = floorRooms[index];
            }
        } else if (kind == BONUS_KIND_DEDUCTION_WALL) {
            u16 wallIds[CHOICE_ITEM_MAX];
            u8 wallRooms[CHOICE_ITEM_MAX];
            u32 idNum = 0;
            for (u8 i = 0; i < 6; i++) {
                SvRoom* room = static_cast<SvRoom*>(Func30521C(house, i));
                if (!Func305240(room) || i == SV_ROOM_BASEMENT) {
                    continue;
                }
                for (s32 x = 0; x < FLOOR_UNITS; x++) {
                    for (s32 z = 0; z < FLOOR_UNITS; z++) {
                        const SvFgName* unitItem = GetItem(room, x, z, 0);
                        if (IsFacingWall(unitItem, house, i, x, z) && idNum < CHOICE_ITEM_MAX) {
                            wallIds[idNum] = unitItem->GetFgNameId();
                            wallRooms[idNum] = i;
                            idNum++;
                        }
                    }
                }
            }
            if (idNum == 0) {
                item = SvFgName::NAME_EMPTY;
            } else {
                u32 index = GetRandom(idNum);
                item = wallIds[index];
                value = wallRooms[index];
            }
        } else {
            return;
        }
    } else if (kind == BONUS_CHOICE_HAPPY_ITEMS) {
        // a happy item of the rooms; the bonus kind after its group
        HappyItemCollector<CHOICE_ITEM_MAX> collect = {ids, 0, saveNo};
        for (u32 i = 0; i < 6; i++) {
            SvRoom* room = static_cast<SvRoom*>(Func30521C(house, static_cast<u8>(i)));
            if (!Func305240(room) || i == SV_ROOM_BASEMENT) {
                continue;
            }
            for (s32 x = 0; x < FLOOR_UNITS; x++) {
                for (s32 z = 0; z < FLOOR_UNITS; z++) {
                    const SvFgName* unitItem = GetItem(room, x, z, 0);
                    if (!ForEachClothes(unitItem, saveNo, collect)) {
                        collect(unitItem);
                    }
                }
            }
            for (s32 x = 0; x < TABLE_UNITS; x++) {
                for (s32 z = 0; z < TABLE_UNITS; z++) {
                    collect(GetItem(room, x, z, 1));
                }
            }
        }
        if (collect.num == 0) {
            item = SvFgName::NAME_EMPTY;
        } else {
            item = ids[GetRandom(collect.num)];
        }
        SvFgName name(static_cast<SvFgName::ID>(item));
        kind = BONUS_KIND_MONTH;
        const item::ParamItemEntry* entry = item::GetParamItemEntry(name);
        if (entry != NULL && entry->group < item::GROUP_NUM) {
            u32 group = entry->group;
            if (group == item::GROUP_LOACH || group == item::GROUP_SNAKEHEAD_SWEETFISH_NAPOLEONFISH ||
                group == item::GROUP_SALMON || group == item::GROUP_BITTERLING_TO_TUNA) {
                kind = BONUS_KIND_SEA_CREATURE;
            } else if (group == item::GROUP_BUTTERFLIES || group == item::GROUP_CICADAS ||
                       group == item::GROUP_RED_DRAGONFLY || group == item::GROUP_MOLE_CRICKET_BAGWORM_DUNG_BEETLE) {
                kind = BONUS_KIND_BUG;
            } else if (group == item::GROUP_VILLAGER_PICTURES) {
                kind = BONUS_KIND_FRIENDSHIP;
            } else if (group == item::GROUP_BIRTHDAY_ITEMS) {
                kind = BONUS_KIND_BIRTHDAY;
            } else if (group == item::GROUP_NEW_YEARS_HATS) {
                kind = BONUS_KIND_LUCKY_COLOR;
            }
        }
    } else {
        return;
    }

    evaluation->houseUnk9 = kind;
    evaluation->hhaItem5 = item;
    evaluation->SetHouseUnk10(static_cast<u8>(value));
}

// 0x00700190 (name is ours)
void EvaluateItemPoints(RoomPoints* points, SvRoom* room, u32 saveNo)
{
    ItemPointsAdder add = {points};
    for (s32 x = 0; x < FLOOR_UNITS; x++) {
        for (s32 z = 0; z < FLOOR_UNITS; z++) {
            const SvFgName* item = GetItem(room, x, z, 0);
            if (!ForEachClothes(item, saveNo, add) && item->IsUsual() && item->Func30B658()) {
                add(item);
            }
        }
    }
    for (s32 x = 0; x < TABLE_UNITS; x++) {
        for (s32 z = 0; z < TABLE_UNITS; z++) {
            const SvFgName* item = GetItem(room, x, z, 1);
            if (item->IsUsual() && item->Func30B658()) {
                add(item);
            }
        }
    }
    add(room->GetWallpaper());
    add(room->GetFlooring());
}

// 0x00700690 (name is ours)
void EvaluateNecessities(u32* points, u8* series, SvPlayerHouse* house, bool isStrict)
{
    // the necessity categories of each series and of all items (a bit per category)
    u8 seriesCategories[item::SERIES_NUM] = {0};
    u8 categories = 0;
    for (u32 i = 0; i < 6; i++) {
        SvRoom* room = static_cast<SvRoom*>(Func30521C(house, static_cast<u8>(i)));
        if (!Func305240(room) || i == SV_ROOM_BASEMENT) {
            continue;
        }
        for (s32 x = 0; x < FLOOR_UNITS; x++) {
            for (s32 z = 0; z < FLOOR_UNITS; z++) {
                const SvFgName* item = GetItem(room, x, z, 0);
                if (!item->IsUsual()) {
                    continue;
                }
                const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
                if (entry == NULL) {
                    continue;
                }
                u32 category = entry->type & 15;
                if (category >= item::FTR_CATEGORY_NUM) {
                    category = 0;
                }
                u32 itemSeries = item::GetSeriesOfEntry(entry);
                switch (category) {
                case item::FTR_CATEGORY_SEATS:
                    seriesCategories[itemSeries] |= 1 << item::FTR_CATEGORY_SEATS;
                    categories |= 1 << item::FTR_CATEGORY_SEATS;
                    break;
                case item::FTR_CATEGORY_DRESSERS:
                    seriesCategories[itemSeries] |= 1 << item::FTR_CATEGORY_DRESSERS;
                    categories |= 1 << item::FTR_CATEGORY_DRESSERS;
                    break;
                case item::FTR_CATEGORY_WARDROBES:
                    seriesCategories[itemSeries] |= 1 << item::FTR_CATEGORY_WARDROBES;
                    categories |= 1 << item::FTR_CATEGORY_WARDROBES;
                    break;
                case item::FTR_CATEGORY_TABLES:
                    seriesCategories[itemSeries] |= 1 << item::FTR_CATEGORY_TABLES;
                    categories |= 1 << item::FTR_CATEGORY_TABLES;
                    break;
                case item::FTR_CATEGORY_BEDS:
                    seriesCategories[itemSeries] |= 1 << item::FTR_CATEGORY_BEDS;
                    categories |= 1 << item::FTR_CATEGORY_BEDS;
                    break;
                }
            }
        }
    }
    *series = item::SERIES_NUM;
    if (categories != NECESSITIES_ALL) {
        *points = 0;
        return;
    }
    if (isStrict) {
        for (u8 s = 0; s < item::SERIES_NUM; s++) {
            if (seriesCategories[s] == NECESSITIES_ALL && s != SERIES_NONE) {
                *series = s;
                *points = 150000;
                return;
            }
        }
        *points = 100000;
    } else {
        for (u8 s = 0; s < item::SERIES_NUM; s++) {
            if (seriesCategories[s] == NECESSITIES_ALL && s != SERIES_NONE) {
                *series = s;
                *points = 5000;
                return;
            }
        }
        *points = 2500;
    }
}

// 0x007008D4 (name is ours)
void UpdateFengShuiTotals()
{
    g_FengShuiMax = FengShuiCounts();
    g_FengShuiSum = FengShuiCounts();
    g_FengShuiAverage = FengShuiCounts();
    u32 num = 0;
    SvPlayerData* players = &GetGardenPlus()->data.players;
    for (u32 i = 0; i < 4; i++) {
        if (!Func302030(players, static_cast<u8>(i))->playerInfo.IsValid()) {
            continue;
        }
        const FengShuiCounts* counts = &g_FengShuiCounts[i];
        num++;
        for (u32 color = 0; color < 3; color++) {
            u16 count = counts->counts[color];
            g_FengShuiSum.counts[color] += count;
            if (g_FengShuiMax.counts[color] < count) {
                g_FengShuiMax.counts[color] = count;
            }
        }
    }
    if (num != 0) {
        for (u32 color = 0; color < 3; color++) {
            g_FengShuiAverage.counts[color] = g_FengShuiSum.counts[color] / num;
        }
    }
}

// 0x007009F4 (name is ours)
void CountFengShuiArea(u16* count, SvRoom* room, u32 saveNo, s32 x0, s32 z0, s32 x1, s32 z1, u32 layer, u32 color)
{
    for (s32 z = z0; z < z1; z++) {
        for (s32 x = x0; x < x1; x++) {
            const SvFgName* item = GetItem(room, x, z, layer);
            FengShuiCounter counter = {count, color, x, z, x0, z0, x1, z1};
            if (!ForEachClothes(item, saveNo, counter) && item->Func30B658()) {
                counter(item);
            }
        }
    }
}

// 0x00700BE4 (name is ours)
void CountFengShuiItem(u16* count, const SvFgName* item, u32 color, s32 x, s32 z, s32 x0, s32 z0, s32 x1, s32 z1)
{
    if (!item->IsUsual() || item->Func30F704()) {
        return;
    }
    ftr::FtrUnits units(item, 4);
    for (u32 i = 1; i < units.GetNum(); i++) {
        s32 unitX = units.GetOffset(i)[0] + x;
        s32 unitZ = units.GetOffset(i)[1] + z;
        if (unitX < x0 || x1 <= unitX || unitZ < z0 || z1 <= unitZ) {
            return;
        }
    }
    if (Func769828(item) == color) {
        ++*count;
    }
    if (Func7699C0(item) == color) {
        ++*count;
    }
}

// 0x00700CE8 (name is ours)
const FengShuiCounts* GetFengShuiCounts(u8 saveNo)
{
    if (saveNo == 4) {
        saveNo = SvGetPlayerSaveNo();
    }
    if (saveNo >= 4) {
        // 0x00953C20 (guard 0x00953C18)
        static FengShuiCounts s_NoCounts;
        s_NoCounts = FengShuiCounts();
        return &s_NoCounts;
    }
    return &g_FengShuiCounts[saveNo];
}

// 0x00700D70 (name is ours)
const FengShuiCounts* GetFengShuiSum()
{
    return &g_FengShuiSum;
}

// 0x00700D7C (name is ours)
const FengShuiCounts* GetFengShuiMax()
{
    return &g_FengShuiMax;
}

// 0x00700D88 (name is ours)
void CountFengShuiItems(FengShuiCounts* counts, SvRoom* room, u32 saveNo, SvPlayerHouse* house, u32 roomIndex)
{
    u32 left;
    u32 top;
    u32 right;
    u32 bottom;
    GetRoomItemBounds(house, &left, &top, &right, &bottom, roomIndex);
    // yellow at the west wall, green at the south wall, red at the east wall (the floor, then the layer on the
    // furniture)
    CountFengShuiArea(&counts->counts[0], room, saveNo, left - 1, top, left + 2, bottom, 0, LUCKY_YELLOW_WEST);
    CountFengShuiArea(&counts->counts[0], room, saveNo, left - 1, top - 1, left + 1, bottom - 1, 1, LUCKY_YELLOW_WEST);
    CountFengShuiArea(&counts->counts[1], room, saveNo, left, bottom - 2, right, bottom + 1, 0, LUCKY_GREEN_SOUTH);
    CountFengShuiArea(&counts->counts[1], room, saveNo, left - 1, bottom - 3, right - 1, bottom - 1, 1,
                      LUCKY_GREEN_SOUTH);
    CountFengShuiArea(&counts->counts[2], room, saveNo, right - 2, top, right + 1, bottom, 0, LUCKY_RED_EAST);
    CountFengShuiArea(&counts->counts[2], room, saveNo, right - 3, top - 1, right - 1, bottom - 1, 1, LUCKY_RED_EAST);
}

// 0x00700F14 (name is ours)
void RecountFengShui(s32 days)
{
    SvPlayerData* players = &GetGardenPlus()->data.players;
    for (u32 i = 0; i < 4; i++) {
        if (!Func302030(players, static_cast<u8>(i))->playerInfo.IsValid()) {
            continue;
        }
        const u8 saveNo = static_cast<u8>(i);
        FengShuiCounts* counts = &g_FengShuiCounts[saveNo];
        *counts = FengShuiCounts();
        SvPlayerHouse* house = GetGardenPlus()->data.townData.playerHouses.Get(saveNo);
        for (u32 j = 0; j < 6; j++) {
            const u8 roomIndex = static_cast<u8>(j);
            SvRoom* room = static_cast<SvRoom*>(Func30521C(house, roomIndex));
            if (Func305240(room)) {
                CountFengShuiItems(counts, room, saveNo, house, roomIndex);
            }
        }
    }
    UpdateFengShuiTotals();
    if (days != 0) {
        EvaluateAll();
    }
    SendLetters();
}

} // namespace hha

// 0x00303C0C (name is ours)
const hha::FengShuiCounts* GetFengShuiAverage()
{
    return &hha::g_FengShuiAverage;
}

// 0x007709D0
u32 hha::ItemSet::GetNum() const
{
    u32 num = 0;
    for (u32 i = 0; i < ITEM_NUM; i++) {
        if (Has(i)) {
            num++;
        }
    }
    return num;
}
