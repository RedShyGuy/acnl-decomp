#pragma once

#include "decomp.h"
#include "Item/item_Api.h"
#include "Sv/dSvFgName.h"
#include "script/dScriptExtern.h"

struct SvMannequin;
struct SvHhaEvaluation;
struct SvPlayerHouse;
struct SvRoom;
namespace script {
class Phrase;
} // namespace script

// The evaluation of the houses by the Happy Home Academy (the points of the rooms by the rules of the academy: themes,
// sets, colors, feng shui, series, happy items, necessities, categories, neatness; the evaluation that Lyle comments on,
// SvPlayer::hhaHouse; the letters of the academy). The rules after the advice of Lyle (NPC_Honma_Commentary
// NPC_HONMA_COMMENTARY_ADVICE_*, SvHhaEvaluation::futureAdvice); namespace, types and names are ours.
namespace hha {

// the advice of the evaluation (SvHhaEvaluation::futureAdvice; after the messages NPC_HONMA_COMMENTARY_ADVICE_*): a
// rule that no room of the house fulfils
enum Advice : u8 {
    ADVICE_POINTS = 0,          // (all rules are fulfilled)
    ADVICE_THEMES = 1,
    ADVICE_SETS = 2,
    ADVICE_COLOR = 3,
    ADVICE_FENG_SHUI = 4,
    ADVICE_SERIES = 5,
    ADVICE_HAPPY_ITEMS = 6,
    ADVICE_NECESSITIES = 7,
    ADVICE_CATEGORIES = 8,
    ADVICE_NEATNESS = 9,
    ADVICE_UNKNOWN_10 = 10,
    ADVICE_NUM = 11,
};

// the kind of the happy item bonus of an item (GetHappyKind; Lyle's bonus message for hhaItem7)
enum HappyKind : u8 {
    HAPPY_KIND_NONE = 0,
    HAPPY_KIND_LUCKY_COLOR = 1,
    HAPPY_KIND_BIRTHDAY = 2,
    HAPPY_KIND_FRIENDSHIP = 3,
    HAPPY_KIND_SEA_CREATURE_FIRST = 4,
    HAPPY_KIND_SEA_CREATURE_LAST = 7,
    HAPPY_KIND_BUG_FIRST = 8,
    HAPPY_KIND_BUG_LAST = 11,
    HAPPY_KIND_FEBRUARY = 12,
    HAPPY_KIND_MARCH = 13,
    HAPPY_KIND_APRIL = 14,
    HAPPY_KIND_MAY = 15,
    HAPPY_KIND_JUNE = 16,
    HAPPY_KIND_AUGUST = 17,
    HAPPY_KIND_OCTOBER = 18,
    HAPPY_KIND_NOVEMBER = 19,
    HAPPY_KIND_DECEMBER = 20,
};

// the kind of the comment of Lyle on hhaItem1/hhaItem2 (houseUnk3/houseUnk5; the value is houseUnk4/houseUnk6): a rule
// that the best room fulfils (ChooseRuleComment; after the messages NPC_HONMA_COMMENTARY_*)
enum CommentKind : u8 {
    COMMENT_KIND_NONE = 0,
    COMMENT_KIND_THEME = 1,      // the interior theme (value: the theme)
    COMMENT_KIND_FULL_SET = 2,   // (value: the series of the set)
    COMMENT_KIND_COLOR = 3,      // value: the color + 1 in STR_Color
    COMMENT_KIND_LUCKY = 4,      // value: the direction of the lucky item
    COMMENT_KIND_SERIES_3 = 5,   // the series points less than 25000 (value: the series)
    COMMENT_KIND_SERIES_2 = 6,   // the series points from 25000
    COMMENT_KIND_SERIES_1 = 7,   // the series points from 30000
    COMMENT_KIND_COLLECTION = 8, // value: 5..9 = the collection (the category)
    COMMENT_KIND_NUM = 9,
};
// the values of COMMENT_KIND_LUCKY: the feng shui color of the item and the wall it stands at
enum LuckyDirection : u8 {
    LUCKY_YELLOW_WEST = 1,
    LUCKY_RED_EAST = 2,
    LUCKY_GREEN_SOUTH = 4,
};

// the bonus or the deduction of hhaItem5 (houseUnk9; the value is houseUnk10; ChooseBonusComment)
enum BonusKind : u8 {
    BONUS_KIND_NONE = 0,
    BONUS_KIND_SEA_CREATURE = 1,
    BONUS_KIND_MONTH = 2,
    BONUS_KIND_BIRTHDAY = 3,
    BONUS_KIND_LUCKY_COLOR = 4,
    BONUS_KIND_FRIENDSHIP = 5,        // a picture of a villager (the villager as a word)
    BONUS_KIND_BUG = 6,
    BONUS_KIND_NECESSITIES_MORE = 7,  // the necessities of one series (value: the series)
    BONUS_KIND_NECESSITIES = 8,       // (value: item::SERIES_NUM)
    BONUS_KIND_DEDUCTION_FLOOR = 9,   // an item on the floor that is not furniture (value: the room)
    BONUS_KIND_DEDUCTION_WALL = 10,   // furniture that faces the wall it stands at (value: the room)
    BONUS_KIND_NUM = 11,
};

// the colors of the items (the two colors of an item: Func769828/Func7699C0; 0: none)
const u32 COLOR_NUM = 15;
// the themes of the items (the theme bits of the item parameters, see ThemeCount::Add)
const u32 THEME_NUM = 8;
// the comment ranks of the items by their points (ChooseCommentItems: 1000, 500, 200, 10, more than 0)
const u32 COMMENT_RANK_NUM = 5;
// the items of a comment rank
const u32 COMMENT_ITEM_MAX = 48;
// the house points the letters of the academy write (the letter callback 0x00188EB8 reads them)
extern s32 g_LetterPoints;

// a set of items: a bit per item (the item index from SvFgName::USUAL_BEGIN)
struct ItemSet {
    // the number of usual items
    static const u32 ITEM_NUM = 0x172B;

    ItemSet() { __builtin_memset(bits, 0, sizeof(bits)); }

    bool Has(u32 index) const { return index < ITEM_NUM && (bits[index >> 3] & (1 << (index & 7))) != 0; }
    // the number of items in the set (an inline copy in the shared code)
    DECOMP_EMIT_COPY DECOMP_NOINLINE u32 GetNum() const // 0x007709D0
    {
        u32 num = 0;
        for (u32 i = 0; i < ITEM_NUM; i++) {
            if (Has(i)) {
                num++;
            }
        }
        return num;
    }
    void Add(const SvFgName* item)
    {
        if (item->IsUsual()) {
            u32 index = item->GetFgNameId() - SvFgName::USUAL_BEGIN;
            bits[index >> 3] |= 1 << (index & 7);
        }
    }

    u8 bits[0x2E6];
};
ASSERT_SIZE(ItemSet, 0x2E6);

// the items of a room by their two colors
struct ColorCount {
    ColorCount() : total(0)
    {
        for (u32 i = 0; i < COLOR_NUM; i++) {
            counts[i] = 0;
        }
    }

    // (src/hha/dHhaItems.cpp) a furniture item (Func30B658, not Func30F704): its colors, the item in the set
    void Add(const SvFgName* item); // 0x001A7D58

    /* 0x000 */ u32 counts[COLOR_NUM];
    /* 0x03C */ u32 total;
    /* 0x040 */ ItemSet items;
};
ASSERT_SIZE(ColorCount, 0x328);

// the items of a room by their themes
struct ThemeCount {
    ThemeCount() : total(0)
    {
        for (u32 i = 0; i < THEME_NUM; i++) {
            counts[i] = 0;
        }
    }

    // (src/hha/dHhaItems.cpp) an item: the bits of its themes, the item in the set
    void Add(const SvFgName* item); // 0x0022DAD4

    /* 0x000 */ u8 counts[THEME_NUM];
    /* 0x008 */ u8 total;
    /* 0x009 */ ItemSet items;
};
ASSERT_SIZE(ThemeCount, 0x2EF);

// the points of a room by the rules
struct RoomPoints {
    // no points (no set series, no series, no category)
    void Reset()
    {
        setSeries = item::SERIES_NUM;
        series = item::SERIES_NUM;
        category = item::FTR_CATEGORY_NUM;
        itemPoints = 0;
        fengShuiPoints = 0;
        colorPoints = 0;
        seriesPoints = 0;
        setPoints = 0;
        categoryPoints = 0;
        clutterNum = 0;
        clutterDeduction = 0;
        themePoints = 0;
        theme = 0;
        color = 0;
        total = 0;
        challengePoints = 0;
        challengeBalance = 0;
    }

    /* 0x00 */ u32 itemPoints;         // the points of the items, the wallpaper and the flooring (EvaluateItemPoints)
    /* 0x04 */ u32 fengShuiPoints;     // 300 per item of the feng shui colors at its wall (CountFengShuiItems)
    /* 0x08 */ u32 colorPoints;
    /* 0x0C */ u32 seriesPoints;
    /* 0x10 */ u32 setPoints;
    /* 0x14 */ u32 categoryPoints;
    /* 0x18 */ u32 clutterNum;         // the items on the floor that are not furniture (not a strict evaluation)
    /* 0x1C */ u32 clutterDeduction;
    /* 0x20 */ u32 themePoints;
    /* 0x24 */ u32 total;              // the points less the deductions (at least 0)
    /* 0x28 */ u32 challengePoints;    // the theme points less the deductions in the theme challenge (at least 0)
    /* 0x2C */ s32 challengeBalance;   // the same without the lower bound
    /* 0x30 */ u8 theme;
    /* 0x31 */ u8 setSeries;           // the series of the complete set (item::SERIES_NUM: none)
    /* 0x32 */ u8 color;
    /* 0x33 */ u8 series;              // (item::SERIES_NUM: none)
    /* 0x34 */ u8 category;            // (item::FTR_CATEGORY_NUM: none)
    /* 0x35 */ u8 pad_0x35[3];
};
ASSERT_SIZE(RoomPoints, 0x38);

// the counts of the items of the feng shui colors at their walls in the house of a player (indexed by the color)
struct FengShuiCounts {
    DECOMP_EMIT_COPY FengShuiCounts() // 0x006FC1A8
    {
        counts[0] = 0;
        counts[1] = 0;
        counts[2] = 0;
    }

    /* 0x0 */ u16 counts[3];
};
ASSERT_SIZE(FengShuiCounts, 0x6);

// the feng shui counts of the player (the own player for the save number of the own player; no player: an empty
// static; Saharah's chance of her own wallpaper and carpet grows with them)
const FengShuiCounts* GetFengShuiCounts(u8 saveNo); // 0x00700CE8
// the average feng shui counts of the players of the town (src/hha/dHha.cpp)
extern FengShuiCounts g_FengShuiAverage;
// the largest / the sum of the feng shui counts of the players (UpdateFengShuiTotals)
const FengShuiCounts* GetFengShuiSum(); // 0x00700D70
const FengShuiCounts* GetFengShuiMax(); // 0x00700D7C
// the maximum, the sum and the average of the feng shui counts of all players
void UpdateFengShuiTotals(); // 0x007008D4
// the items of the feng shui color in the area of a room (mannequins: their clothes) to the count
void CountFengShuiArea(u16* count, SvRoom* room, u32 saveNo, s32 x0, s32 z0, s32 x1, s32 z1, u32 layer,
                       u32 color); // 0x007009F4
// the item at x, z counts for the color if all its units are in the area (each of its two colors once)
void CountFengShuiItem(u16* count, const SvFgName* item, u32 color, s32 x, s32 z, s32 x0, s32 z0, s32 x1,
                       s32 z1); // 0x00700BE4
// the items of the feng shui colors at the walls of a room
void CountFengShuiItems(FengShuiCounts* counts, SvRoom* room, u32 saveNo, SvPlayerHouse* house,
                        u32 roomIndex); // 0x00700D88
// the feng shui counts of all players with a house (all rooms), their totals, when days have passed the evaluation of all
// houses, then the letters of the academy (called by the day change Func103A18 through the branch island 0x00301FAC)
void RecountFengShui(s32 days); // 0x00700F14

// the kind of the happy item bonus of an item (after the groups of the items)
u32 GetHappyKind(const SvFgName* item); // 0x006FC1BC
// the letters of the academy to the players: the gold exteriors and the awards that are not sent yet
void SendLetters(); // 0x006FC324
// the color points of a room (70 % of the items in one color)
void EvaluateColor(RoomPoints* points, SvRoom* room, u32 saveNo); // 0x006FC5F4
// the happy items of the house (7777 points each; not the basement)
void EvaluateHappyItems(u32* points, u32 saveNo); // 0x006FC8B0
// the evaluation of the house of the player
void Evaluate(SvHhaEvaluation* evaluation, u32 saveNo); // 0x006FCC94
// the evaluation of the houses of the players that have one (the theme challenge if the house has a theme) and the
// fullness of the impressive room (houseUnk0)
void EvaluateAll(); // 0x006FFA88
// the evaluation of the house of the player in the theme challenge (the exterior and the rooms by the theme, strict
// deductions and necessities)
void EvaluateThemeChallenge(SvHhaEvaluation* evaluation, u32 saveNo); // 0x006FFCD8
// the series points of a room (eleven items of a series)
void EvaluateSeries(RoomPoints* points, SvRoom* room); // 0x006FD1B4
// the set points of a room (all furniture and fossils of a series)
void EvaluateSet(RoomPoints* points, SvRoom* room, u32 series); // 0x006FD3A4
// the two items of the room that Lyle comments on (hhaItem3/hhaItem4 by their points)
void ChooseCommentItems(SvHhaEvaluation* evaluation, SvRoom* room); // 0x006FD684
// the happy item of the room that Lyle comments on (hhaItem7)
void ChooseHappyItem(SvHhaEvaluation* evaluation, SvRoom* room, u32 saveNo); // 0x006FDAD0
// the category points of a room (three items of a category)
void EvaluateCategories(RoomPoints* points, SvRoom* room); // 0x006FDDA8
// the theme points of a room (70 % of the items in one theme)
void EvaluateTheme(RoomPoints* points, SvRoom* room, u32 saveNo); // 0x006FDF10
// the clutter of a room (items on the floor that are not furniture, furniture that faces a wall it stands at;
// isStrict: larger deductions)
void EvaluateClutter(RoomPoints* points, SvRoom* room, bool isStrict, SvPlayerHouse* house,
                     u32 roomIndex); // 0x006FE238
// the theme points of a room for the theme of the theme challenge (level: the step of the challenge)
void EvaluateChallengeTheme(RoomPoints* points, SvRoom* room, u8 theme, u32 level, u32* best,
                            u32 saveNo); // 0x006FE40C

// a comment of Lyle on the best room (isFirst: hhaItem1 with houseUnk3/houseUnk4, else hhaItem2 with
// houseUnk5/houseUnk6): a random rule the room fulfils and an item of the room for it; the points of the rule are
// cleared, so the second comment takes another rule
void ChooseRuleComment(SvHhaEvaluation* evaluation, RoomPoints* points, SvRoom* room, u32 saveNo, u32 isFirst,
                       SvPlayerHouse* house, u32 roomIndex); // 0x006FE740
// the bonus or the deduction that Lyle comments on (hhaItem5, houseUnk9, houseUnk10): a random one of the
// necessities, the happy items and (with ten deductions or more) the clutter, and an item of the house for it
void ChooseBonusComment(SvHhaEvaluation* evaluation, SvPlayerHouse* house, u32 saveNo, u32 necessities,
                        u8 necessitySeries, u32 happyPoints, u32 clutterNum, u32 clutterDeduction); // 0x006FF164

// the points of the items of a room, of its wallpaper and its flooring (Func74926C of each; mannequins: their clothes)
void EvaluateItemPoints(RoomPoints* points, SvRoom* room, u32 saveNo); // 0x00700190
// the necessities of the house (a seat, a dresser, a wardrobe, a table and a bed on the floors of the rooms, not the
// basement; more points if all five are of one series, that series; isStrict: more points)
void EvaluateNecessities(u32* points, u8* series, SvPlayerHouse* house, bool isStrict); // 0x00700690

// (src/hha/dHhaItems.cpp; names are ours)
// the item is a happy item (for the player of the save number)
bool IsHappyItem(const SvFgName* item, u32 saveNo); // 0x0018958C
// the item is of the theme (the theme bits of its parameters)
bool IsItemOfTheme(const SvFgName* item, u32 theme); // 0x001898B0
// a random item of the theme in a room (mannequins: their clothes)
u16 ChooseThemeItem(SvRoom* room, u32 theme, u32 saveNo); // 0x0017EADC
// a random item of the series in a room (both layers; NAME_EMPTY: none)
u16 ChooseSeriesItem(SvRoom* room, u32 series); // 0x0017AFF4
// the items of the feng shui color in the area of a room (mannequins: their clothes) to ids, their color to colors,
// at most max
void CollectFengShuiItems(SvRoom* room, u32 saveNo, s32 x0, s32 z0, s32 x1, s32 z1, u32 layer, u32 color, u32 max,
                          u16* ids, u8* colors, u32* num); // 0x0017E664
// the callback of the letters (the house points g_LetterPoints as a number)
void LetterCallback(script::Phrase* phrase); // 0x00188EB8
// the item is a mannequin / its index (0..3; the two of Gracie's shop: 0 and 1; others: -1)
bool IsMannequin(const SvFgName* item); // 0x00769FC8
u32 GetMannequinIndex(const SvFgName* item); // 0x0076ACDC
// the bounds of the items of a room (left, top: the first unit; right, bottom: after the last unit)
void GetRoomItemBounds(const SvPlayerHouse* house, u32* left, u32* top, u32* right, u32* bottom,
                       u32 roomIndex); // 0x007171F4

} // namespace hha
