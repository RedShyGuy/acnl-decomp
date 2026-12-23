#include "Sv/dSvDayChangeB.h"

#include <string.h>

#include "field/dField.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadNew.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvTown.h"
#include "time/time_Api.h"
#include "weather/weather_Api.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "bg/bg_Extern.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSvDemo.h"
#include "Camera/camera_Extern.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "field/dBgJmpData.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "field/dFieldBuilderUtil.h"
#include "field/dFieldGrowth.h"
#include "field/dFieldTypes.h"
#include "field/dJmpBlock.h"
#include "field/dStrcMap.h"
#include "field/field_Extern.h"
#include "g3d/dResourceLoader.h"
#include "Item/item_Api.h"
#include "mutil/dBaseResourceMgr.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/netgame_Api.h"
#include "Npc/dNpcFeeling.h"
#include "Npc/dNpcVillager.h"
#include "Other/dHelpers2F.h"
#include "Other/dHelpers30.h"
#include "Other/dHelpers31.h"
#include "Other/dMailLoadAdapt.h"
#include "Other/dTextureImage.h"
#include "Sc/dScStageExtern.h"
#include "script/dMailChecker.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Api.h"
#include "Sv/dSvBgName.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Other/dDayHelpers.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvNpcSickness.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvTownFlags.h"
#include "time/time_Extern.h"
#include "nw/gfx/res/gfx_ResTexture.h"

namespace {
// the acres of the item part of the town and the slots of an acre
const u32 ITEM_ACRE_COLUMN_NUM = 5;
const u32 ITEM_ACRE_ROW_NUM = 4;
const u32 ACRE_UNIT_NUM = 16;
// the counts 0..255 (one more for the counting sort) and all slots of the 20 acres
const u32 GRASS_COUNT_NUM = 257;
const u32 GRASS_SLOT_NUM = ITEM_ACRE_COLUMN_NUM * ITEM_ACRE_ROW_NUM * ACRE_UNIT_NUM * ACRE_UNIT_NUM;
const u32 PLAYER_HOUSE_NUM = 4;
} // namespace

// 0x004DCF30 (name is ours)
u32 GetMedianGrassWear()
{
    sead::Heap* heap = HeapInit::s_pWorkHeap;
    if (heap == NULL) {
        return 0;
    }
    u16* counts = new (heap, 4) u16[GRASS_COUNT_NUM];
    std::memset(counts, 0, GRASS_COUNT_NUM * sizeof(u16));
    u8* sorted = new (heap, 4) u8[GRASS_SLOT_NUM];
    for (u32 z = 0; z < ITEM_ACRE_ROW_NUM; z++) {
        for (u32 x = 0; x < ITEM_ACRE_COLUMN_NUM; x++) {
            const SvAcreGrass* grass = GetGardenPlus()->data.townData.townMap.GetGrassToday(x, z);
            for (u32 unitZ = 0; unitZ < ACRE_UNIT_NUM; unitZ++) {
                for (u32 unitX = 0; unitX < ACRE_UNIT_NUM; unitX++) {
                    counts[grass->GetSlot(unitX, unitZ) + 1]++;
                }
            }
        }
    }
    for (u32 i = 1; i < GRASS_COUNT_NUM - 1; i++) {
        counts[i] += counts[i - 1];
    }
    for (u32 z = 0; z < ITEM_ACRE_ROW_NUM; z++) {
        for (u32 x = 0; x < ITEM_ACRE_COLUMN_NUM; x++) {
            const SvAcreGrass* grass = GetGardenPlus()->data.townData.townMap.GetGrassToday(x, z);
            for (u32 unitZ = 0; unitZ < ACRE_UNIT_NUM; unitZ++) {
                for (u32 unitX = 0; unitX < ACRE_UNIT_NUM; unitX++) {
                    u16* count = &counts[grass->GetSlot(unitX, unitZ)];
                    sorted[*count] = grass->GetSlot(unitX, unitZ);
                    (*count)++;
                }
            }
        }
    }
    const u32 median = (sorted[GRASS_SLOT_NUM / 2 - 1] + sorted[GRASS_SLOT_NUM / 2 + 1]) >> 1;
    delete[] counts;
    delete[] sorted;
    return median;
}

// 0x0016924C (name is ours)
bool HasSnowedYesterday(const nn::fnd::DateTimeParameters* date)
{
    bool result = false;
    if (GetGardenPlus()->data.townData.dayInfo.HasFlag(SvTownDayInfo::FLAG_RAINED_YESTERDAY)) {
        result = weather::IsSnowCoverSeasonPart(time::GetSeasonPart(*date));
    }
    return result;
}

// 0x007101C8 (name is ours)
u8 SvAcreGrass::GetSlot(u32 x, u32 z) const
{
    return slots[z * ACRE_UNIT_NUM + x];
}

// 0x00614384 (name is ours)
u8* GetFieldGrassData(FieldGrass* grass)
{
    return grass->data;
}

// 0x002EC39C (name is ours)
void UpdatePlayerHousesDay(SvPlayerHouseList* houses, s32 days)
{
    for (u32 i = 0; i < PLAYER_HOUSE_NUM; i++) {
        houses->houses[i].Func10A1A0(i, days);
    }
}

// the Thumb part of the file
#pragma thumb

namespace {
// the number of villagers of the town
const u32 VILLAGER_NUM = 10;
// the villager ids (SvNpcRef::villagerId) of the 399 villagers
const u32 VILLAGER_ID_NUM = 399;
// the list of villager ids at SvNpcData+0x1765A (0xFFFF ends it)
const u32 NPC_ID_LIST_NUM = 16;
const u16 NPC_ID_LIST_END = 0xFFFF;

// the acres of the town map (7 x 6; the item part and the units of an acre are above)
const u32 ACRE_COLUMN_NUM = 7;
const u32 ACRE_ROW_NUM = 6;
// the size of the grass texture of the town
const u32 GRASS_TEXTURE_SIZE = 128;

// (inline) netgame::NpcInfo::Set
inline void SetVillagerBitInline(netgame::NpcInfo* info, u32 villager)
{
    if (villager >= VILLAGER_ID_NUM) {
        return;
    }
    info->data[villager >> 3] |= 1 << (villager & 7);
}

// (inline) the u16 list of villager ids of the villagers (SvVillagers::unk_0x17656)
inline const u16* GetNpcIdList(const SvVillagers* data)
{
    return data->unk_0x17656;
}

// (inline) the clamp of the grass (like ClampValue 0x003180AC of dFieldQuery.cpp)
inline s32 ClampGrass(s32 value, s32 low, s32 high)
{
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
} // namespace

// ---------------------------------------------------------------------------------------------------------------------
// the fruit trees of a new town

// 0x0010A1A0 (name is ours)
void SvPlayerHouse::Func10A1A0(u32 player, s32 days)
{
    Func10BA08(this, player, days);
    for (u32 i = 0; i < 6; i++) {
        Func10B9AC(&rooms[i], player, i, days);
    }
    if (days > 0) {
        SvPlayer* owner = SvGetPlayer(static_cast<PlayerSaveNumber>(static_cast<u8>(player)));
        if (owner != NULL && owner->playerFlags.unk_0x7_6 && !owner->playerFlags.unk_0x7_7) {
            SetPlayerFlagsUnlockedSecretStorage(&owner->playerFlags, 1);
            SetPlayerFlagsHouseUpgradeFinished(&owner->playerFlags, 1);
        }
    }
    SvPlayer* owner = SvGetPlayer(static_cast<PlayerSaveNumber>(static_cast<u8>(player)));
    if (owner != NULL && owner->playerFlags.houseLoanRepaid && (owner->playerFlags.unk_0x11_4 & 8) == 0 &&
        Func305240(Func30521C(this, 1))) {
        if (Func305240(Func30521C(this, 2)) || Func305240(Func30521C(this, 3)) ||
            Func305240(Func30521C(this, 4)) || Func305240(Func30521C(this, 5)) ||
            Func7210A0(static_cast<const SvRoom*>(Func30521C(this, 1))) > 2) {
            SetPlayerFlagsUnk_0x30_5(&owner->playerFlags, 1);
        }
    }
    SvCockroachData* cockroaches = &cockroachData;
    if (GetGardenPlus()->data.townData.townFlags.unk_0xE_0 && PlayerGetOwnHouse2() == this) {
        cockroaches->Clear();
        return;
    }
    Func1DEE3C(cockroaches, player, days, this);
}

// 0x00114954 (name is ours)
void PlaceNewTownFruitTrees()
{
    SvFgName fruit(*GetGardenPlus()->data.townData.dayInfo.GetTownFruit());
    if (fruit.GetKind() != item::KIND_FRUIT) {
        return;
    }
    {
        SvFgName tree(static_cast<SvFgName::ID>(GetGardenPlus()->data.townData.dayInfo.GetTownFruitTree()));
        NewTownTreeArg arg;
        arg.tree = tree;
        arg.count = 0;
        arg.specialIndex = GetRandom(8);
        ForEachTownItem(Func105FC8, &arg);
    }
    SvFgName tree(static_cast<SvFgName::ID>(s_IslandFruitTrees[GetRandom(4)]));
    NewIslandTreeArg arg;
    arg.tree = tree;
    arg.flag = GetRandom(100) < 50;
    // (like ForEachIslandItem)
    SvTownDataUnk1CA92* island = &GetGardenData()->townData.unk_0x1CA92;
    for (s32 blockZ = 0; blockZ < 2; blockZ++) {
        for (s32 blockX = 0; blockX < 2; blockX++) {
            SvFgBlock* block = island->GetItemBlock(blockX, blockZ);
            if (block == NULL) {
                continue;
            }
            SvFgName* item = block->GetFg(0, 0);
            for (u32 z = 0; z < ACRE_UNIT_NUM; z++) {
                for (u32 x = 0; x < ACRE_UNIT_NUM; x++) {
                    Func106286(item, &arg, block, x, z, blockX, blockZ);
                    item++;
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// RandomPlacer helpers

// 0x00114E90 (name is ours)
void DoRandomInBlockColumn(RandomPlacer* placer, RandomPlacer::Func func, RandomPlacerUsual* usual, u32 maxCount,
                           u32 column)
{
    s32* count = &placer->count;
    const RandomPlacer::Word* words = &placer->bits[column];
    *count = 0;
    for (s32 i = column; i < static_cast<s32>(RandomPlacer::WORD_NUM); i += RandomPlacer::ROW_WORD_NUM) {
        if (*words != 0) {
            *count += RandomPlacer::s_NibbleBitCounts[*words & 0xF];
            *count += RandomPlacer::s_NibbleBitCounts[(*words >> 4) & 0xF];
            *count += RandomPlacer::s_NibbleBitCounts[(*words >> 8) & 0xF];
            *count += RandomPlacer::s_NibbleBitCounts[*words >> 12];
        }
        words += RandomPlacer::ROW_WORD_NUM;
    }
    if (static_cast<u32>(*count) < maxCount) {
        maxCount = *count;
    }
    for (u32 turn = 0; turn < maxCount && *count > 0; turn++) {
        const s32 number = Func2FC2EC(*count);
        RandomPlacer::Info info;
        info.index = column;
        info.z = RandomPlacer::UNIT_ORIGIN;
        s32 found = 0;
        const RandomPlacer::Word* word = &placer->bits[column];
        for (; info.index < RandomPlacer::WORD_NUM; info.index += RandomPlacer::ROW_WORD_NUM) {
            info.x = column * RandomPlacer::UNITS_PER_BLOCK + RandomPlacer::UNIT_ORIGIN;
            if (*word != 0) {
                info.bit = 1;
                for (info.localIndex = 0; info.localIndex < RandomPlacer::UNITS_PER_BLOCK; info.localIndex++) {
                    if ((*word & info.bit) != 0) {
                        if (number == found) {
                            usual->currentIndex = turn;
                            func(*usual, *placer, info);
                            goto next;
                        }
                        found++;
                    }
                    info.bit <<= 1;
                    info.x++;
                }
            }
            word += RandomPlacer::ROW_WORD_NUM;
            info.z++;
        }
    next:;
    }
}

// 0x00116C24 (name is ours)
bool PickRandomShellBlock(RandomPlacerUsual* usual, s32* blockX, s32* blockZ)
{
    s32 count = 0;
    for (u32 z = 0; z < RandomPlacer::BLOCK_ROW_NUM; z++) {
        for (u32 x = 0; x < RandomPlacer::BLOCK_COLUMN_NUM; x++) {
            if (usual->isShellBlock[x][z]) {
                count++;
            }
        }
    }
    if (count == 0) {
        return false;
    }
    const s32 number = Func2FC2EC(count);
    s32 found = 0;
    for (u32 z = 0; z < RandomPlacer::BLOCK_ROW_NUM; z++) {
        for (u32 x = 0; x < RandomPlacer::BLOCK_COLUMN_NUM; x++) {
            if (usual->isShellBlock[x][z]) {
                if (found == number) {
                    *blockX = x;
                    *blockZ = z;
                    return true;
                }
                found++;
            }
        }
    }
    return false;
}

// 0x00116CF4 (name is ours)
void Func116CF4()
{
    ForEachTownItem(Func10596C, NULL);
    ForEachIslandItem(Func10596C, NULL);
}

// ---------------------------------------------------------------------------------------------------------------------
// the worn grass and the player houses at the day change

// 0x001182C8 (name is ours)
void UpdateGrassAndHouseRoomsDay(s32 days, const nn::fnd::DateTimeParameters* today, const nn::fnd::DateTimeParameters* last, u32 zero)
{
    (void)today;
    (void)zero;
    if (days > 0) {
        // the changes of a grass pixel (ARMCC keeps them as locals)
        s32 deltaWorn = -5;
        s32 deltaGrow = 8;
        s32 deltaEqual = 5;
        s32 deltaSnow = 20;
        s32 extra = 0;
        mutil::BaseResourceMgr<g3d::ResourceLoader, 1> resources;
        resources.Initialize(HeapInit::s_pStageHeap, mutil::BaseResourceMgr<g3d::ResourceLoader, 1>::DEFAULT_HEAP_SIZE);
        const mutil::ResourceKey key = resources.Load("Bg/Outdoor/Textures/GrassBaldness.bcres");
        // the grass textures of the acres of the town map
        nw::gfx::res::ResTexture textures[ACRE_ROW_NUM][ACRE_COLUMN_NUM];
        g3d::ResourceLoader* loader = resources.Get(key);
        if (loader != NULL) {
            u8* map = &GetGardenPlus()->data.townData.townMap.oceanSide;
            for (u32 z = 0; z < ACRE_ROW_NUM; z++) {
                for (u32 x = 0; x < ACRE_COLUMN_NUM; x++) {
                    const char* name = GetBgNameString(*Func75EBB4(map, x, z));
                    textures[z][x] = nw::gfx::res::ResTexture(loader->GetGraphicsFile().ptr()->textures.GetData(name));
                }
            }
        }
        if (days > 1) {
            extra = (days - 1) * deltaGrow;
        }
        FieldGrass* grass = Func614230(&GetGardenData()->townData.townMap);
        const u32 median = GetMedianGrassWear();
        TextureImage8 image(GetFieldGrassData(grass), GRASS_TEXTURE_SIZE, GRASS_TEXTURE_SIZE);
        for (u32 z = 0; z < ITEM_ACRE_ROW_NUM; z++) {
            for (u32 x = 0; x < ITEM_ACRE_COLUMN_NUM; x++) {
                SvAcreGrass* wear = GetGardenPlus()->data.townData.townMap.GetGrassToday(x, z);
                u32 textureX = x + 1;
                u32 textureZ = z + 1;
                if (textureX >= ACRE_COLUMN_NUM) {
                    textureX = ACRE_COLUMN_NUM - 1;
                }
                if (textureZ >= ACRE_ROW_NUM) {
                    textureZ = ACRE_ROW_NUM - 1;
                }
                TextureImage8 texture(textures[textureZ][textureX].ptr());
                for (u32 unitZ = 0; unitZ < ACRE_UNIT_NUM; unitZ++) {
                    for (u32 unitX = 0; unitX < ACRE_UNIT_NUM; unitX++) {
                        s32 pixelX = 0;
                        s32 pixelZ = 0;
                        const u32 count = wear->GetSlot(unitX, unitZ);
                        FdInfo::ToUnit(pixelX, pixelZ, x + 1, z + 1, unitX, unitZ);
                        s32 value = image.GetPixel(pixelX, pixelZ);
                        const FieldAttribute attribute = FdInfo::GetAttribute(pixelX, pixelZ, FIELD_NAME_TOWN);
                        s32 delta;
                        if (HasSnowedYesterday(last)) {
                            delta = deltaSnow;
                        } else if (median < count) {
                            delta = deltaWorn;
                        } else if (count >= median) {
                            delta = deltaEqual;
                        } else {
                            delta = deltaGrow;
                        }
                        value = value + delta + extra;
                        value = ClampGrass(value, 0, texture.GetPixel(unitX, unitZ));
                        value = ClampGrass(value, 0, GetAttribute89155C(attribute));
                        image.SetPixel(pixelX, pixelZ, static_cast<u8>(value));
                    }
                }
            }
        }
        for (u32 z = 0; z < ITEM_ACRE_ROW_NUM; z++) {
            for (u32 x = 0; x < ITEM_ACRE_COLUMN_NUM; x++) {
                std::memset(GetGardenData()->townData.townMap.GetGrassToday(x, z), 0, sizeof(SvAcreGrass));
            }
        }
        resources.Finalize();
    }

    // the rooms of the player houses: a room that is new after the day change gets its field
    u8 before[4][3] = {0};
    u8 after[4][3] = {0};
    SvPlayerHouseList* houses = &GetGardenData()->townData.playerHouses;
    for (u32 i = 0; i < 4; i++) {
        SvPlayerHouse* house = houses->Get(static_cast<u8>(i));
        before[i][0] = Func305240(house->GetRoom(SV_ROOM_LEFT));
        before[i][1] = Func305240(house->GetRoom(SV_ROOM_RIGHT));
        before[i][2] = Func305240(house->GetRoom(SV_ROOM_BACK));
    }
    UpdatePlayerHousesDay(&GetGardenData()->townData.playerHouses, days);
    for (u32 i = 0; i < 4; i++) {
        SvPlayerHouse* house = houses->Get(static_cast<u8>(i));
        after[i][0] = Func305240(house->GetRoom(SV_ROOM_LEFT));
        after[i][1] = Func305240(house->GetRoom(SV_ROOM_RIGHT));
        after[i][2] = Func305240(house->GetRoom(SV_ROOM_BACK));
    }
    for (u32 i = 0; i < 4; i++) {
        const u8 player = static_cast<u8>(i);
        if (before[player][0] == 0 && after[player][0] == 1) {
            Func318104(SV_ROOM_LEFT, player);
        }
        if (before[player][1] == 0 && after[player][1] == 1) {
            Func318104(SV_ROOM_RIGHT, player);
        }
        if (before[player][2] == 0 && after[player][2] == 1) {
            Func318104(SV_ROOM_BACK, player);
        }
    }
    Func6FA9E4(1);
    ApplyTownStructureUnits(true, false);
    RebuildStrcUnitMaps();
    for (u32 i = FIELD_NAME_PLAYER_HOUSE_0_1F; i <= FIELD_NAME_PLAYER_HOUSE_3_BACK; i++) {
        const FieldName name = static_cast<FieldName>(static_cast<u8>(i));
        Field* field = stage::GetField(name);
        if (field == NULL) {
            continue;
        }
        BgInfo* bg = field->GetBg(0, 0);
        if (bg == NULL) {
            continue;
        }
        const s32 player = Func6FB278(name);
        SvPlayerHouse* house = GetGardenPlus()->data.townData.playerHouses.Get(player);
        const u16 bgName = Func6FB9E8(house, Func6FBC1C(name));
        bg->SetName(static_cast<SvBgName>(bgName));
        JmpBlock* jmpBlock = field->GetJmpBlock(0, 0);
        if (jmpBlock == NULL) {
            continue;
        }
        const void* units = BgJmpData::GetInstance()->GetIndoorUnits(bgName);
        if (units == NULL) {
            continue;
        }
        jmpBlock->SetUnits(units, 0xA00);
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// the villagers

namespace netgame {
// 0x00119184
void CopyNpcInfo(SvNpc* villagers, NpcInfo* info, u32 skipExtra)
{
    info->Clear();
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        SvNpc* npc = i < VILLAGER_NUM ? &villagers[i] : NULL;
        if (npc == NULL || !npc->Func2FE4C0()) {
            npc = NULL;
        }
        if (npc != NULL && npc->npc.Func302050()) {
            SetVillagerBitInline(info, npc->npc.villagerId);
        }
    }
    if (skipExtra != 0) {
        return;
    }
    const SvVillagers* data = SvVillagers::FromNpcs(villagers);
    const SvNpcRef* camper = &data->unk_0x17676.unk_0x0;
    if (camper->Func302050()) {
        info->Set(camper->villagerId);
    }
    const u16* ids = GetNpcIdList(data);
    for (u32 i = 0; i < NPC_ID_LIST_NUM; i++) {
        const u16 id = ids[i];
        if (id == NPC_ID_LIST_END) {
            break;
        }
        SetVillagerBitInline(info, id);
    }
}
} // namespace netgame

// 0x0011941C (name is ours)
bool IsEventTodayOrTomorrow()
{
    const nn::fnd::DateTimeParameters now = *time::GetCurrentDate();
    SvTime time = Func31285C(&now);
    time::SvTimeNormalize(&time);
    const nn::fnd::DateTimeParameters normalized = time::SvTimeToParameters(&time);
    nn::fnd::DateTimeParameters date = normalized;
    time::Func308EF0(&date);
    for (s32 i = 0; i < 2; i++) {
        if (event::IsEventDay2(date, true)) {
            return true;
        }
        event::AddDays(&date, 1);
    }
    return false;
}

#pragma arm
