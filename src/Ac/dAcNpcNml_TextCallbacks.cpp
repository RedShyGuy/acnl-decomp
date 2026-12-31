// The text callbacks and text filters of the talk of the villagers (AcNpcNml::TalkRcpt sets them as
// NpcTalkRecept::TextCallback / TextFilter; they pick the candidates among the texts of a message file) and the
// helpers of the approach C of the villagers. All names are ours.
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Npc/dNpcVillager.h"
#include "Other/dMailLoadAdapt.h"
#include "Player/dPlayerApi.h"
#include "Player/dPlayerWork.h"
#include "Search/dSearchCandCore.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerInventory.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "event/event_Extern.h"
#include "field/field_Extern.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Api.h"
#include "time/time_Api.h"

namespace {

// (inline in the original) the last talk topic of the personality of the last approach is no candidate, unless it is
// the only one
inline void RemoveLastTalkTopic(SearchCandCore* cand)
{
    if (g_NpcNmlMessage.personality >= 8) {
        return;
    }
    const NpcNmlTalkFile* last = Func51D36C(g_NpcNmlMessage.personality);
    if (!last->name.isEqual(g_NpcNmlMessage.file)) {
        return;
    }
    cand->Remove(last->index);
    if (cand->m_RestNum == 0) {
        cand->Add(last->index);
    }
}

// (inline in the original) the size of the house of a player as the room talk counts it (SvPlayerHouse::GetLevel: 0..9) for the
// texts first (size 0 and 1) .. first + 6 (size 9)
inline void AddHouseSizeText(SearchCandCore* cand, const SvPlayerHouse* house, s32 first)
{
    switch (house->GetLevel()) {
    case 2:
        cand->Add(first + 1);
        break;
    case 3:
        cand->Add(first + 2);
        break;
    case 4:
        cand->Add(first + 3);
        break;
    case 5:
        cand->Add(first + 4);
        break;
    case 6:
    case 7:
    case 8:
        cand->Add(first + 5);
        break;
    case 9:
        cand->Add(first + 6);
        break;
    default:
        cand->Add(first);
        break;
    }
}

// the number of the bits of the candidates the room talk keeps
const u32 ROOM_TEXT_NUM = 17;
// the number of the bits of the candidates NNPC_Re30days keeps
const u32 RE30DAYS_TEXT_NUM = 7;

} // namespace

// 0x00169B5C (name is ours)
void SelectTextReQ03(SearchCandCore* cand)
{
    cand->Clear();
    cand->Add(g_NpcNmlTalkValues.unk_0x1C);
}

// 0x0016C52C (name is ours)
void SelectTextAiSpot(SearchCandCore* cand)
{
    cand->Clear();
    cand->Add(0);
    switch (stage::GetCurrent()) {
    case stage::NAME_DOWNTOWN:
        cand->Add(1);
        break;
    case stage::NAME_CLUB444_LIVE:
        cand->Add(2);
        break;
    case stage::NAME_CLUB444_DJKK:
        cand->Add(3);
        break;
    case stage::NAME_MUSEUM_INSECT_0:
    case stage::NAME_MUSEUM_INSECT_1:
    case stage::NAME_MUSEUM_INSECT_2:
        cand->Add(4);
        break;
    case stage::NAME_MUSEUM_FISH_0:
    case stage::NAME_MUSEUM_FISH_1:
    case stage::NAME_MUSEUM_FISH_2:
        cand->Add(5);
        break;
    case stage::NAME_MUSEUM_FOSSIL_0:
    case stage::NAME_MUSEUM_FOSSIL_1:
    case stage::NAME_MUSEUM_FOSSIL_2:
        cand->Add(6);
        break;
    case stage::NAME_MUSEUM_PICTURE_0:
    case stage::NAME_MUSEUM_PICTURE_1:
        cand->Add(7);
        break;
    case stage::NAME_CONVENIENCE_STORE:
        cand->Add(8);
        break;
    case stage::NAME_SUPERMARKET:
        cand->Add(9);
        break;
    case stage::NAME_HOME_CENTER:
        cand->Add(10);
        break;
    case stage::NAME_DEPARTMENT_STORE_1F:
        if (g_NpcNmlTalkValues.unk_0x3) {
            cand->Add(12);
        } else {
            cand->Add(11);
        }
        break;
    case stage::NAME_TAILOR:
        cand->Add(13);
        break;
    default:
        break;
    }
}

// 0x0016C860 (name is ours)
bool IsTextInRange(const script::TalkAttribute* attribute, s32 index)
{
    (void)attribute;
    return index >= g_NpcNmlTalkValues.unk_0xC && index <= g_NpcNmlTalkValues.unk_0x10;
}

// 0x0016E198 (name is ours)
void SelectTextRe7days(SearchCandCore* cand)
{
    cand->Clear();
    if (g_NpcNmlTalkValues.unk_0x18 > 7) {
        cand->Add(0);
        cand->Add(1);
        cand->Add(2);
    } else {
        cand->Add(3);
        cand->Add(4);
        cand->Add(5);
    }
}

// 0x0016E208 (name is ours)
void SelectTextReSitting(SearchCandCore* cand)
{
    cand->Clear();
    if (static_cast<u32>(g_NpcNmlTalkValues.unk_0x24) < 3) {
        cand->Add(g_NpcNmlTalkValues.unk_0x24);
    } else {
        cand->Add(0);
    }
}

// 0x001702F0 (name is ours)
void SelectTextNotLastTopic(SearchCandCore* cand)
{
    RemoveLastTalkTopic(cand);
}

// 0x00170548 (name is ours)
void SelectTextRe30days(SearchCandCore* cand)
{
    BitSet32 texts;
    texts.Init(RE30DAYS_TEXT_NUM, false);
    for (s32 i = 0; i < static_cast<s32>(RE30DAYS_TEXT_NUM); i++) {
        if (cand->IsSet(i)) {
            texts.Add(i);
        }
    }
    cand->Clear();
    if (g_NpcNmlTalkValues.unk_0x18 > 365) {
        cand->Add(0);
        return;
    }
    if (g_NpcNmlTalkValues.unk_0x18 > 30) {
        for (s32 i = 1; i <= 3; i++) {
            if (texts.Test(i)) {
                cand->Add(i);
            }
        }
    } else {
        for (s32 i = 4; i <= 6; i++) {
            if (texts.Test(i)) {
                cand->Add(i);
            }
        }
    }
}

// 0x00170650 (name is ours)
void SelectTextSpMuseum(SearchCandCore* cand)
{
    cand->Clear();
    cand->Add(g_NpcNmlTalkValues.unk_0x2);
}

// 0x00171D78 (name is ours)
void SelectTextRoom(SearchCandCore* cand)
{
    BitSet32 texts;
    texts.Init(ROOM_TEXT_NUM, false);
    for (s32 i = 0; i < static_cast<s32>(ROOM_TEXT_NUM); i++) {
        if (cand->IsSet(i)) {
            texts.Add(i);
        }
    }
    cand->Clear();
    switch (g_NpcNmlRoomValues.unk_0x0) {
    case 0:
        for (s32 i = 0; i < 5; i++) {
            if (texts.Test(i)) {
                cand->Add(i);
            }
        }
        break;
    case 1:
        if (g_NpcNmlRoomValues.unk_0x8) {
            for (s32 i = 8; i < 11; i++) {
                if (texts.Test(i)) {
                    cand->Add(i);
                }
            }
        } else {
            switch (g_NpcNmlRoomValues.unk_0x4) {
            case 2:
                cand->Add(14);
                break;
            case 3:
                cand->Add(15);
                break;
            case 4:
                cand->Add(16);
                break;
            default:
                for (s32 i = 5; i < 8; i++) {
                    if (texts.Test(i)) {
                        cand->Add(i);
                    }
                }
                break;
            }
        }
        break;
    case 2:
        for (s32 i = 11; i < 14; i++) {
            if (texts.Test(i)) {
                cand->Add(i);
            }
        }
        break;
    }
    RemoveLastTalkTopic(cand);
}

// 0x0017485C (name is ours)
void SelectTextDreamField(SearchCandCore* cand)
{
    cand->Clear();
    cand->Add(0);
    SvPlayer* player;
    SvNpc* npc;
    if (g_NpcNmlTalkValues.villagerId != 0xFFFF && (player = PlayerGetOwnSvPlayer()) != NULL &&
        (npc = Func119114(GetGardenPlus()->data.npcData.villagers.npcs, g_NpcNmlTalkValues.villagerId)) != NULL) {
        const u16 villagerId = npc->npc.villagerId;
        if (Func10E35C(villagerId) && Func76EA14(player, villagerId)) {
            cand->Add(1);
        } else if (Func11A7DC(npc, &player->playerInfo)) {
            cand->Add(2);
        } else {
            cand->Add(3);
        }
    }
    SvPlayerData* players = &GetGardenPlus()->data.players;
    const SvPlayer* other = players->FindFirstNamedPlayer();
    if (other != NULL) {
        cand->Add(11);
        const SvPlayerHouse* house = PlayerGetHouse(other);
        if (house != NULL) {
            // (the original calls it twice and drops the first result)
            house->GetLevel();
            AddHouseSizeText(cand, house, 4);
        }
    }
    if (g_NpcNmlTalkValues.unk_0x4 == 4) {
        return;
    }
    other = Func302030(players, g_NpcNmlTalkValues.unk_0x4);
    if (other == NULL) {
        return;
    }
    cand->Add(19);
    const SvPlayerHouse* house = PlayerGetHouse(other);
    if (house == NULL) {
        return;
    }
    house->GetLevel();
    AddHouseSizeText(cand, house, 12);
}

// 0x00178AF8 (name is ours)
void SelectTextFreeFNewyear(SearchCandCore* cand)
{
    // the villagers of the race of the animal of the new year say that it is their year
    const u8 zodiac = time::GetZodiac(time::GetCurrentDate()->year);
    switch (g_NpcNmlTalkValues.race) {
    case RACE_MOUSE:
    case RACE_HAMSTER:
        if (zodiac == time::ZODIAC_RAT) {
            cand->Add(0);
        }
        break;
    case RACE_BULL:
    case RACE_COW:
        if (zodiac == time::ZODIAC_OX) {
            cand->Add(1);
        }
        break;
    case RACE_TIGER:
        if (zodiac == time::ZODIAC_TIGER) {
            cand->Add(2);
        }
        break;
    case RACE_RABBIT:
        if (zodiac == time::ZODIAC_RABBIT) {
            cand->Add(3);
        }
        break;
    case RACE_HORSE:
        if (zodiac == time::ZODIAC_HORSE) {
            cand->Add(4);
        }
        break;
    case RACE_SHEEP:
        if (zodiac == time::ZODIAC_SHEEP) {
            cand->Add(5);
        }
        break;
    case RACE_MONKEY:
        if (zodiac == time::ZODIAC_MONKEY) {
            cand->Add(6);
        }
        break;
    case RACE_DUCK:
    case RACE_CHICKEN:
    case RACE_BIRD:
    case RACE_OSTRICH:
    case RACE_EAGLE:
    case RACE_PENGUIN:
        if (zodiac == time::ZODIAC_ROOSTER) {
            cand->Add(7);
        }
        break;
    case RACE_DOG:
    case RACE_WOLF:
        if (zodiac == time::ZODIAC_DOG) {
            cand->Add(8);
        }
        break;
    default:
        break;
    }
}

// 0x00179C7C (name is ours)
bool IsTextOfReactionValue(const script::TalkAttribute* attribute, s32 index)
{
    (void)attribute;
    const s32 reaction = g_NpcNmlTalkValues.unk_0x20;
    return index == reaction;
}

// 0x0016C36C (name is ours)
bool RemoveHistoryItems(SvFgNameSet* set, const SvNpcHomeHistory* history)
{
    if (history != NULL) {
        for (u32 i = 0; i < 8; i++) {
            const SvFgName* item = &history->unk_0x62[i];
            if (item->IsEmpty()) {
                break;
            }
            if (set->IsSet(*item) && !set->RemoveFgName(item)) {
                return false;
            }
        }
        for (u32 i = 0; i < 8; i++) {
            const SvFgName* item = &history->unk_0x82[i];
            if (item->IsEmpty()) {
                break;
            }
            if (set->IsSet(*item) && !set->RemoveFgName(item)) {
                return false;
            }
        }
    }
    return set->Func302FC0() != 0;
}

// 0x001711A8 (name is ours)
SvFgName PickApproachCItem(SvNpc* npc, const SvNpcHomeHistory* history, bool isFromPockets, const SvFgName* notItem,
                           u8* slotOut)
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    bool isNoInsect = false;
    bool isNoFish = false;
    bool isNoFurniture = false;
    if (player != NULL && npc != NULL) {
        const SvPlayerUnk8D4C* request = Func76EC30(player, npc);
        if (request != NULL && request->unk_0x9 == 0) {
            if (request->unk_0xE < 3) {
                isNoInsect = true;
            } else {
                isNoFish = true;
            }
        } else {
            const SvPlayerUnk8D6C* other = Func76ED18(player, npc);
            if (other != NULL && other->unk_0x9 == 0) {
                isNoFurniture = true;
            }
        }
    }
    if (isFromPockets) {
        if (player == NULL) {
            return SvFgName::s_Empty;
        }
        BitSet32 slots;
        slots.Init(SvPlayerInventory::SIZE, false);
        const SvPlayerInventory* inventory = &player->inventory;
        for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
            SvFgName item = *inventory->GetItem(i);
            if (inventory->GetAppearance(i) != SvPlayerInventory::ITEM_APPEARANCE_DEFAULT) {
                continue;
            }
            if (item.IsEmpty() || !item.IsUsual()) {
                continue;
            }
            switch (item.GetKind()) {
            case item::KIND_FISH:
                if (isNoFish) {
                    continue;
                }
                break;
            case item::KIND_INSECT:
                if (isNoInsect) {
                    continue;
                }
                break;
            case item::KIND_DUMMY_FTR:
                if (item.Func3107F4() || isNoFurniture) {
                    continue;
                }
                break;
            case item::KIND_DUMMY_WALL:
            case item::KIND_CARPET:
            case item::KIND_TOPS:
                if (item.Func3107F4()) {
                    continue;
                }
                break;
            case item::KIND_DIVE_FISH:
            case item::KIND_FOSSIL:
            case item::KIND_ORE:
            case item::KIND_RUDE_ORE:
                break;
            default:
                continue;
            }
            if (Func11B480(history->unk_0x62, &item) || Func11B480(history->unk_0x82, &item)) {
                continue;
            }
            slots.Add(i);
        }
        if (slots.count <= 0) {
            return SvFgName::s_Empty;
        }
        const s32 slot = slots.PickRandom();
        if (slotOut != NULL) {
            *slotOut = slot;
        }
        return *inventory->GetItem(slot);
    }
    SvFgNameSet set;
    if (npc->Func11A1B8() > 0) {
        for (s32 i = 0; i < 4; i++) {
            const SvFgName* item = npc->Func119910(i);
            if (item != NULL && !item->IsEmpty() && !item->Func3107F4()) {
                set.Func302F80(item);
            }
        }
        if (RemoveHistoryItems(&set, history) && set.RemoveFgName(notItem)) {
            return set.PickFgName();
        }
    }
    set.Clear();
    set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, true, false);
    if (!isNoFurniture) {
        set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_BY_SHARE, true, false);
    }
    set.AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_BY_SHARE, true, false);
    set.AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_BY_SHARE, true, false);
    if (RemoveHistoryItems(&set, history)) {
        set.RemoveFgName(notItem);
    }
    return set.PickFgName();
}

// the monster word of a villager by its race and personality (MonsterWord; MONSTER_WORD_NUM is never stored)
// 0x008810CC
extern const u8 s_MonsterWordRows[RACE_NUM][8] = {
    {1, 0, 5, 1, 2, 3, 1, 4}, {2, 1, 3, 2, 5, 2, 0, 3}, {1, 5, 5, 3, 3, 3, 3, 3}, {3, 4, 2, 0, 4, 5, 4, 1},
    {4, 5, 1, 4, 3, 2, 1, 0}, {3, 4, 5, 0, 5, 2, 3, 1}, {0, 2, 3, 2, 4, 1, 5, 2}, {1, 3, 2, 2, 0, 3, 4, 0},
    {5, 0, 1, 5, 2, 0, 0, 2}, {1, 0, 3, 5, 4, 0, 2, 5}, {3, 2, 4, 2, 0, 1, 5, 4}, {2, 4, 0, 3, 1, 1, 4, 5},
    {5, 3, 4, 1, 1, 3, 0, 0}, {0, 1, 4, 4, 2, 3, 1, 2}, {1, 0, 0, 3, 2, 3, 0, 5}, {4, 5, 2, 2, 0, 4, 3, 5},
    {1, 2, 4, 3, 0, 5, 3, 0}, {2, 1, 4, 0, 3, 4, 0, 4}, {2, 5, 5, 1, 0, 1, 2, 4}, {4, 3, 5, 4, 5, 0, 1, 2},
    {5, 4, 2, 1, 5, 0, 3, 2}, {2, 0, 1, 1, 4, 0, 2, 3}, {5, 3, 0, 2, 1, 3, 4, 0}, {2, 4, 3, 0, 5, 4, 5, 1},
    {3, 0, 2, 1, 3, 0, 4, 5}, {0, 1, 5, 3, 2, 4, 0, 5}, {1, 5, 5, 1, 0, 1, 5, 4}, {4, 5, 1, 0, 1, 5, 3, 2},
    {1, 0, 2, 4, 2, 3, 4, 5}, {4, 4, 2, 5, 3, 1, 5, 4}, {3, 2, 0, 3, 4, 4, 5, 1}, {3, 2, 1, 0, 5, 5, 4, 3},
    {1, 0, 5, 2, 1, 4, 2, 0}, {4, 1, 5, 3, 2, 2, 0, 1}, {3, 4, 2, 5, 3, 2, 1, 0},
};

// the rows by the race
// 0x009546AC
const u8* s_MonsterWords[RACE_NUM] = {
    s_MonsterWordRows[0],  s_MonsterWordRows[1],  s_MonsterWordRows[2],  s_MonsterWordRows[3],  s_MonsterWordRows[4],
    s_MonsterWordRows[5],  s_MonsterWordRows[6],  s_MonsterWordRows[7],  s_MonsterWordRows[8],  s_MonsterWordRows[9],
    s_MonsterWordRows[10], s_MonsterWordRows[11], s_MonsterWordRows[12], s_MonsterWordRows[13], s_MonsterWordRows[14],
    s_MonsterWordRows[15], s_MonsterWordRows[16], s_MonsterWordRows[17], s_MonsterWordRows[18], s_MonsterWordRows[19],
    s_MonsterWordRows[20], s_MonsterWordRows[21], s_MonsterWordRows[22], s_MonsterWordRows[23], s_MonsterWordRows[24],
    s_MonsterWordRows[25], s_MonsterWordRows[26], s_MonsterWordRows[27], s_MonsterWordRows[28], s_MonsterWordRows[29],
    s_MonsterWordRows[30], s_MonsterWordRows[31], s_MonsterWordRows[32], s_MonsterWordRows[33], s_MonsterWordRows[34],
};

namespace {
// (inline in GetMonsterMaskOf)
inline u32 GetMonsterWordInline(const SvNpc* npc)
{
    const u32 personality = Func2FE510(npc);
    const u32 race = GetRaceOfEntry(event::g_UnknownA84AEC.GetEntry(npc->npc.villagerId)) & 0xFF;
    if (personality < 8 && race < RACE_NUM) {
        return s_MonsterWords[race][personality];
    }
    return MONSTER_WORD_NUM;
}
} // namespace

// 0x00175438 (name is ours)
u32 GetMonsterWord(const SvNpc* npc)
{
    return GetMonsterWordInline(npc);
}

namespace {
// the price the fallback items of PickInteriorItemForHistory have at least
const u32 INTERIOR_ITEM_MIN_PRICE = 2000;

inline void AddInteriorItems(SvFgNameSet* set)
{
    set->AddInteriorOfPick(8, false, true, true, true);
    set->Func2FC32C();
    set->SetupFgNameSet(item::GROUP_FEATURED_FURNITURE);
    set->SetupFgNameSet(item::GROUP_UNKNOWN_28);
}
} // namespace

// 0x0017676C (name is ours)
SvFgName PickInteriorItemForHistory(const SvNpcHomeHistory* history)
{
    SvFgNameSet set;
    AddInteriorItems(&set);
    if (history != NULL) {
        SvPlayer* player = GetGardenPlus()->data.players.Find(&history->unk_0x0.playerData);
        if (!set.RemoveUnlocked(player)) {
            AddInteriorItems(&set);
            set.KeepUnlocked(NULL);
            set.KeepPriceAtLeast(INTERIOR_ITEM_MIN_PRICE);
        }
        for (s32 j = 0; j < 2; j++) {
            const SvFgName* list = j != 0 ? history->unk_0x82 : history->unk_0x62;
            for (u32 i = 0; i < 8; i++) {
                if (list[i].IsEmpty()) {
                    break;
                }
                set.RemoveFgName(&list[i]);
            }
        }
    }
    return set.PickFgName();
}

// 0x0016F0BC (name is ours)
bool IsMonsterMask(const SvFgName* fg)
{
    for (s32 i = 0; i < MONSTER_WORD_NUM; i++) {
        if (fg->IsName(s_MonsterMasks[i])) {
            return true;
        }
    }
    return false;
}

// 0x0017EE4C (name is ours)
SvFgName GetMonsterMaskOf(const SvNpc* npc)
{
    const u32 word = GetMonsterWordInline(npc);
    if (word != MONSTER_WORD_NUM) {
        return SvFgName(static_cast<SvFgName::ID>(s_MonsterMasks[word]));
    }
    return SvFgName::s_Empty;
}
