// The item helpers of the Happy Home Academy in the code from 0x0017AFF4 to 0x001898B0 (an own file in the original: far
// from dHha.cpp; all names are ours).
#include "hha/dHha.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsMenuItemExtern.h"
#include "field/field_Extern.h"
#include "Item/item_Api.h"
#include "netgame/dGameFunctions.h"
#include "Npc/dNpcAccessoryModel.h"
#include "script/dPhrase.h"
#include "script/dScriptExtern.h"
#include "script/dWordNumDigit.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "time/time_Api.h"

namespace hha {

namespace {

// the sizes of the two layers of a room (the floor and the items on furniture)
const s32 ROOM_SIZE_FLOOR = 10;
const s32 ROOM_SIZE_ON_FTR = 8;
// the items ChooseSeriesItem and ChooseThemeItem choose from
const u32 CHOOSE_ITEM_MAX = 48;

// adds the item to the feng shui items if it has the color (one of its two colors)
DECOMP_ALWAYS_INLINE void AddFengShuiItem(const SvFgName* item, u32 color, u32 max, u16* ids, u8* colors, u32* num)
{
    if (!item->IsUsual() || item->Func30F704()) {
        return;
    }
    if (Func769828(item) != color && Func7699C0(item) != color) {
        return;
    }
    if (*num < max) {
        ids[*num] = item->GetFgNameId();
        colors[*num] = color;
        (*num)++;
    }
}

// adds the item to the items of the theme
DECOMP_ALWAYS_INLINE void AddThemeItem(const SvFgName* item, u32 theme, u16* ids, u32& num)
{
    if (IsItemOfTheme(item, theme) && num < CHOOSE_ITEM_MAX) {
        ids[num++] = item->GetFgNameId();
    }
}

} // namespace

// 0x0017AFF4 (name is ours)
u16 ChooseSeriesItem(SvRoom* room, u32 series)
{
    u16 ids[CHOOSE_ITEM_MAX];
    u32 num = 0;
    for (s32 x = 0; x < ROOM_SIZE_FLOOR; x++) {
        for (s32 z = 0; z < ROOM_SIZE_FLOOR; z++) {
            const SvFgName* item = room->Func721010(x, z, 0);
            const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
            if (entry != NULL && item::GetSeriesOfEntry(entry) == series && num < CHOOSE_ITEM_MAX) {
                ids[num++] = item->GetFgNameId();
            }
        }
    }
    for (s32 x = 0; x < ROOM_SIZE_ON_FTR; x++) {
        for (s32 z = 0; z < ROOM_SIZE_ON_FTR; z++) {
            const SvFgName* item = room->Func721010(x, z, 1);
            const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
            if (entry != NULL && item::GetSeriesOfEntry(entry) == series && num < CHOOSE_ITEM_MAX) {
                ids[num++] = item->GetFgNameId();
            }
        }
    }
    if (num == 0) {
        return SvFgName::NAME_EMPTY;
    }
    return ids[GetRandom(num)];
}

// 0x0017E664 (name is ours)
void CollectFengShuiItems(SvRoom* room, u32 saveNo, s32 x0, s32 z0, s32 x1, s32 z1, u32 layer, u32 color, u32 max,
                          u16* ids, u8* colors, u32* num)
{
    for (s32 z = z0; z < z1; z++) {
        for (s32 x = x0; x < x1; x++) {
            const SvFgName* item = room->Func721010(x, z, layer);
            if (IsMannequin(item)) {
                const u32 index = GetMannequinIndex(item);
                SvPlayer* player = netgame::Func3038EC(saveNo);
                if (player != NULL) {
                    SvMannequin* mannequin = player->mannequins.Get(index);
                    AddFengShuiItem(mannequin->GetHat(), color, max, ids, colors, num);
                    AddFengShuiItem(mannequin->GetAccessory(), color, max, ids, colors, num);
                    AddFengShuiItem(mannequin->GetTops(), color, max, ids, colors, num);
                    AddFengShuiItem(mannequin->GetBottom(), color, max, ids, colors, num);
                    AddFengShuiItem(mannequin->GetShoes(), color, max, ids, colors, num);
                    AddFengShuiItem(mannequin->GetSocks(), color, max, ids, colors, num);
                }
            } else {
                AddFengShuiItem(item, color, max, ids, colors, num);
            }
        }
    }
}

// 0x0017EADC (name is ours)
u16 ChooseThemeItem(SvRoom* room, u32 theme, u32 saveNo)
{
    u16 ids[CHOOSE_ITEM_MAX];
    u32 num = 0;
    for (s32 x = 0; x < ROOM_SIZE_FLOOR; x++) {
        for (s32 z = 0; z < ROOM_SIZE_FLOOR; z++) {
            const SvFgName* item = room->Func721010(x, z, 0);
            if (IsMannequin(item)) {
                const u32 index = GetMannequinIndex(item);
                SvPlayer* player = netgame::Func3038EC(saveNo);
                if (player != NULL) {
                    SvMannequin* mannequin = player->mannequins.Get(index);
                    AddThemeItem(mannequin->GetHat(), theme, ids, num);
                    AddThemeItem(mannequin->GetAccessory(), theme, ids, num);
                    AddThemeItem(mannequin->GetTops(), theme, ids, num);
                    AddThemeItem(mannequin->GetBottom(), theme, ids, num);
                    AddThemeItem(mannequin->GetShoes(), theme, ids, num);
                    AddThemeItem(mannequin->GetSocks(), theme, ids, num);
                }
            } else {
                AddThemeItem(item, theme, ids, num);
            }
        }
    }
    for (s32 x = 0; x < ROOM_SIZE_ON_FTR; x++) {
        for (s32 z = 0; z < ROOM_SIZE_ON_FTR; z++) {
            AddThemeItem(room->Func721010(x, z, 1), theme, ids, num);
        }
    }
    if (num == 0) {
        return SvFgName::NAME_EMPTY;
    }
    return ids[GetRandom(num)];
}

// 0x00188EB8 (name is ours)
void LetterCallback(script::Phrase* phrase)
{
    script::WordNumDigit number;
    number.Func312CD4(g_LetterPoints, 10, 10, 4);
    phrase->SetTag4_6(number, 0);
}

// 0x0018958C (name is ours)
bool IsHappyItem(const SvFgName* item, u32 saveNo)
{
    if (!item->IsUsual()) {
        return false;
    }
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL) {
        return false;
    }
    u32 group = entry->group;
    if (group >= item::GROUP_NUM) {
        group = 0;
    }
    const nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    if (group == item::GROUP_NEW_YEARS_HATS) {
        // the two hats of the shop
        const SvNewYearHats* hats = &GetGardenPlus()->data.townData.shops.newYearHats;
        for (u32 i = 0; i < 2; i++) {
            const SvFgName hat = Func71CE28(hats, i);
            if (item->IsName(hat.GetFgNameId())) {
                return true;
            }
        }
        return false;
    }
    if (group == item::GROUP_BIRTHDAY_ITEMS) {
        return date.month == netgame::Func3038EC(saveNo)->birthMonth;
    }
    if (group == item::GROUP_VILLAGER_PICTURES) {
        const s32 index = item::GetIndex(*item);
        return Func119114(GetGardenPlus()->data.npcData.villagers.npcs, static_cast<u16>(index)) != NULL;
    }
    if (group == item::GROUP_BUTTERFLIES || group == item::GROUP_LOACH) {
        return time::GetSeason(date) == time::SEASON_SPRING;
    }
    if (group == item::GROUP_CICADAS || group == item::GROUP_SNAKEHEAD_SWEETFISH_NAPOLEONFISH) {
        return time::GetSeason(date) == time::SEASON_SUMMER;
    }
    if (group == item::GROUP_RED_DRAGONFLY || group == item::GROUP_SALMON) {
        return time::GetSeason(date) == time::SEASON_AUTUMN;
    }
    if (group == item::GROUP_MOLE_CRICKET_BAGWORM_DUNG_BEETLE || group == item::GROUP_BITTERLING_TO_TUNA) {
        return time::GetSeason(date) == time::SEASON_WINTER;
    }
    if (group == item::GROUP_CHOCOLATE_HEART) {
        return date.month == 2;
    }
    if (group == item::GROUP_FEATHERS) {
        return date.month == 3;
    }
    if (group == item::GROUP_PIC_OF_BLANCA) {
        return date.month == 4;
    }
    if (group == item::GROUP_PINK_CARNATIONS) {
        return date.month == 5;
    }
    if (group == item::GROUP_RED_CARNATIONS) {
        return date.month == 6;
    }
    if (group == item::GROUP_FIREWORKS) {
        return date.month == 8;
    }
    if (group == item::GROUP_HALLOWEEN_MASKS) {
        return date.month == 10;
    }
    if (group == item::GROUP_MUSHROOMS) {
        return date.month == 11 &&
               (item->IsName(SvFgName::NAME_ELEGANT_MUSHROOM) || item->IsName(SvFgName::NAME_RARE_MUSHROOM));
    }
    if (group == item::GROUP_SANTA_OUTFIT) {
        return date.month == 12;
    }
    return false;
}

// 0x001898B0 (name is ours)
bool IsItemOfTheme(const SvFgName* item, u32 theme)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL) {
        return false;
    }
    // the theme bits of the item parameters (the byte 0x1C and 0x1D; which theme is which is unknown)
    switch (theme) {
    case 0:
        return (entry->unk_0x1B[1] >> 1) & 1;
    case 1:
        return (entry->unk_0x1B[2] >> 7) & 1;
    case 2:
        return entry->unk_0x1B[1] & 1;
    case 3:
        return (entry->unk_0x1B[2] >> 6) & 1;
    case 4:
        return (entry->unk_0x1B[2] >> 5) & 1;
    case 5:
        return (entry->unk_0x1B[2] >> 3) & 1;
    case 6:
        return (entry->unk_0x1B[2] >> 4) & 1;
    case 7:
        return (entry->unk_0x1B[2] >> 2) & 1;
    default:
        return false;
    }
}

} // namespace hha

// The helpers below are in other places of the original (their callers are in dHha.cpp and here).
namespace hha {

namespace {

// the id of the item without the flag bit (GetFgNameId, which the copies in the shared code embed)
DECOMP_ALWAYS_INLINE u16 GetIdInline(const SvFgName* item)
{
    return item->id & 0x7FFF;
}

} // namespace

// the bounds of the items of a room by its room and its size (left, top, right, bottom; the sizes of the rooms)
extern const u32 s_RoomItemBounds[6][5][4];
// 0x008900C0
extern const u32 s_RoomItemBounds[6][5][4] = {
    {{3, 5, 7, 9}, {0, 0, 0, 0}, {3, 5, 7, 9}, {2, 3, 8, 9}, {1, 1, 9, 9}},
    {{0, 0, 0, 0}, {0, 0, 0, 0}, {3, 5, 7, 9}, {2, 3, 8, 9}, {1, 1, 9, 9}},
    {{0, 0, 0, 0}, {0, 0, 0, 0}, {3, 5, 7, 9}, {2, 3, 8, 9}, {1, 1, 9, 9}},
    {{0, 0, 0, 0}, {0, 0, 0, 0}, {1, 5, 5, 9}, {1, 3, 7, 9}, {1, 1, 9, 9}},
    {{0, 0, 0, 0}, {0, 0, 0, 0}, {5, 5, 9, 9}, {3, 3, 9, 9}, {1, 1, 9, 9}},
    {{0, 0, 0, 0}, {0, 0, 0, 0}, {3, 5, 7, 9}, {2, 3, 8, 9}, {1, 1, 9, 9}},
};

// 0x001A7D58 (name is ours)
void ColorCount::Add(const SvFgName* item)
{
    if (!item->IsUsual() || !item->Func30B658() || item->Func30F704()) {
        return;
    }
    total++;
    items.Add(item);
    const u32 color0 = Func769828(item);
    const u32 color1 = Func7699C0(item);
    counts[color0]++;
    if (color0 != color1) {
        counts[color1]++;
    }
}

// 0x0022DAD4 (name is ours)
void ThemeCount::Add(const SvFgName* item)
{
    if (!item->IsUsual()) {
        return;
    }
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL) {
        return;
    }
    items.Add(item);
    total++;
    // the theme bits as in IsItemOfTheme
    if (entry->unk_0x1B[1] & 2) {
        counts[0]++;
    }
    if (entry->unk_0x1B[2] & 0x80) {
        counts[1]++;
    }
    if (entry->unk_0x1B[1] & 1) {
        counts[2]++;
    }
    if (entry->unk_0x1B[2] & 0x40) {
        counts[3]++;
    }
    if (entry->unk_0x1B[2] & 0x20) {
        counts[4]++;
    }
    if (entry->unk_0x1B[2] & 8) {
        counts[5]++;
    }
    if (entry->unk_0x1B[2] & 0x10) {
        counts[6]++;
    }
    if (entry->unk_0x1B[2] & 4) {
        counts[7]++;
    }
}

// (a copy in the shared code)
// 0x007171F4 (name is ours)
void GetRoomItemBounds(const SvPlayerHouse* house, u32* left, u32* top, u32* right, u32* bottom, u32 roomIndex)
{
    const SvRoom* room = roomIndex < 6 ? &house->rooms[roomIndex] : &house->rooms[0];
    const u32* bounds = s_RoomItemBounds[roomIndex][room->flags.roomSize];
    *left = bounds[0];
    *top = bounds[1];
    *right = bounds[2];
    *bottom = bounds[3];
}

// (a copy in the shared code)
// 0x00769FC8 (name is ours)
bool IsMannequin(const SvFgName* item)
{
    const u16 id = GetIdInline(item);
    return id == SvFgName::NAME_MANNEQUIN_1 || id == SvFgName::NAME_MANNEQUIN_2 || id == SvFgName::NAME_MANNEQUIN_3 ||
           id == SvFgName::NAME_MANNEQUIN_4 || id == SvFgName::NAME_GRACIE_DISPLAY_MANNEQUIN_1 ||
           id == SvFgName::NAME_GRACIE_DISPLAY_MANNEQUIN_2;
}

// (a copy in the shared code; the two mannequins of Gracie's shop give 0 and 1, others -1)
// 0x0076ACDC (name is ours)
u32 GetMannequinIndex(const SvFgName* item)
{
    switch (GetIdInline(item)) {
    case SvFgName::NAME_MANNEQUIN_1:
        return 0;
    case SvFgName::NAME_MANNEQUIN_2:
        return 1;
    case SvFgName::NAME_MANNEQUIN_3:
        return 2;
    case SvFgName::NAME_MANNEQUIN_4:
        return 3;
    case SvFgName::NAME_GRACIE_DISPLAY_MANNEQUIN_1:
        return 0;
    case SvFgName::NAME_GRACIE_DISPLAY_MANNEQUIN_2:
        return 1;
    default:
        return static_cast<u32>(-1);
    }
}

} // namespace hha
