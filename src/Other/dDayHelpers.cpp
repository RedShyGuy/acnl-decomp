// Helpers that the day change of the town calls, spread over the binary (Other/dDayHelpers.h; names are ours unless noted).

#include "Other/dDayHelpers.h"

#include "Ac/dAcFtrExtern.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Item/item_Api.h"
#include "Npc/dNpcId.h"
#include "Other/dAddressBook.h"
#include "Other/dCatalogList.h"
#include "Other/dHelpers2F.h"
#include "Other/dDayHelpers2.h"
#include "Other/dHelpers31.h"
#include "Sc/dScStageExtern.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvNpcDay.h"
#include "Other/dHelpers30.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Npc/dNpcNetShareInfo.h"
#include "Sv/dMailItemWord.h"
#include "Sv/dSvPersonalId.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerInventory.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Player/dPlayerWork.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvStrc.h"
#include "field/dFieldBuilderUtil.h"
#include "event/event_Api.h"
#include "field/field_Extern.h"
#include "field/dStrcMap.h"
#include "math/dRandom.h"
#include "netgame/dSaveBlock.h"
#include "netgame/dNetGameMgr.h"
#include "Other/dFriendList.h"
#include "netgame/netgame_Api.h"
#include "ssys/ma/dFileData.h"
#include "stage/stage_Extern.h"
#include "time/time_Extern.h"

#include "Npc/dNpcVillager.h"
#include "Other/dHelpers30.h"
#include "Other/dMailLoadAdapt.h"
#include "Sv/dSvTown.h"
#include "event/event_Extern.h"
#include "script/dScriptExtern.h"
#include "script/dWordCPtrSv.h"
#include "script/dWordFix.h"
#include "time/time_Api.h"
#include "weather/weather_Api.h"
#include "Sv/dSvNpcRequests.h"

#include <cstring>

namespace {
// the players of the town
const u32 TOWN_PLAYER_NUM = 4;
// the design stands of the town
const u32 DESIGN_STAND_NUM = 8;
// no coordinate of a design stand
const u32 DESIGN_STAND_NONE = 0xFFFFFFFF;
// the template of SvMyDesign::ResetToTemplate that the stands get (see there)
const u32 DESIGN_STAND_TEMPLATE = 22;
// the category of Func5CAD4C of the design stands (as in field/dStrcMap.cpp)
const u32 STRC_CATEGORY_DESIGN_STAND = 12;


// (IsSameTownId 0x002FF684, which ARMCC inlines here)
inline bool IsSameTownIdInline(const SvTownId* town, const SvTownId* other)
{
    return town->tid == other->tid && town->region == other->region &&
           std::memcmp(town->dataTownName, other->dataTownName, sizeof(town->dataTownName)) == 0;
}
} // namespace

namespace time {
// 0x0020DEC0
void ClearTimeFlag(s64* time)
{
    // the flag is bit 0 of the byte behind the time (the first byte of SvTownData::unk_0xED84)
    *reinterpret_cast<u8*>(time + 1) &= ~1;
}
} // namespace time

// 0x0023E72C (name is ours)
bool HasAmuletInPockets(const SvPlayerInventory* inventory)
{
    for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
        SvPlayerInventory::ItemAppearance appearance;
        const SvFgName* item = inventory->GetItem(i, &appearance);
        if (appearance == SvPlayerInventory::ITEM_APPEARANCE_DEFAULT && item->IsUsual() &&
            item->GetKind() == item::KIND_AMULET) {
            return true;
        }
    }
    return false;
}

// 0x0027A4FC (name is ours)
void RemoveDesignStandAt(SvDesignStand* stands, u32 x, u32 z)
{
    for (u32 i = 0; i < DESIGN_STAND_NUM; i++) {
        SvDesignStand* stand = &stands[i];
        if (stand->xCoord == x && stand->yCoord == z) {
            stand->pattern.ResetToTemplate(DESIGN_STAND_TEMPLATE);
            stand->xCoord = DESIGN_STAND_NONE;
            stand->yCoord = DESIGN_STAND_NONE;
        }
    }
}

// 0x0027A698 (the design stands that have no structure of their category in the village any more are taken away; days:
// not read)
void Func27A698(SvDesignStand* stands, s32 days)
{
    (void)days;
    bool isPlaced[DESIGN_STAND_NUM] = {};
    AddressBook* book = GetAddressBook(ADDRESS_BOOK_VILLAGE);
    const u32 num = book->GetNum();
    for (u32 i = 0; i < num; i++) {
        const AddressBook::Entry entry = book->Get(i);
        if (Func5CAD4C(entry.structure) != STRC_CATEGORY_DESIGN_STAND) {
            continue;
        }
        for (u32 j = 0; j < DESIGN_STAND_NUM; j++) {
            if (static_cast<u32>(entry.unitX) == stands[j].xCoord && static_cast<u32>(entry.unitZ) == stands[j].yCoord) {
                isPlaced[j] = true;
            }
        }
    }
    for (u32 j = 0; j < DESIGN_STAND_NUM; j++) {
        SvDesignStand* stand = &stands[j];
        if (!isPlaced[j] && stand->xCoord != DESIGN_STAND_NONE && stand->yCoord != DESIGN_STAND_NONE) {
            stand->pattern.ResetToTemplate(DESIGN_STAND_TEMPLATE);
            stand->xCoord = DESIGN_STAND_NONE;
            stand->yCoord = DESIGN_STAND_NONE;
        }
    }
}

namespace netgame {
// 0x0027AA48
void ClearPlayerId(SvPlayerId* id)
{
    std::memset(id, 0, sizeof(*id));
}
} // namespace netgame

// 0x0027AAB0
void Func27AAB0(SvPlayerData* players, s32 days, const nn::fnd::DateTimeParameters* today)
{
    Func5C7230();
    for (u32 i = 0; i < TOWN_PLAYER_NUM; i++) {
        SvPlayer* player = &players->players[i];
        if (player->playerInfo.IsValid()) {
            Func6BD5A8(player, days, today, static_cast<u8>(i));
        }
    }
}

// 0x0027AC80
SvPlayer* Func27AC80(SvPlayerData* players, const SvNpcRef* npc)
{
    if (!Func302050(npc)) {
        return NULL;
    }
    for (s32 i = 0; i < static_cast<s32>(TOWN_PLAYER_NUM); i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL || !Func302050(npc)) {
            continue;
        }
        SvPlayerUnk8E08* data = &player->unk_0x8E08;
        if (Func309DC8(data) && data->unk_0x9 < 3 && IsVillagerOfPlayerUnk8E08(data, npc) && data != NULL) {
            return player;
        }
    }
    return NULL;
}

// 0x0027AD3C
SvPlayer* Func27AD3C(SvPlayerData* players, const SvNpcRef* npc)
{
    if (!Func302050(npc)) {
        return NULL;
    }
    for (s32 i = 0; i < static_cast<s32>(TOWN_PLAYER_NUM); i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL || !Func302050(npc)) {
            continue;
        }
        const s32 villager = Func118CB4(GetGardenPlus()->data.npcData.npcs, npc);
        SvPlayerUnk8D4C* data = &player->unk_0x8D4C;
        if (Func309DC8(data) && data->unk_0x9 == 0 && data->unk_0xF == villager && data != NULL) {
            return player;
        }
    }
    return NULL;
}

// 0x0027AE14
SvPlayer* Func27AE14(SvPlayerData* players, const SvNpcRef* npc)
{
    if (!Func302050(npc)) {
        return NULL;
    }
    for (s32 i = 0; i < static_cast<s32>(TOWN_PLAYER_NUM); i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL || !Func302050(npc)) {
            continue;
        }
        const s32 villager = Func118CB4(GetGardenPlus()->data.npcData.npcs, npc);
        SvPlayerUnk8D5C* data = &player->unk_0x8D5C;
        if (Func309DC8(data) && data->unk_0x9 < 2 && data->unk_0xF == villager && data != NULL) {
            return player;
        }
    }
    return NULL;
}

// 0x0027AEEC (the test of Func309DC8 is called, its result not used)
SvPlayer* Func27AEEC(SvPlayerData* players, const SvNpcRef* npc)
{
    if (!Func302050(npc)) {
        return NULL;
    }
    for (s32 i = 0; i < static_cast<s32>(TOWN_PLAYER_NUM); i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL || !Func302050(npc)) {
            continue;
        }
        const s32 villager = Func118CB4(GetGardenPlus()->data.npcData.npcs, npc);
        SvPlayerUnk8D6C* data = &player->unk_0x8D6C;
        Func309DC8(data);
        if (data->unk_0x9 != 1 && data->unk_0x14 == villager && data != NULL) {
            return player;
        }
    }
    return NULL;
}

// 0x0027AFB8
SvPlayer* Func27AFB8(SvPlayerData* players, const SvNpcRef* npc, u32 index)
{
    if (!Func302050(npc)) {
        return NULL;
    }
    for (s32 i = 0; i < static_cast<s32>(TOWN_PLAYER_NUM); i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL) {
            continue;
        }
        if (Func76EE94(player, npc, index) && &player->unk_0x8D84 != NULL) {
            return player;
        }
    }
    return NULL;
}

// 0x0027B07C
void Func27B07C(SvPlayerData* players, s32 days, const nn::fnd::DateTimeParameters* today)
{
    Func5C7230();
    for (u32 i = 0; i < TOWN_PLAYER_NUM; i++) {
        SvPlayer* player = &players->players[i];
        if (player->playerInfo.IsValid()) {
            Func1187E4(player, days, today, static_cast<u8>(i));
        }
    }
}

// 0x0029BDFC (name is ours)
void netgame::NpcInfo::Set(u32 id)
{
    if (id < NPC_ID_VILLAGER_NUM) {
        data[id >> 3] |= 1 << (id & 7);
    }
}

// 0x0029BE24 (name is ours)
void netgame::NpcInfo::Clear()
{
    std::memset(this, 0, sizeof(*this));
}

// 0x0029BE2C (name is ours)
netgame::NpcInfo::NpcInfo()
{
    std::memset(this, 0, sizeof(*this));
}

// 0x0029BE44 (name is ours)
netgame::NpcInfo::~NpcInfo()
{
    // empty (in the original too)
}

// 0x0024BE64
void Func24BE64(SvPlayerBadges* badges, u32 index, u32 value)
{
    if (index < 24) {
        badges->badgeValues[index].Add(value, 0xFFFFFFFF);
    }
}

// 0x0024BE84 (name is ours; no caller in code.bin)
// the first badge whose value reaches the threshold of its next level goes up one level (at most gold, 3)
void RaiseFirstReachedBadgeLevel(SvPlayerBadges* badges)
{
    for (s32 i = 0; i < 24; i++) {
        if (IsBadgeLevelReached(badges, i)) {
            const u8 index = i;
            if (index < 24 && badges->badges[index] < 3) {
                badges->badges[index]++;
            }
            return;
        }
    }
}

// 0x0024BEE0 (name is ours; no caller in code.bin)
// unk_0xE0 goes up by value; once it reaches unk_0xD8, unk_0xD8 is taken from it and unk_0xD8 becomes 0
void AddBadgesUnkE0(SvPlayerBadges* badges, u32 value)
{
    badges->unk_0xE0.Add(value, 0xFFFFFFFF);
    if (badges->unk_0xE0.Get() >= badges->unk_0xD8.Get()) {
        badges->unk_0xE0.Sub(badges->unk_0xD8.Get());
        badges->unk_0xD8.Set(0);
    }
}

// 0x00318A5C
u8 Func318A5C(const SvNpcDataUnk1764E* data)
{
    const u8 value = data->unk_0x8;
    for (s32 i = 0; i < REQUEST_TOPIC_GROUP_NUM; i++) {
        if (value < s_RequestTopicLimits[i]) {
            return i;
        }
    }
    return REQUEST_TOPIC_GROUP_NUM;
}

// 0x00318A94
s8 Func318A94(const SvNpcDataUnk173F0* data, u32 index)
{
    if (index < 3) {
        return static_cast<s8>(data->unk_0x56[index]);
    }
    return -1;
}

// 0x00318FB4
bool Func318FB4(const svqst::TimeCapsule* capsule)
{
    if (capsule->unk_0x9 <= 1) {
        return true;
    }
    if (capsule->unk_0x9 != 3) {
        return false;
    }
    return Func75A6C8(&capsule->time, 1);
}

// (the items of the layout 2 of the grounds)
// 0x00318FDC
bool Func318FDC(FgDataItem* out, u32 size, u32 bg)
{
    g_FgDataLayouts[2].GetItems(out, size, bg);
    return true;
}

// 0x00319750
u32 Func319750(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL) {
        return true;
    }
    return !Func749260(entry);
}

// 0x00323894
bool SvPlayerInventory::SetAppearance(u32 index, ItemAppearance appearance)
{
    if (index < SIZE) {
        appearances[index] = appearance;
        return true;
    }
    return false;
}

namespace item {
// 0x00A1938C
ssys::ma::FileData g_ItemParamFile;
// 0x00A1939C
ssys::ma::FileData g_KindParamFile;
// 0x00A193AC
ssys::ma::FileData g_OutfitParamFile;

// 0x00536114 (name is ours)
const OutfitParam* GetOutfitParam(const SvFgName* item)
{
    const ParamItemEntry* entry = GetParamItemEntry(*item);
    if (entry == NULL) {
        return NULL;
    }
    u32 kind = entry->paramKind;
    if (kind >= PARAM_KIND_NUM) {
        kind = 0;
    }
    const OutfitParam* params = reinterpret_cast<const OutfitParam*>(g_OutfitParamFile.m_pData);
    if (params != NULL && kind < PARAM_KIND_NUM) {
        return &params[kind];
    }
    return NULL;
}

// 0x00536854 (name after libgarden's item header)
const ParamItemEntry* GetParamItemEntry(const SvFgName& item)
{
    const s32 index = item.GetIndex();
    if (index >= 0) {
        const ParamItemEntry* entries = reinterpret_cast<const ParamItemEntry*>(g_ItemParamFile.m_pData);
        if (entries != NULL && static_cast<u32>(index) < PARAM_ITEM_NUM) {
            return &entries[index];
        }
    }
    return NULL;
}

// 0x005368C0 (name is ours)
const KindParamEntry* GetKindParamEntry(const SvFgName& item)
{
    const ParamItemEntry* entry = GetParamItemEntry(item);
    if (entry == NULL) {
        return NULL;
    }
    u32 kind = entry->kind;
    if (kind >= KIND_NUM) {
        kind = 0;
    }
    const KindParamEntry* params = reinterpret_cast<const KindParamEntry*>(g_KindParamFile.m_pData);
    if (params != NULL && kind < KIND_NUM) {
        return &params[kind];
    }
    return NULL;
}
} // namespace item

// the kinds of items (Func5360A8; the ids without a name in Sv/dSvFgNameList.inc are numbers)
// 0x00878778
const ItemNameRange s_ItemKindInfos[item::KIND_NUM] = {
    {SvFgName::NAME_MII_MASK, SvFgName::NAME_MII_MASK, 1, "Mii"}, // item::KIND_DEFAULT
    {SvFgName::NAME_UNI_DIRECTIONAL_CHAIR_INVISIBLE, SvFgName::NAME_DJ_KK_TABLE, 20, "ClearFtr"}, // item::KIND_CLEAR_FTR
    {SvFgName::NAME_100_BELLS, SvFgName::NAME_99_000_BELLS, 108, "Money"}, // item::KIND_MONEY
    {SvFgName::NAME_EXOTIC_WALL, SvFgName::NAME_POLKA_DOT_WALL, 159, "Wall"}, // item::KIND_DUMMY_WALL
    {SvFgName::NAME_EXOTIC_RUG, SvFgName::NAME_OBSERVATORY_FLOOR, 168, "Carpet"}, // item::KIND_CARPET
    {SvFgName::NAME_EXOTIC_BED, SvFgName::NAME_INSTRUCTION_MANUAL, 1773, "Ftr"}, // item::KIND_DUMMY_FTR
    {SvFgName::NAME_ONE_BALL_TEE, 0x2681, 493, "Tops"}, // item::KIND_TOPS
    {SvFgName::NAME_FESTIVE_DRESS, SvFgName::NAME_FLOWER_FAIRY_DRESS, 107, "OnePiece"}, // item::KIND_ONE_PIECE_OUTFIT
    {SvFgName::NAME_RENTAL_WET_SUIT, SvFgName::NAME_BLUE_WET_SUIT, 9, "TopsWetSuit"}, // item::KIND_TOPS_WET_SUIT
    {SvFgName::NAME_JUNGLE_CAMO_SHORTS, SvFgName::NAME_SHEIK_PANTS, 127, "Bottoms"}, // item::KIND_BOTTOMS
    {SvFgName::NAME_CROCHETED_TIGHTS, SvFgName::NAME_RED_STRIPED_SOCKS, 40, "Socks"}, // item::KIND_SOCKS
    {SvFgName::NAME_BLUE_SNEAKERS, SvFgName::NAME_FLOWER_FAIRY_BOOTS, 71, "Shoes"}, // item::KIND_SHOES
    {SvFgName::NAME_RED_CAP, 0x28F4, 234, "Cap"}, // item::KIND_CAP
    {SvFgName::NAME_BLUE_FRAMES, SvFgName::NAME_OVAL_SHADES, 58, "Acce"}, // item::KIND_ACCE
    {SvFgName::NAME_RENTAL_AXE, SvFgName::NAME_GOLDEN_AXE, 4, "Axe"}, // item::KIND_AXE
    {SvFgName::NAME_RENTAL_NET, SvFgName::NAME_GOLDEN_NET, 4, "Net"}, // item::KIND_NET
    {SvFgName::NAME_RENTAL_ROD, SvFgName::NAME_GOLDEN_ROD, 4, "FishingRod"}, // item::KIND_ROD
    {SvFgName::NAME_RENTAL_SHOVEL, SvFgName::NAME_GOLDEN_SHOVEL, 4, "Scoop"}, // item::KIND_SHOVEL
    {SvFgName::NAME_RENTAL_SLINGSHOT, SvFgName::NAME_GOLDEN_SLINGSHOT, 4, "Pachinko"}, // item::KIND_SLINGSHOT
    {SvFgName::NAME_RENTAL_CAN, SvFgName::NAME_GOLDEN_CAN, 4, "Watering"}, // item::KIND_WATERING_CAN
    {SvFgName::NAME_RENTAL_TOY_HAMMER, SvFgName::NAME_TOY_HAMMER, 2, "PicoPicoHammer"}, // item::KIND_HAMMER
    {SvFgName::NAME_MEGAPHONE, SvFgName::NAME_MEGAPHONE, 1, "Megaphone"}, // item::KIND_MEGAPHONE
    {SvFgName::NAME_TIMER, SvFgName::NAME_TIMER, 1, "Timer"}, // item::KIND_TIMER
    {SvFgName::NAME_SPARKLER, SvFgName::NAME_ROMAN_CANDLE, 2, "Firework"}, // item::KIND_FIREWORK
    {SvFgName::NAME_FOUNTAIN_FIREWORK, SvFgName::NAME_FOUNTAIN_FIREWORK, 1, "PutHanabi"}, // item::KIND_PUT_HANABI
    {SvFgName::NAME_GELATO_UMBRELLA, SvFgName::NAME_FRUIT_PANEL_UMBRELLA, 37, "Umbrella"}, // item::KIND_UMBRELLA
    {SvFgName::NAME_PARTY_POPPER, SvFgName::NAME_PARTY_POPPER, 1, "Cracker"}, // item::KIND_CRACKER
    {SvFgName::NAME_BUBBLE_WAND, SvFgName::NAME_BUBBLE_WAND, 1, "SoapBubble"}, // item::KIND_SOAP_BUBBLE
    {SvFgName::NAME_BUNNY_R_BALLOON, SvFgName::NAME_HEART_P_BALLOON, 24, "Balloon"}, // item::KIND_BALLOON
    {SvFgName::NAME_RED_PINWHEEL, SvFgName::NAME_PINK_PINWHEEL, 8, "Windmill"}, // item::KIND_WINDMILL
    {SvFgName::NAME_BEANS, SvFgName::NAME_BEANS, 1, "Beans"}, // item::KIND_BEANS
    {SvFgName::NAME_GOOD_LUCK_ROLL, SvFgName::NAME_GOOD_LUCK_ROLL, 1, "RiceRoll"}, // item::KIND_RICE_ROLL
    {SvFgName::NAME_VANILLA_SOFT_SERVE, SvFgName::NAME_SWIRL_SOFT_SERVE, 4, "SoftCream"}, // item::KIND_SOFT_CREAM
    {SvFgName::NAME_VANILLA_ICE_CREAM, SvFgName::NAME_MINT_DOUBLE_SCOOP, 4, "CandyCane"}, // item::KIND_CANDY_CANE
    {SvFgName::NAME_BLUE_GLOW_WAND, SvFgName::NAME_KIKI_AND_LALA_WAND, 6, "GlowStick"}, // item::KIND_GLOW_STICK
    {SvFgName::NAME_TWEETER, SvFgName::NAME_TWEETER, 1, "BlowRollItem"}, // item::KIND_BLOW_ROLL_ITEM
    {SvFgName::NAME_COMMON_BUTTERFLY, SvFgName::NAME_SCORPION, 72, "Insect"}, // item::KIND_INSECT
    {SvFgName::NAME_RED_FEATHER, SvFgName::NAME_RAINBOW_FEATHER, 8, "Feather"}, // item::KIND_FEATHER
    {SvFgName::NAME_SNOWFLAKE, SvFgName::NAME_SNOWFLAKE, 1, "SnowCrystal"}, // item::KIND_SNOW_CRYSTAL
    {SvFgName::NAME_BITTERLING, SvFgName::NAME_COELACANTH, 72, "Fish"}, // item::KIND_FISH
    {SvFgName::NAME_SEAWEED, SvFgName::NAME_GIANT_ISOPOD, 30, "DiveFish"}, // item::KIND_DIVE_FISH
    {SvFgName::NAME_BUTTERFLY_PAPER, SvFgName::NAME_NINTENDO_PAPER, 67, "Paper"}, // item::KIND_PAPER
    {SvFgName::NAME_MELODY_PAPER, SvFgName::NAME_MELODY_PAPER, 1, "MelodyPaper"}, // item::KIND_MELODY_PAPER
    {SvFgName::NAME_FOSSIL, SvFgName::NAME_FOSSIL, 1, "BeforeFossil"}, // item::KIND_BEFORE_FOSSIL
    {SvFgName::NAME_AMBER, SvFgName::NAME_ARCHELON_TORSO, 67, "Fossil"}, // item::KIND_FOSSIL
    {SvFgName::NAME_T_REX_MODEL, SvFgName::NAME_ARCHELON_MODEL, 20, "RemakeFossil"}, // item::KIND_REMAKE_FOSSIL
    {SvFgName::NAME_MEGA_CLANKOID, SvFgName::NAME_BREWSTOID, 131, "Haniwa"}, // item::KIND_HANIWA
    {SvFgName::NAME_KK_CHORALE, SvFgName::NAME_KK_BIRTHDAY, 91, "Music"}, // item::KIND_MUSIC
    {0x2186, 0x2188, 3, "MusicMiss"}, // item::KIND_MUSIC_MISS
    {SvFgName::NAME_KK_CHORALE_WALL, SvFgName::NAME_KK_BIRTHDAY_WALL, 91, "MusicWall"}, // item::KIND_MUSIC_WALL
    {SvFgName::NAME_KK_CHORALE_MUSIC_BOX, SvFgName::NAME_KK_BIRTHDAY_MUSIC_BOX, 91, "Orgel"}, // item::KIND_ORGEL
    {SvFgName::NAME_APPLE, SvFgName::NAME_BAMBOO_SHOOT, 13, "Fruit"}, // item::KIND_FRUIT
    {SvFgName::NAME_PERFECT_APPLE, SvFgName::NAME_PERFECT_CHERRY, 5, "GoodFruit"}, // item::KIND_GOOD_FRUIT
    {SvFgName::NAME_ROTTEN_APPLE, SvFgName::NAME_ROTTEN_CHERRY, 5, "BadFruit"}, // item::KIND_BAD_FRUIT
    {SvFgName::NAME_RED_TULIP_BAG, SvFgName::NAME_YELLOW_VIOLET_BAG, 41, "Seed"}, // item::KIND_SEED
    {SvFgName::NAME_SAPLING, SvFgName::NAME_CEDAR_SAPLING, 2, "Seedling"}, // item::KIND_SEEDLING
    {SvFgName::NAME_HOLLY_SHOOT, SvFgName::NAME_SWEET_OLIVE_SHOOT, 8, "SeedlingBush"}, // item::KIND_SEEDLING_BUSH
    {SvFgName::NAME_10_TURNIPS, SvFgName::NAME_100_TURNIPS, 10, "Kabu"}, // item::KIND_KABU
    {SvFgName::NAME_SPOILED_TURNIPS, SvFgName::NAME_SPOILED_TURNIPS, 1, "BadKabu"}, // item::KIND_BAD_KABU
    {SvFgName::NAME_GENERAL_SOLD_OUT_SIGN, SvFgName::NAME_GRACIE_SOLD_OUT_SIGN, 2, "SoldOut"}, // item::KIND_SOLD_OUT
    {SvFgName::NAME_PEARL_OYSTER_SHELL, SvFgName::NAME_OYSTER_SHELL, 10, "Shell"}, // item::KIND_SHELL
    {SvFgName::NAME_EMPTY_CAN, SvFgName::NAME_OLD_TIRE, 3, "Dust"}, // item::KIND_DUST
    {SvFgName::NAME_ELEGANT_MUSHROOM, SvFgName::NAME_FAMOUS_MUSHROOM, 6, "Mushroom"}, // item::KIND_MUSHROOM
    {SvFgName::NAME_FOREST_WALL_MUSHROOMIZED, SvFgName::NAME_MUSH_HANGER_MUSHROOMIZED, 13, "MushFtr"}, // item::KIND_MUSH_FTR
    {SvFgName::NAME_RED_TULIPS_292F, SvFgName::NAME_DANDELION_PUFFS_295B, 45, "Flower"}, // item::KIND_FLOWER
    {SvFgName::NAME_PITFALL_SEED, SvFgName::NAME_TRICKY_PITFALL_SEED, 2, "PitfallSeed"}, // item::KIND_PITFALL_SEED
    {SvFgName::NAME_GOLD_NUGGET, SvFgName::NAME_SILVER_NUGGET, 2, "Ore"}, // item::KIND_ORE
    {SvFgName::NAME_RUBY, SvFgName::NAME_AMETHYST, 4, "RudeOre"}, // item::KIND_RUDE_ORE
    {SvFgName::NAME_BUTTER, SvFgName::NAME_SUGAR, 5, "Foodstuff"}, // item::KIND_FOODSTUFF
    {SvFgName::NAME_BEEHIVE, SvFgName::NAME_BEEHIVE, 1, "Honeycomb"}, // item::KIND_HONEYCOMB
    {SvFgName::NAME_FERTILIZER, SvFgName::NAME_FERTILIZER, 1, "Manure"}, // item::KIND_MANURE
    {SvFgName::NAME_CUSTOM_SHIRT, SvFgName::NAME_CUSTOM_SHIRT, 1, "MyDesignTexture"}, // item::KIND_MY_DESIGN_TEXTURE
    {SvFgName::NAME_PATTERN_EASEL, SvFgName::NAME_CUSTOM_DESIGN_LONG_SLEEVE_DRESS_WALL, 20, "MyDesignObject"}, // item::KIND_MY_DESIGN_OBJECT
    {SvFgName::NAME_WRAPPING_PAPER, SvFgName::NAME_WRAPPING_PAPER, 1, "WrappingPaper"}, // item::KIND_WRAPPING_PAPER
    {SvFgName::NAME_MEDICINE, SvFgName::NAME_MEDICINE, 1, "Medicine"}, // item::KIND_MEDICINE
    {SvFgName::NAME_SIGNATURE_SHEET, SvFgName::NAME_SIGNATURE_SHEET, 1, "SignatureSisyo"}, // item::KIND_SIGNATURE_SISYO
    {SvFgName::NAME_PETITION_FORM, SvFgName::NAME_PETITION_FORM, 1, "SignatureQuest"}, // item::KIND_SIGNATURE_QUEST
    {SvFgName::NAME_PAPER_SCRAP, SvFgName::NAME_PAPER_SCRAP, 1, "SignatureQuestDust"}, // item::KIND_SIGNATURE_QUEST_DUST
    {SvFgName::NAME_LOST_ITEM_BOOK, SvFgName::NAME_LOST_ITEM_PAPER_BAG, 4, "LostQuest"}, // item::KIND_LOST_QUEST
    {SvFgName::NAME_BOOK, SvFgName::NAME_PAPER_BAG, 4, "LostQuestDust"}, // item::KIND_LOST_QUEST_DUST
    {SvFgName::NAME_SANTA_BAG, SvFgName::NAME_SANTA_BAG, 1, "SantaSack"}, // item::KIND_SANTA_SACK
    {SvFgName::NAME_MYSTERY_BAG, SvFgName::NAME_MYSTERY_BAG, 1, "SantaSackDust"}, // item::KIND_SANTA_SACK_DUST
    {SvFgName::NAME_CANDY, SvFgName::NAME_CANDY, 1, "Candy"}, // item::KIND_CANDY
    {SvFgName::NAME_LOLLIPOP, SvFgName::NAME_LOLLIPOP, 1, "Lollipop"}, // item::KIND_LOLLIPOP
    {SvFgName::NAME_DYNAMIC_PAINTING, SvFgName::NAME_GRACEFUL_PAINTING, 25, "Picture"}, // item::KIND_PICTURE
    {SvFgName::NAME_DYNAMIC_PAINTING_FAKE, SvFgName::NAME_GRACEFUL_PAINTING_FAKE, 14, "FakePicture"}, // item::KIND_FAKE_PICTURE
    {SvFgName::NAME_DYNAMIC_PAINTING_WALL, SvFgName::NAME_GRACEFUL_PAINTING_WALL, 25, "PictureWall"}, // item::KIND_PICTURE_WALL
    {SvFgName::NAME_DYNAMIC_PAINTING_FAKE_WALL, SvFgName::NAME_GRACEFUL_PAINTING_FAKE_WALL, 14, "FakePictureWall"}, // item::KIND_FAKE_PICTURE_WALL
    {SvFgName::NAME_BEAUTIFUL_STATUE, SvFgName::NAME_MOTHERLY_STATUE, 8, "Sculpture"}, // item::KIND_SCULPTURE
    {SvFgName::NAME_BEAUTIFUL_STATUE_FAKE, SvFgName::NAME_MOTHERLY_STATUE_FAKE, 8, "FakeSculpture"}, // item::KIND_FAKE_SCULPTURE
    {SvFgName::NAME_FORTUNE_COOKIE, SvFgName::NAME_FORTUNE_COOKIE, 1, "FortuneCookie"}, // item::KIND_FORTUNE_COOKIE
    {SvFgName::NAME_FORTUNE_1, SvFgName::NAME_FORTUNE_57, 57, "PaperFortune"}, // item::KIND_PAPER_FORTUNE
    {SvFgName::NAME_BRONZE_BADGE_SPRITE, SvFgName::NAME_GOLD_BADGE_SPRITE, 3, "Badge"}, // item::KIND_BADGE
    {SvFgName::NAME_RED_MAILBOX, SvFgName::NAME_SWEETS_MAILBOX, 22, "HousePost"}, // item::KIND_HOUSE_POST
    {SvFgName::NAME_ARCHED_CIRCLE_DOOR, SvFgName::NAME_ARCHED_GOLDEN_DOOR, 22, "HouseCircleDoor"}, // item::KIND_HOUSE_CIRCLE_DOOR
    {SvFgName::NAME_BASIC_DOOR, SvFgName::NAME_BAMBOO_DOOR, 21, "HouseRectangleDoor"}, // item::KIND_HOUSE_RECTANGLE_DOOR
    {SvFgName::NAME_RED_ROOF, SvFgName::NAME_GREEN_ROOF, 35, "HouseRoof"}, // item::KIND_HOUSE_ROOF
    {SvFgName::NAME_ROPE_FENCE, SvFgName::NAME_GOLDEN_FENCE, 23, "HouseFence"}, // item::KIND_HOUSE_FENCE
    {SvFgName::NAME_BRICK_EXTERIOR, SvFgName::NAME_GOLDEN_EXTERIOR, 32, "HouseWall"}, // item::KIND_HOUSE_WALL
    {SvFgName::NAME_COLORFUL_GRAVEL, SvFgName::NAME_BROWN_PAVEMENT, 9, "HouseMat"}, // item::KIND_HOUSE_MAT
    {SvFgName::NAME_MANSION, SvFgName::NAME_MODERN_HOUSE, 4, "HouseModel"}, // item::KIND_HOUSE_MODEL
    {SvFgName::NAME_WATER_EGG, SvFgName::NAME_WATER_EGG, 1, "FishEgg"}, // item::KIND_FISH_EGG
    {SvFgName::NAME_DEEP_SEA_EGG, SvFgName::NAME_DEEP_SEA_EGG, 1, "DiveFishEgg"}, // item::KIND_DIVE_FISH_EGG
    {SvFgName::NAME_EARTH_EGG, SvFgName::NAME_EARTH_EGG, 1, "BuryEgg"}, // item::KIND_BURY_EGG
    {SvFgName::NAME_TREE_EGG_2119, SvFgName::NAME_TREE_EGG_2119, 1, "TreeEgg"}, // item::KIND_TREE_EGG
    {SvFgName::NAME_STONE_EGG, SvFgName::NAME_STONE_EGG, 1, "RockEgg"}, // item::KIND_ROCK_EGG
    {SvFgName::NAME_SKY_EGG, SvFgName::NAME_SKY_EGG, 1, "BalloonEgg"}, // item::KIND_BALLOON_EGG
    {SvFgName::NAME_WINNING_TICKET, SvFgName::NAME_WINNING_TICKET, 1, "PrizeTicket"}, // item::KIND_PRIZE_TICKET
    {SvFgName::NAME_GRAND_PRIZE_TICKET, SvFgName::NAME_GRAND_PRIZE_TICKET, 1, "BigPrizeTicket"}, // item::KIND_BIG_PRIZE_TICKET
    {SvFgName::NAME_PRESENT, SvFgName::NAME_PRESENT, 1, "PresentBox"}, // item::KIND_PRESENT_BOX
    {SvFgName::NAME_MAP_SPRITE, SvFgName::NAME_MAP_SPRITE, 1, "Map"}, // item::KIND_MAP
    {SvFgName::NAME_GOLD_TROPHY_SPRITE, SvFgName::NAME_BRONZE_TROPHY_SPRITE, 3, "DummyTrophy"}, // item::KIND_DUMMY_TROPHY
    {SvFgName::NAME_USED_FIREWORK, SvFgName::NAME_USED_FIREWORK, 1, "PutHanabiAfter"}, // item::KIND_PUT_HANABI_AFTER
    {SvFgName::NAME_NORMAL_COFFEE_BEANS, SvFgName::NAME_SUPERB_COFFEE_BEANS, 3, "CoffeeBeans"}, // item::KIND_COFFEE_BEANS
    {SvFgName::NAME_CHOCOLATE_COIN, SvFgName::NAME_CHOCOLATE_COIN, 1, "CoinChoco"}, // item::KIND_COIN_CHOCO
    {SvFgName::NAME_COFFEE, SvFgName::NAME_COFFEE, 1, "Coffee"}, // item::KIND_COFFEE
    {SvFgName::NAME_FIZZY_APPLE_JUICE, SvFgName::NAME_FIZZY_APPLE_JUICE, 1, "SparklingSoda"}, // item::KIND_SPARKLING_SODA
    {SvFgName::NAME_APPLES, SvFgName::NAME_BAMBOO_SHOOTS, 13, "MtFruit"}, // item::KIND_MT_FRUIT
    {SvFgName::NAME_PERFECT_APPLES, SvFgName::NAME_PERFECT_CHERRIES, 5, "GoodMtFruit"}, // item::KIND_GOOD_MT_FRUIT
    {SvFgName::NAME_MOVING_BOXES, SvFgName::NAME_MOVING_BOXES_LARGE, 3, "Cardboard"}, // item::KIND_CARDBOARD
    {SvFgName::NAME_BINGO_CARD, SvFgName::NAME_BINGO_CARD, 1, "BingoCard"}, // item::KIND_BINGO_CARD
    {SvFgName::NAME_EXPIRED_BINGO_CARD, SvFgName::NAME_EXPIRED_BINGO_CARD, 1, "BingoCardDust"}, // item::KIND_BINGO_CARD_DUST
    {SvFgName::NAME_TIME_CAPSULE, SvFgName::NAME_TIME_CAPSULE, 1, "TimeCapsule"}, // item::KIND_TIME_CAPSULE
    {SvFgName::NAME_MANNEQUIN_1, SvFgName::NAME_MANNEQUIN_4, 4, "Mannequin"}, // item::KIND_MANNEQUIN
    {SvFgName::NAME_RETAIL_SOLD_OUT_SIGN, SvFgName::NAME_RETAIL_SOLD_OUT_SIGN, 1, "SoldOutRecycle"}, // item::KIND_SOLD_OUT_RECYCLE
    {SvFgName::NAME_TPC_SPRITE, SvFgName::NAME_TPC_SPRITE, 1, "SoPaCa"}, // item::KIND_SO_PA_CA
    {SvFgName::NAME_TRAIN_STATION_LOCKER, SvFgName::NAME_MUSEUM_LOCKER, 2, "DummyLocker"}, // item::KIND_DUMMY_LOCKER
    {SvFgName::NAME_RETAIL_CHAIR_INVISIBLE, SvFgName::NAME_HARVEYS_CHAIR_INVISIBLE, 3, "CanSitChairInAllStage"}, // item::KIND_CAN_SIT_CHAIR_IN_ALL_STAGE
    {SvFgName::NAME_RED_FLOWERS_SPRITE, SvFgName::NAME_ROSES_SPRITE, 7, "TourFlowerDummy"}, // item::KIND_TOUR_FLOWER_DUMMY
    {SvFgName::NAME_TOWEL, SvFgName::NAME_TOWEL, 1, "Towel"}, // item::KIND_TOWEL
    {SvFgName::NAME_MALE_VEST_UNUSED, SvFgName::NAME_FEMALE_VEST_UNUSED, 2, "TopsDefault"}, // item::KIND_TOPS_DEFAULT
    {SvFgName::NAME_NO_BOTTOMS_MALE, SvFgName::NAME_NO_BOTTOMS_FEMALE, 2, "BottomsDefault"}, // item::KIND_BOTTOMS_DEFAULT
    {SvFgName::NAME_PIC_OF_CYRANO, SvFgName::NAME_PIC_OF_LOTTIE, 453, "Bromide"}, // item::KIND_BROMIDE
    {SvFgName::NAME_NOOKLINGS_SOLD_OUT_SIGN_WALL, SvFgName::NAME_GRACIE_SOLD_OUT_SIGN_WALL, 2, "SoldOutWall"}, // item::KIND_SOLD_OUT_WALL
    {SvFgName::NAME_LOST_BOOK_SPRITE, SvFgName::NAME_LOST_BOOK_SPRITE, 1, "Netacho"}, // item::KIND_NETACHO
    {SvFgName::NAME_CHOCOLATE_HEART, SvFgName::NAME_CHOCOLATE_HEART, 1, "Chocolate"}, // item::KIND_CHOCOLATE
    {SvFgName::NAME_SCAVENGER_HUNT_LIST, SvFgName::NAME_SCAVENGER_HUNT_LIST, 1, "RentalList"}, // item::KIND_RENTAL_LIST
    {SvFgName::NAME_MAIL_SPRITE, SvFgName::NAME_MAIL_SPRITE, 1, "HandLetter"}, // item::KIND_HAND_LETTER
    {SvFgName::NAME_PRESENT_FOR_ANOTHER_VILLAGER_SPRITE, SvFgName::NAME_PRESENT_FOR_ANOTHER_VILLAGER_SPRITE, 1, "PresentBoxQuest"}, // item::KIND_PRESENT_BOX_QUEST
    {SvFgName::NAME_REDD_SOLD_OUT_SIGN, SvFgName::NAME_REDD_SOLD_OUT_SIGN, 1, "SoldOutTsunekichi"}, // item::KIND_SOLD_OUT_TSUNEKICHI
    {SvFgName::NAME_1X1_SHOPS_ITEM_HANGUP, SvFgName::NAME_1X2_SHOPS_ITEM_HANGUP, 2, "DummyWall"}, // item::KIND_DUMMY_WALL_2
    {SvFgName::NAME_REDDS_COOKIE, SvFgName::NAME_REDDS_COOKIE, 1, "FortuneTsunekichi"}, // item::KIND_FORTUNE_TSUNEKICHI
    {SvFgName::NAME_DUD_TICKET, SvFgName::NAME_POP_TICKET, 9, "PaperTsunekichi"}, // item::KIND_PAPER_TSUNEKICHI
    {SvFgName::NAME_1X1_MUSEUM_ITEM_PODIUM_FOSSILS, SvFgName::NAME_UNKNOWN_WALLPAPER, 4, "DummyFtr"}, // item::KIND_DUMMY_FTR_2
    {SvFgName::NAME_CLUB_TORTIMER_FORM_SPRITE, SvFgName::NAME_CLUB_TORTIMER_FORM_SPRITE, 1, "RandomTicket"}, // item::KIND_RANDOM_TICKET
    {SvFgName::NAME_GRACIE_DISPLAY_MANNEQUIN_1, SvFgName::NAME_GRACIE_DISPLAY_MANNEQUIN_2, 2, "MannequinGrace"}, // item::KIND_MANNEQUIN_GRACE
    {SvFgName::NAME_FLOWER_SEED_SPRITE, SvFgName::NAME_PALM_SAPLING_SPRITE, 4, "Plant"}, // item::KIND_PLANT
    {SvFgName::NAME_ONE_BALL_TEE_WALL, 0x36BA, 493, "TopsWall"}, // item::KIND_TOPS_WALL
    {SvFgName::NAME_FESTIVE_DRESS_WALL, SvFgName::NAME_FLOWER_FAIRY_DRESS_WALL, 107, "OnePieceWall"}, // item::KIND_ONE_PIECE_WALL
    {SvFgName::NAME_MAGIC_LAMP, SvFgName::NAME_MAGIC_LAMP, 1, "YutaroLamp"}, // item::KIND_YUTARO_LAMP
    {SvFgName::NAME_RETAIL_CUSTOMISE_GIANT_ITEM_SIGN, SvFgName::NAME_RETAIL_CUSTOMISE_GIANT_ITEM_BOX, 2, "RemakeLargeFtr"}, // item::KIND_REMAKE_LARGE_FTR
    {SvFgName::NAME_FRYING_PAN_3729, SvFgName::NAME_FRYING_PAN_3729, 1, "FryingPan"}, // item::KIND_FRYING_PAN
    {SvFgName::NAME_GOOD_LUCK_CHARM, SvFgName::NAME_GOOD_LUCK_CHARM, 1, "Amulet"}, // item::KIND_AMULET
    {SvFgName::NAME_IKADA_TROPHY, SvFgName::NAME_IKADA_TROPHY, 1, "Trophy"}, // item::KIND_TROPHY
    {0x22E0, 0x22E0, 1, "Smp"}, // item::KIND_SMP
};
// (for a kind from item::KIND_NUM on)
// 0x0087A184
const ItemNameRange s_NoItemKindInfo = {SvFgName::NAME_MII_MASK, SvFgName::NAME_IKADA_TROPHY, 0, NULL};

// 0x005360A8
const ItemNameRange* Func5360A8(u8 kind)
{
    return kind < item::KIND_NUM ? &s_ItemKindInfos[kind] : &s_NoItemKindInfo;
}

// 0x005666E4 (armlink removed a call at the start; the body is that of GetRandomF01 0x005666E8)
f32 Func5666E4()
{
    return math::g_Random.GetF32();
}

// 0x005666F8 (the body of math::GetRandomF32 0x005666F4 behind its removed call)
f32 GetRandomF(f32 max)
{
    return math::g_Random.GetF32() * max;
}

// 0x003189EC (not in a dream town: the first active event whose kind has the low bits 0)
u8 Func3189EC()
{
    if (netgame::GetNetgameType() != netgame::TYPE_DREAM) {
        for (event::EventBase* event = event::s_pActiveEvents; event != NULL; event = event->m_pNext) {
            if ((event->m_Info.kind & 3) == 0) {
                return event->m_Info.id;
            }
        }
    }
    return event::EVENT_ID_NONE;
}

// 0x00318B64 (the same villager id and the same two towns)
bool Func318B64(const SvNpcRef* a, const SvNpcRef* b)
{
    return a->villagerId == b->villagerId && IsSameTownIdInline(&a->townData1, &b->townData1) &&
           IsSameTownIdInline(&a->townData2, &b->townData2);
}

// 0x00318ED4 (the time capsule of the player for the villager; NULL: none)
svqst::TimeCapsule* Func318ED4(SvTimeCapsuleList* capsules, const SvNpcRef* npc, SvPlayer* player)
{
    const u32 index = GetGardenPlus()->data.players.GetIndex(player);
    if (index < TOWN_PLAYER_NUM) {
        for (s32 i = 0; i < 2; i++) {
            svqst::TimeCapsule* capsule = &capsules->capsules[index][i];
            const SvNpcRef* ref = &capsule->npc;
            if (ref->villagerId == npc->villagerId && IsSameTownIdInline(&ref->townData1, &npc->townData1) &&
                IsSameTownIdInline(&ref->townData2, &npc->townData2)) {
                return capsule;
            }
        }
    }
    return NULL;
}

// 0x003196E0 (name is ours) an item with a furniture actor of the type 1 of Func7493C4 that is no seat
bool Func3196E0(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL || !Func749394(entry) || Func7493C4(item::GetParamItemEntry(*item)) != 1) {
        return false;
    }
    entry = item::GetParamItemEntry(*item);
    if (entry == NULL || !Func749394(entry)) {
        return false;
    }
    return !IsSeatFurniture(item::GetParamItemEntry(*item));
}

// 0x00319770 (the spot x, z of the layer of the room of the stage becomes active / inactive)
void Func319770(s32 x, s32 z, u8 layer, u32 value, u32 stage)
{
    SvRoomActiveLayers* layers = Func5831D0(stage);
    if (layers == NULL) {
        return;
    }
    u16* row = &layers->layers[layer & 1].activeStates[z & 15];
    const u16 bit = 1 << (x & 15);
    if (value != 0) {
        *row |= bit;
    } else {
        *row &= ~bit;
    }
}

// 0x0031B2A0 (an item with a furniture actor that can carry items on top, Func749354)
bool Func31B2A0(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL || !Func749394(entry)) {
        return false;
    }
    return Func749354(item::GetParamItemEntry(*item));
}

// 0x002BFF98 (the item into the slot of the pockets, as an unwrapped / wrapped item by appearance; isUnlocked: the new and
// the old item become unlocked; the own player with a usual amulet in the pockets gets progress on the initiative
// LuckyItem, not in a dream town)
bool Func2BFF98(SvPlayerInventory* inventory, u32 slot, const SvFgName* item, u32 a, u32 b)
{
    SvFgName oldItem;
    if (!inventory->SetItem(slot, *item, static_cast<SvPlayerInventory::ItemAppearance>(a), &oldItem)) {
        return false;
    }
    if (b != 0) {
        // (the unlocked items follow the pockets in SvPlayer)
        SvPlayerUnlockedItems* unlockedItems = reinterpret_cast<SvPlayerUnlockedItems*>(inventory + 1);
        unlockedItems->Unlock(oldItem, false);
        unlockedItems->Unlock(*item, false);
    }
    SvPlayer* own = g_PlayerWork.own.pPlayer;
    if (own != NULL && &own->inventory == inventory) {
        Func5C7230();
        if (netgame::GetNetgameType() != netgame::TYPE_DREAM && HasAmuletInPockets(inventory)) {
            SvPlayer* player = SvGetCurrentPlayer();
            if (player != NULL) {
                player->initiative.AddProgress(SvInitiative::LuckyItem, 1);
            }
        }
    }
    return true;
}

// 0x002C0468
bool AddMailboxLetter(SvMail* letters, const SvMail* mail)
{
    for (u32 i = 0; i < 10; i++) {
        if (letters[i].Func759120()) {
            letters[i] = *mail;
            return true;
        }
    }
    return false;
}

// 0x002D4FA4 (the item of the box of the island at the index, if it can be in the inventory)
bool Func2D4FA4(SvFgName* islandBox, u32 index, const SvFgName& item)
{
    if (index >= 40) {
        return false;
    }
    SvFgName copy(item);
    if (!copy.PrepareForInventory()) {
        return false;
    }
    islandBox[index] = copy;
    return true;
}

// 0x0032CE3C
void Func32CE3C(SvTownDataUnk1C7A8* data)
{
    if (!time::SvTimeIsValid(&data->unk_0x0) || !Func75A6C8(&data->unk_0x0, 1)) {
        time::SvTimeClear(&data->unk_0x0);
        std::memset(data->designPlayers, 0xFF, sizeof(data->designPlayers));
        std::memset(data->designs, 0, sizeof(data->designs));
    }
    nn::fnd::DateTimeParameters today;
    time::Func3004A8(&today);
    time::SvTimeSet(&data->unk_0x0, today);
}

// 0x004DE31C
void Func4DE31C(u32 unknown)
{
    SvPlayerData* players = &GetGardenData()->players;
    SvNpcData* npcData = GetGardenData()->GetNpcData();
    if (unknown != 0) {
        ClearNpcDataUnk19574List(npcData->unk_0x19574);
    } else {
        ClearNpcDataUnk1767A(&npcData->unk_0x185F6);
        ClearNpcDataUnk19574List(npcData->unk_0x19634);
    }
    for (s32 i = 0; i < TOWN_PLAYER_NUM; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL) {
            continue;
        }
        if (unknown != 0) {
            player->unk_0x8F77.unk_0x1D_1 = 0;
            player->playerFlags.unk_0x28_2 = 0;
        } else {
            player->unk_0x8F77.unk_0x1D_2 = 0;
            player->unk_0x8F77.unk_0x1D_3 = 0;
            player->playerFlags.unk_0x29_4 = 0;
        }
    }
}

// (g_UnknownA83B90+0x7F8 = g_UnknownA84388)
// 0x0051D8A4
s32 Func51D8A4()
{
    return g_UnknownA84388;
}

// 0x0051D8B4 (name is ours; no caller in code.bin, meaning unknown)
// when the id is one of the eleven of the villager manager (g_UnknownA84348), g_UnknownA8439F is cleared and the manager
// gets Func51EE80 with 0
void Func51D8B4(u16 id)
{
    for (s32 i = 0; i < 11; i++) {
        if (g_UnknownA84348[i] == id) {
            g_UnknownA8439F = 0;
            Func51EE80(&g_UnknownA83B90, 0);
            return;
        }
    }
}

// 0x0051D96C
u32 Func51D96C(const SvNpc* npc, const SvNpc* other)
{
    u32 value = 0;
    if (npc != NULL && other != NULL) {
        value = GetVillagerCompatibility(npc, other);
    }
    return value;
}

namespace {
// 0x00881644
const u32 s_UnknownA83B90Limits[8] = {13, 13, 13, 13, 13, 13, 13, 13};
} // namespace

// 0x0051DE78
void Func51DE78(u32 personality)
{
    g_UnknownA8438C = GetRandom(s_UnknownA83B90Limits[personality]);
}

namespace {
const u32 PERSONALITY_NUM = 8;
const u32 ZODIAC_SIGN_NUM = 12;
const u32 ELEMENT_NUM = 4;

// (names are ours) pairs of races (in either order)
// 0x00881548 (64)
const u8 s_FairRacePairs[4][2] = {
    {RACE_SQUIRREL, RACE_MOUSE}, {RACE_SQUIRREL, RACE_HAMSTER}, {RACE_MOUSE, RACE_HAMSTER}, {RACE_HORSE, RACE_DEER},
};
// the value of two personalities
// 0x008815D0
const u8 s_PersonalityCompatibility[PERSONALITY_NUM][PERSONALITY_NUM] = {
    {0x60, 0x08, 0x28, 0x3C, 0x08, 0x28, 0x3C, 0x60}, {0x08, 0x60, 0x3C, 0x28, 0x28, 0x60, 0x08, 0x3C},
    {0x28, 0x3C, 0x60, 0x08, 0x3C, 0x08, 0x60, 0x28}, {0x3C, 0x28, 0x08, 0x60, 0x60, 0x3C, 0x28, 0x08},
    {0x08, 0x28, 0x3C, 0x60, 0x3C, 0x08, 0x60, 0x28}, {0x28, 0x60, 0x08, 0x3C, 0x08, 0x60, 0x28, 0x3C},
    {0x3C, 0x08, 0x60, 0x28, 0x60, 0x28, 0x3C, 0x08}, {0x60, 0x3C, 0x28, 0x08, 0x28, 0x3C, 0x08, 0x60},
};
// the element of a star sign
// 0x00881610
const u8 s_ZodiacElements[ZODIAC_SIGN_NUM] = {1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0};
// the value of two elements
// 0x0088161C
const u8 s_ElementCompatibility[ELEMENT_NUM][ELEMENT_NUM] = {
    {0x80, 0x30, 0x30, 0x00}, {0x30, 0x80, 0x00, 0x30}, {0x30, 0x00, 0x80, 0x30}, {0x00, 0x30, 0x30, 0x80},
};
// 0x0088162C (128)
const u8 s_GoodRacePairs[6][2] = {
    {RACE_DOG, RACE_WOLF},   {RACE_BULL, RACE_COW},  {RACE_KANGAROO, RACE_KOALA},
    {RACE_BEAR, RACE_BEAR_CUB}, {RACE_GOAT, RACE_SHEEP}, {RACE_TIGER, RACE_CAT},
};
// 0x00881638 (0)
const u8 s_BadRacePairs[5][2] = {
    {RACE_DOG, RACE_GORILLA}, {RACE_DOG, RACE_MONKEY}, {RACE_WOLF, RACE_SHEEP}, {RACE_CAT, RACE_MOUSE},
    {RACE_CAT, RACE_HAMSTER},
};

// the pair of the two races in a table (NULL: none, or an invalid race)
inline const u8* FindRacePair(const u8 (*pairs)[2], s32 num, u32 race, u32 other)
{
    if (race >= RACE_NUM || other >= RACE_NUM) {
        return NULL;
    }
    for (s32 i = 0; i < num; i++) {
        const u8* pair = pairs[i];
        if ((pair[0] == race && pair[1] == other) || (pair[0] == other && pair[1] == race)) {
            return pair;
        }
    }
    return NULL;
}
} // namespace

// 0x0051FF20 (name is ours)
u32 GetRaceCompatibility(u32 race, u32 other)
{
    if (race >= RACE_NUM || other >= RACE_NUM) {
        return 0;
    }
    if (FindRacePair(s_GoodRacePairs, 6, race, other) != NULL) {
        return 128;
    }
    if (race == other || FindRacePair(s_FairRacePairs, 4, race, other) != NULL) {
        return 64;
    }
    if (FindRacePair(s_BadRacePairs, 5, race, other) != NULL) {
        return 0;
    }
    return 32;
}

// 0x00520078 (name is ours)
u32 GetVillagerCompatibility(const SvNpc* npc, const SvNpc* other)
{
    u32 value = 0;
    if (Func302050(&npc->npc) && Func302050(&other->npc)) {
        u32 personality = Func2FE510(npc);
        u32 otherPersonality = Func2FE510(other);
        if (personality < PERSONALITY_NUM && otherPersonality < PERSONALITY_NUM) {
            value = s_PersonalityCompatibility[personality][otherPersonality];
        } else {
            value = 0;
        }
        const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.villagerId);
        const VillagerEntry* otherEntry = event::g_UnknownA84AEC.GetEntry(other->npc.villagerId);
        if (entry != NULL && otherEntry != NULL) {
            u32 sign = time::GetZodiacSign(entry->birthMonth >> 4, entry->birthDay);
            u32 otherSign = time::GetZodiacSign(otherEntry->birthMonth >> 4, otherEntry->birthDay);
            u32 element = sign < ZODIAC_SIGN_NUM ? s_ZodiacElements[sign] : ELEMENT_NUM;
            u32 otherElement = otherSign < ZODIAC_SIGN_NUM ? s_ZodiacElements[otherSign] : ELEMENT_NUM;
            u32 elementValue;
            if (element < ELEMENT_NUM && otherElement < ELEMENT_NUM) {
                elementValue = s_ElementCompatibility[element][otherElement];
            } else {
                elementValue = 0;
            }
            value += elementValue;
            value += GetRaceCompatibility(static_cast<u8>(entry->race), static_cast<u8>(otherEntry->race));
        }
    }
    return value;
}

// 0x0056DF70
void MakePlayerName(script::WordFix<9>* word, const char16* name, u32 sex)
{
    script::WordCPtrSv text(name, 9);
    static_cast<script::IWord*>(word)->Copy(text);
    u8 color = sex == 0 ? 1 : 2;
    script::WordInfo* info = static_cast<script::IWord*>(word)->GetInfo();
    if (info != NULL) {
        info->color = color;
    }
}

// 0x00527BD4
bool FindStructureUnit(s32* x, s32* z, u8 structure)
{
    for (u32 i = 0; i < ADDRESS_BOOK_NUM; i++) {
        AddressBook* book = GetAddressBook(static_cast<u8>(i));
        const AddressBook::Iterator end = GetAddressBookEnd(book);
        const AddressBook::Iterator it = FindEntryIf(AddressBook::Iterator(book), end, EntryOfStructure(structure));
        if (it != end) {
            *x = it->unitX;
            *z = it->unitZ;
            return true;
        }
    }
    return false;
}

namespace {
// (inline) one of two flags of a byte by a random roll out of 100: the first below 30, else the second below limit
DECOMP_ALWAYS_INLINE void RollFlagPair(u8* bits, u32 first, u32 second, u32 limit)
{
    u32 roll = GetRandom(100);
    if (roll < 30) {
        *bits |= first;
    } else if (roll < limit) {
        *bits |= second;
    }
}
} // namespace

// (the flags are read byte by byte; the field is one u16 in SvTownData, its bits are not laid out yet)
// 0x002D4CBC
void Func2D4CBC(u16* flags, s32 days)
{
    u8* bits = reinterpret_cast<u8*>(flags);
    u32 limit = 50;
    const nn::fnd::DayOfWeek weekday = time::GetCurrentDate()->dayOfWeek;
    if (weekday == nn::fnd::DAY_OF_WEEK_SUNDAY || weekday == nn::fnd::DAY_OF_WEEK_SATURDAY) {
        limit = 80;
    }
    if (days == 0 && (bits[1] & 0x40) != 0) {
        return;
    }
    *flags = 0;
    RollFlagPair(&bits[0], 0x01, 0x02, limit);
    RollFlagPair(&bits[0], 0x04, 0x08, limit);
    RollFlagPair(&bits[0], 0x10, 0x20, limit);
    RollFlagPair(&bits[0], 0x40, 0x80, limit);
    u32 roll = GetRandom(100);
    if (roll < limit) {
        bits[1] |= 0x01;
    }
    RollFlagPair(&bits[1], 0x02, 0x04, limit);
    roll = GetRandom(100);
    u32 step = (weekday == nn::fnd::DAY_OF_WEEK_SUNDAY || weekday == nn::fnd::DAY_OF_WEEK_SATURDAY) ? 30 : 20;
    if (roll < step) {
        bits[1] |= 0x08;
    } else if (roll < step * 2) {
        bits[1] |= 0x10;
    } else if (step * 3 > roll) {
        bits[1] |= 0x20;
    }
    bits[1] |= 0x40;
}

namespace {
// (inline) the items of a kind in the pockets of a player become the dust version of the item
DECOMP_ALWAYS_INLINE void TurnPocketItemsToDust(SvPlayerInventory* inventory, item::Kind kind, item::Kind dustKind,
                                                SvFgName::Name name)
{
    for (u32 slot = 0; slot < 16; slot++) {
        if (inventory->GetItem(slot)->GetKind() == kind) {
            Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
            SvFgName dust(static_cast<SvFgName::ID>(name));
            dust.ChangeKind(kind, dustKind);
            Func2BFF98(inventory, slot, &dust, 0, 1);
        }
    }
}
} // namespace

// 0x0024C7A4
void Func24C7A4(s32 days)
{
    bool isExpired;
    if (days != 0) {
        SvPlayerData* players = &GetGardenData()->players;
        for (u32 i = 0; i < TOWN_PLAYER_NUM; i++) {
            SvPlayer* player = players->Get(static_cast<u8>(i));
            if (player == NULL) {
                continue;
            }
            TurnPocketItemsToDust(&player->inventory, item::KIND_SANTA_SACK, item::KIND_SANTA_SACK_DUST,
                                  SvFgName::NAME_SANTA_BAG);
            if (player->playerAppearance.playerOutfit.GetHeldItem()->GetKind() == item::KIND_SANTA_SACK) {
                SvFgName dust(static_cast<SvFgName::ID>(SvFgName::NAME_SANTA_BAG));
                dust.ChangeKind(item::KIND_SANTA_SACK, item::KIND_SANTA_SACK_DUST);
                player->playerAppearance.playerOutfit.heldItem = dust;
            }
        }
        isExpired = days < 0;
    } else {
        isExpired = false;
    }

    // the bingo cards of the snow season (it starts in the year before January and February)
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    if (!weather::IsSnowCoverSeasonPart(time::GetSeasonPart(date))) {
        isExpired = true;
    }
    s32 year = date.year;
    if (date.month < 3) {
        year = year == 2012 ? 2050 : year - 1;
    }
    SvPlayerData* players = &GetGardenData()->players;
    for (u32 i = 0; i < TOWN_PLAYER_NUM; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL) {
            continue;
        }
        if (!isExpired && player->specialMail.bingoCardYear == year) {
            continue;
        }
        TurnPocketItemsToDust(&player->inventory, item::KIND_BINGO_CARD, item::KIND_BINGO_CARD_DUST,
                              SvFgName::NAME_BINGO_CARD);
    }
}

// 0x002A7578 (name is ours)
void SvStorageDataUnk153FCCA8::Set(const char* text, const SvStorageDataUnk153FCCB8* data, u8 value)
{
    if (IsAlphanumeric16(text)) {
        code.CopyAlphanumeric16(text);
        unk_0x10 = *data;
        unk_0x27 = 1;
        unk_0x26 = value;
    }
}

// 0x002A75E8 (name is ours)
void SvStorageDataUnk153FCCA8::Clear()
{
    code.Clear();
    unk_0x10.Clear();
    unk_0x26 = 0;
    unk_0x27 = 0;
    unk_0x28 = 0;
}

// 0x002A7610 (name is ours)
// (the original calls Clear of code directly: ARMCC has inlined its constructor)
SvStorageDataUnk153FCCA8::SvStorageDataUnk153FCCA8()
{
    unk_0x26 = 0;
    unk_0x27 = 0;
    unk_0x28 = 0;
}

namespace {
const u32 MANNEQUIN_NUM = 4;
// 0x0095D024 (name is ours) the mannequins the museum sends
const u16 s_MuseumMannequins[MANNEQUIN_NUM] = {
    SvFgName::NAME_MANNEQUIN_2, SvFgName::NAME_MANNEQUIN_1, SvFgName::NAME_MANNEQUIN_4, SvFgName::NAME_MANNEQUIN_3,
};
} // namespace

// 0x002A7720 (name is ours)
SvMannequin* GetHostMannequin(u32 index)
{
    SvPlayer* player = netgame::IsMultiplePlayer() ? SvGetNetPlayer(netgame::PLAYER_NO_HOST) : SvGetCurrentPlayer();
    return player->mannequins.Get(index);
}

// 0x002A775C (name is ours)
// 0x0071CDDC (copy)
SvMannequin* SvPlayerMannequins::Get(u32 index)
{
    return index < MANNEQUIN_NUM ? &items[index] : &items[0];
}

// 0x002A776C (name is ours)
void SvPlayerMannequins::Func2A776C()
{
    for (u32 i = 0; i < MANNEQUIN_NUM; i++) {
        // empty (in the original too)
    }
}

// 0x002A7780 (name is ours)
void SvPlayerMannequins::Clear()
{
    for (u32 i = 0; i < MANNEQUIN_NUM; i++) {
        items[i].Clear();
    }
    letterFlags = 0;
}

// 0x002A77F8
void Func2A77F8()
{
    SvPlayer* player = GetGardenData()->players.Get(0);
    if (player != NULL && player->playerInfo.IsValid()) {
        SendMannequinLetters(&player->mannequins);
    }
}

// 0x002A783C (name is ours)
void SendMannequinLetters(SvPlayerMannequins* mannequins)
{
    u8* flags = &mannequins->letterFlags;
    for (u32 i = 0; i < MANNEQUIN_NUM; i++) {
        const u8 bit = 1 << i;
        if ((*flags & bit) == 0) {
            continue;
        }
        SvPlayer* player = GetGardenData()->players.Get(0);
        SvMail mail;
        SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_MUSEUM_PAPER));
        if (!mail.LoadPlayer("Mail_SP_Museum", 1, &player->playerInfo, &paper, 10, SetFirstPlayerTownWord)) {
            continue;
        }
        SvFgName gift(static_cast<SvFgName::ID>(s_MuseumMannequins[i]));
        mail.Func769154(gift, 0);
        if (!mail.Func2FF418(3, 2, NULL)) {
            continue;
        }
        *flags &= ~bit;
    }
}

// 0x002A7988 (name is ours)
void FindLostMannequins(SvPlayer* player, void* rooms)
{
    u8* flags = &player->mannequins.letterFlags;
    for (u32 i = 0; i < MANNEQUIN_NUM; i++) {
        bool isReceived;
        if (i == 0) {
            isReceived = player->playerFlags.unk_0x11_1;
        } else if (i == 1) {
            isReceived = player->playerFlags.unk_0x16_3;
        } else if (i == 2) {
            isReceived = player->playerFlags.unk_0x16_1;
        } else if (i == 3) {
            isReceived = player->playerFlags.unk_0x16_2;
        } else {
            continue;
        }
        if (!isReceived) {
            continue;
        }
        const u16 name = s_MuseumMannequins[i];
        u32 slot;
        for (slot = 0; slot < 16; slot++) {
            if (player->inventory.GetItem(slot)->IsName(name)) {
                goto owned;
            }
        }
        for (slot = 0; slot < 40; slot++) {
            if (Func720E88(player->islandBox, slot)->IsName(name)) {
                goto owned;
            }
        }
        for (u32 a = 0; a < 3; a++) {
            for (u32 b = 0; b < 6; b++) {
                for (u32 c = 0; c < 10; c++) {
                    if (Func76FEE0(player->dressers, a, b, c)->IsName(name)) {
                        goto owned;
                    }
                }
            }
        }
        for (u32 room = 0; room < 6; room++) {
            void* entry = Func30521C(rooms, static_cast<u8>(room));
            if (!Func305240(entry)) {
                continue;
            }
            for (s32 x = 0; x < 10; x++) {
                for (s32 z = 0; z < 10; z++) {
                    if (Func721010(static_cast<const SvRoom*>(entry), x, z, 0)->IsName(name)) {
                        goto owned;
                    }
                }
            }
        }
        *flags |= 1 << i;
    owned:;
    }
}

namespace {
// (inline) the weed unit of the shared NPC info is cleared
DECOMP_ALWAYS_INLINE void ClearSharedWeedUnit()
{
    NpcNetShareInfo* info = NpcNetShareInfo::s_pInstance;
    if (info != NULL) {
        info->unk_0x9F &= ~3;
        info->unk_0x9E = 0;
    }
}

// (inline) the flag of the town is cleared unless it is Weeding Day
DECOMP_ALWAYS_INLINE void ClearTownFlagA6UnlessWeedingDay()
{
    if (!event::IsActive(event::EVENT_ID_WEEDING_DAY)) {
        GetGardenData()->townData.townFlags.unk_0xA_6 = 0;
    }
}

// (inline) the counter in the bits 0..2 of the weeding flags goes down by days (not below 0)
DECOMP_ALWAYS_INLINE void CountDownWeedingDays(u8* flags, u32 days)
{
    for (u32 i = 0; i < days; i++) {
        if ((*flags & 7) != 0) {
            (*flags)--;
        }
    }
}
} // namespace

// (the weeding flags townData.weedingFlags: bits 0..2 a counter of days, 0x08 the weeding has started, 0x10 it was
// stopped, 0x20 it ends, 0x40 it has ended, 0x80 meaning unknown (set when the counter ran out, no event is near and
// dayInfo.unk_0xE is at least 50))
// 0x002A7220
void Func2A7220(u8* weedingFlags, s32 days, bool isWhilePlaying)
{
    u8* flags = weedingFlags;
    if (event::IsActive(event::EVENT_ID_WEEDING_DAY)) {
        GetGardenData()->townData.townFlags.unk_0xA_6 = 1;
    }
    if (days < 0) {
        const u8 old = *flags;
        *flags = 7;
        CountDownWeedingDays(flags, 7 - (old & 7));
        ClearSharedWeedUnit();
        ClearTownFlagA6UnlessWeedingDay();
        return;
    }
    if (days == 0) {
        if ((*flags & 0x10) == 0) {
            return;
        }
        const BsTimeBelWindow::State& state = BsTimeBelWindow::s_State;
        if (state.mode == BsTimeBelWindow::MODE_WEED && !state.isEnded) {
            return;
        }
        if (isWhilePlaying) {
            *flags = 7;
            ClearSharedWeedUnit();
            ClearTownFlagA6UnlessWeedingDay();
        } else if ((*flags & 0x08) != 0) {
            *flags = (*flags & ~0x08) | 0x40;
        }
        return;
    }

    ClearTownFlagA6UnlessWeedingDay();
    if (((*flags & 0x80) != 0 && (*flags & 0x20) == 0) || (*flags & 0x10) != 0) {
        *flags |= 7;
        ClearSharedWeedUnit();
    }
    *flags &= 7;
    if (static_cast<u32>(*flags & 7) <= static_cast<u32>(days)) {
        bool isFree = true;
        if (event::HasActiveEvent(true) ||
            IsEventInDays(event::EVENT_ID_WEEDING_DAY, *time::GetCurrentDate(), -1, 1, 1)) {
            isFree = false;
        }
        if (GetGardenPlus()->data.townData.dayInfo.unk_0xE >= 50 && isFree) {
            *flags |= 0x80;
            GetGardenData()->townData.townFlags.unk_0xA_6 = 1;
        }
    }
    if (days >= 7) {
        *flags &= ~7;
    } else {
        CountDownWeedingDays(flags, days);
    }
}

// 0x00A197D8
sead::CheckedArray<SvNpc, 4> g_UnknownA197D8;
// 0x00A22C38
sead::CheckedArray<s32, 4> g_UnknownA22C38;
// 0x00A22C48
sead::CheckedArray<s32, 4> g_UnknownA22C48;
// 0x009545F1
u8 g_Unknown9545F1;
// 0x009545F0
s8 g_Unknown9545F0;

// 0x001ADB80
void Func1ADB80()
{
    for (s32 i = 0; i < 4; i++) {
        g_UnknownA22C48[i] = -1;
        ClearVillager(&g_UnknownA197D8[i]);
        g_UnknownA22C38[i] = 0;
    }
    g_Unknown9545F1 = 0;
}

// 0x001ADC04 (name is ours)
void netgame::NetGameMgr::BuildKeptVillagerBlock()
{
    m_SaveBlock.BuildFromKeptVillager();
}

// 0x001ADC10 (name is ours)
void netgame::SaveBlock::BuildFromKeptVillager()
{
    SvNpc* kept = GetGardenData()->GetNpcData()->unk_0x1976C;
    SvNpc* first = GetKeptVillager(kept, 0, 0);
    SvNpc* second = GetKeptVillager(kept, 1, 0);
    CopyNpc(&m_Npc, first);
    ClearKeptVillager(kept, 0, 0);
    m_PrincipalId = FriendList::s_pInstance->GetMyPrincipalId();
    m_Flags = !Func302050(&second->npc) ? FLAG_KEPT_2_EMPTY : 0;
    if (HasRoomForVillager(GetGardenPlus()->data.npcData.npcs)) {
        m_Flags |= FLAG_HAS_ROOM;
    }
    g_Unknown9545F0 = (m_Flags & FLAG_HAS_ROOM) >> 1;
}

namespace {
// (inline) the ParamItemEntry::type of an entry (14 and more count as 0)
DECOMP_ALWAYS_INLINE u32 GetFurnitureType(const item::ParamItemEntry* entry)
{
    u32 type = entry->type & 0xF;
    if (type >= 14) {
        type = 0;
    }
    return type;
}

// (inline) the item::Group of an entry (GROUP_NUM and more count as 0)
DECOMP_ALWAYS_INLINE u32 GetFurnitureGroup(const item::ParamItemEntry* entry)
{
    return entry->group < item::GROUP_NUM ? entry->group : 0;
}

// (inline) the item id is added to the set (only a usual item)
DECOMP_ALWAYS_INLINE void AddFurnitureId(SvFgNameSet* set, u32 id)
{
    if (id <= SvFgName::USUAL_BEGIN + SvFgName::USUAL_COUNT - 1) {
        const u32 index = id - SvFgName::USUAL_BEGIN;
        set->bits[index >> 5] |= 1u << (index & 31);
    }
}
} // namespace

// 0x0031A1D4 (name is ours)
void AddTownFurniture(SvFgNameSet* set, u32 type, u32 mode)
{
    if (mode == 4) {
        AddTownFurniture(set, type, 5);
        AddTownFurniture(set, type, 6);
        AddTownFurniture(set, type, 7);
        return;
    }
    if (mode == 3) {
        switch (GetRandom(3)) {
        case 0:
            AddTownFurniture(set, type, 5);
            break;
        case 1:
            AddTownFurniture(set, type, 6);
            break;
        case 2:
            AddTownFurniture(set, type, 7);
            break;
        }
        return;
    }

    const SvTownDataUnkEE28 groups = GetGardenData()->townData.unk_0xEE28;
    const ItemNameRange* range = Func5360A8(item::KIND_DUMMY_FTR);
    const u16 first = range->first;
    const u32 count = range->count;
    SvFgName name(static_cast<SvFgName::ID>(first));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(name);
    const bool isJapan = (GetGardenData()->townData.region >> 4) == 0;
    if (mode == 1 || mode == 2) {
        u32 shares[4];
        shares[0] = groups.GetShareOfGroup0(item::KIND_DUMMY_FTR);
        shares[1] = groups.GetShareOfGroup1(item::KIND_DUMMY_FTR);
        shares[2] = groups.GetShareOfGroup2(item::KIND_DUMMY_FTR);
        shares[3] = groups.GetShareOfGroup3(item::KIND_DUMMY_FTR);
        const u32 rarest = mode == 1 ? groups.GetGroupOfRank3(item::KIND_DUMMY_FTR) : 0;
        for (u32 i = 0; i < count; i++, entry++) {
            if (GetFurnitureType(entry) != type || (!isJapan && (entry->unk_0x1B[0] & 1))) {
                continue;
            }
            if (mode == 1 && GetFurnitureGroup(entry) == rarest) {
                continue;
            }
            const u32 group = GetFurnitureGroup(entry);
            if (group < item::GROUP_TOWN_0 || group > item::GROUP_TOWN_3) {
                continue;
            }
            if (GetRandom(100) < shares[group - item::GROUP_TOWN_0]) {
                AddFurnitureId(set, first + i);
            }
        }
        if (set->Count() != 0) {
            return;
        }
        AddTownFurniture(set, type, 5);
        if (set->Count() != 0) {
            return;
        }
        const item::ParamItemEntry* fallback = item::GetParamItemEntry(name);
        if (fallback == NULL) {
            return;
        }
        for (u32 i = 0; i < count; i++, fallback++) {
            if (GetFurnitureType(fallback) == type && (isJapan || !(fallback->unk_0x1B[0] & 1))) {
                AddFurnitureId(set, first + i);
                return;
            }
        }
        return;
    }

    u32 group;
    if (mode == 5) {
        group = groups.GetGroupOfRank0(item::KIND_DUMMY_FTR);
    } else if (mode == 6) {
        group = groups.GetGroupOfRank1(item::KIND_DUMMY_FTR);
    } else if (mode == 7) {
        group = groups.GetGroupOfRank2(item::KIND_DUMMY_FTR);
    } else if (mode == 8) {
        group = groups.GetGroupOfRank3(item::KIND_DUMMY_FTR);
    } else {
        group = mode;
    }
    for (u32 i = 0; i < count; i++, entry++) {
        if (GetFurnitureType(entry) == type && GetFurnitureGroup(entry) == group &&
            (isJapan || !(entry->unk_0x1B[0] & 1))) {
            AddFurnitureId(set, first + i);
        }
    }
    if (set->Count() != 0) {
        return;
    }
    const item::ParamItemEntry* fallback = item::GetParamItemEntry(name);
    if (fallback == NULL) {
        return;
    }
    for (u32 i = 0; i < count; i++, fallback++) {
        if (GetFurnitureType(fallback) == type && GetFurnitureGroup(fallback) == group) {
            AddFurnitureId(set, first + i);
            return;
        }
    }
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
DECOMP_ALWAYS_INLINE void KeepPriceRange(SvFgNameSet* set, u32 priceBelow)
{
    set->KeepPriceBelow(priceBelow);
    set->KeepPriceAtLeast(1);
}

// (inline) the clothes of the sex and those of both sexes, only the tops of the clothes group (the personalities 4 and
// 5 send these instead of other tops)
DECOMP_ALWAYS_INLINE void AddTopsOfSex(SvFgNameSet* set, u32 sex)
{
    set->AddOfClothesSex(sex);
    set->AddOfClothesSex(2);
    set->KeepKind(item::KIND_TOPS);
    Func302A90(set, item::GROUP_CLOTHES);
}

// (inline) the tops of the clothes group (or AddTopsOfSex for the personalities 4 and 5)
DECOMP_ALWAYS_INLINE void AddPresentTops(SvFgNameSet* set, u32 personality, u32 sex)
{
    if (personality == 4 || personality == 5) {
        AddTopsOfSex(set, sex);
    } else {
        set->AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, false);
    }
}

// (inline) an item is added to the set
DECOMP_ALWAYS_INLINE void AddPresentItem(SvFgNameSet* set, SvFgName::Name name)
{
    SvFgName item(static_cast<SvFgName::ID>(name));
    Func302F80(set, &item);
}

// (inline) an item is taken out of the set
DECOMP_ALWAYS_INLINE void RemovePresentItem(SvFgNameSet* set, SvFgName::Name name)
{
    SvFgName item(static_cast<SvFgName::ID>(name));
    RemoveFgName(set, &item);
}
} // namespace

// 0x00166CE8
SvFgName Func166CE8(const SvPersonalId* player, u32 personality, u32 row, const SvFgName* paper)
{
    if (personality >= PRESENT_PERSONALITY_NUM || row >= PRESENT_ROW_NUM) {
        return SvFgName::s_Empty;
    }
    const u32 sex = ~player->playerData.gender & 1;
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
            AddTownFurniture(&set, type, SvFgNameSet::PICK_RANK_1);
            AddTownFurniture(&set, type, SvFgNameSet::PICK_RANK_2);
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
        Func302A90(&set, item::GROUP_CLOTHES);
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
        Func302A90(&set, item::GROUP_CLOTHES);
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
        Func302978(&set, item::KIND_SEEDLING);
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
        Func302978(&set, item::KIND_PAPER);
        set.KeepFunc749288(true);
        RemovePresentItem(&set, SvFgName::NAME_SNOWY_PAPER);
        RemovePresentItem(&set, SvFgName::NAME_FIREWORKS_PAPER);
        RemovePresentItem(&set, SvFgName::NAME_PETAL_PAPER);
        RemoveFgName(&set, paper);
        break;
    case 35:
        set.AddOfClothesType(11);
        Func302A90(&set, item::GROUP_UNKNOWN_45);
        KeepPriceRange(&set, 1001);
        break;
    case 36:
        set.AddOfClothesType(3);
        Func302A90(&set, item::GROUP_UNKNOWN_45);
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
        AddTownFurniture(&set, 0, 1);
        KeepPriceRange(&set, 2001);
        break;
    case 42:
        set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, false);
        set.KeepPriceBelow(501);
        set.AddOfClothesTypeAndGroup(11, item::GROUP_UNKNOWN_45);
        Func302978(&set, item::KIND_BOTTOMS);
        set.KeepPriceBelow(801);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_1, false, true, true, true);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_2, false, true, true, true);
        KeepPriceRange(&set, 2001);
        break;
    }
    return PickFgName(&set);
}
