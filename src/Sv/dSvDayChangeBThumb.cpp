#include "Sv/dSvDayChangeB.h"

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
#include "field/dField.h"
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
#include "Npc/dNpcVillager.h"
#include "Other/dHeapInit.h"
#include "Other/dHelpers2F.h"
#include "Other/dHelpers30.h"
#include "Other/dHelpers31.h"
#include "Other/dMailLoadAdapt.h"
#include "Other/dTextureImage.h"
#include "Sc/dScStageExtern.h"
#include "script/dMailChecker.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvBgName.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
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
#include "Sv/dSvTown.h"
#include "Sv/dSvTownFlags.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

#include "nw/gfx/res/gfx_ResTexture.h"
#include "sead/seadExpHeap.h"

namespace {
// the number of villagers of the town
const u32 VILLAGER_NUM = 10;
// the villager ids (SvNpcRef::villagerId) of the 399 villagers
const u32 VILLAGER_ID_NUM = 399;
// the list of villager ids at SvNpcData+0x1765A (0xFFFF ends it)
const u32 NPC_ID_LIST_NUM = 16;
const u16 NPC_ID_LIST_END = 0xFFFF;

// the acres of the town map (7 x 6) and of the item part (5 x 4); the units of an acre
const u32 ACRE_COLUMN_NUM = 7;
const u32 ACRE_ROW_NUM = 6;
const u32 ITEM_ACRE_COLUMN_NUM = 5;
const u32 ITEM_ACRE_ROW_NUM = 4;
const u32 ACRE_UNIT_NUM = 16;
// the size of the grass texture of the town
const u32 GRASS_TEXTURE_SIZE = 128;

// the furniture items of a villager room (the layout of Func318FDC: 10 furniture items, Func30B5A8, then furniture 14
// and 15) and the four slots on them (Func31082C; places 12..15)
const u32 ROOM_FURNITURE_NUM = 10;
const u32 ROOM_LAYOUT_ITEM_NUM = 12;
const u32 ROOM_SLOT_NUM = 4;
const u32 ROOM_SLOT_PLACE_FIRST = 12;
const u32 ROOM_PLACE_NUM = 16;
// the size of the item list of Func318FDC
const u32 ROOM_LAYOUT_SIZE = ROOM_LAYOUT_ITEM_NUM * sizeof(FgDataItem);

// the ids 0x6000..0x6003 of a room layout give the orientation of a place (like dAcNpcNml_TalkRcpt.cpp)
enum RoomLayoutId {
    ROOM_LAYOUT_ID_UNKNOWN_6000 = 0x6000, // orientation 1
    ROOM_LAYOUT_ID_UNKNOWN_6001 = 0x6001, // orientation 3
    ROOM_LAYOUT_ID_UNKNOWN_6002 = 0x6002, // orientation 0
    ROOM_LAYOUT_ID_UNKNOWN_6003 = 0x6003, // orientation 2
};
// no orientation (another id; Func11AC64)
const u8 ORIENTATION_NONE = 4;
const u32 ORIENTATION_NUM = 4;

// the place kinds of an item that holds slot items (Func3054B8; one bit each in the mask)
enum PlaceKind {
    PLACE_KIND_0 = 0,
    PLACE_KIND_1 = 1,
    PLACE_KIND_2 = 2,
};

// the bits of g_UnknownAD655C: the places of the villager whose items are still to be set in its house stage
DECOMP_ALWAYS_INLINE bool TakeNpcPlaceBit(s32 villager, u32 place)
{
    if (static_cast<u32>(villager) >= VILLAGER_NUM) {
        return false;
    }
    const u16 bits = g_UnknownAD655C[villager];
    if ((bits & (1 << place)) == 0) {
        return false;
    }
    g_UnknownAD655C[villager] = bits & ~(1 << place);
    return true;
}

// (inline) the orientation of a place of the layout; false for another id
DECOMP_ALWAYS_INLINE bool GetRoomOrientation(u16 id, u8* orientation)
{
    switch (id) {
    case ROOM_LAYOUT_ID_UNKNOWN_6000:
        *orientation = 1;
        return true;
    case ROOM_LAYOUT_ID_UNKNOWN_6001:
        *orientation = 3;
        return true;
    case ROOM_LAYOUT_ID_UNKNOWN_6002:
        *orientation = 0;
        return true;
    case ROOM_LAYOUT_ID_UNKNOWN_6003:
        *orientation = 2;
        return true;
    }
    return false;
}

// (inline) an item of the room is set into the layer (and, if it waited for it, into the stage of the current stage) or
// into the house stage of the villager
DECOMP_ALWAYS_INLINE void PlaceRoomItem(const SvFgName& item, u8 orientation, s32 x, s32 z, SvFgBlock* layer,
                                        u8 layerIndex, u32 place, s32 villager, u8 houseStage, SvFgName* placed)
{
    const u32 value = Func319750(&item);
    if (layer != NULL) {
        Func311860(placed, item, orientation);
        layer->SetFg(*placed, x, z);
        if (TakeNpcPlaceBit(villager, place)) {
            Func319770(x, z, layerIndex, value, stage::GetCurrent());
        }
    } else {
        Func319770(x, z, layerIndex, value, houseStage);
    }
}

// (inline) the villager of the index if it is valid (Func2FE4C0), else NULL
DECOMP_ALWAYS_INLINE SvNpc* GetValidNpc(SvNpc* npcs, u32 index)
{
    SvNpc* npc = index < VILLAGER_NUM ? &npcs[index] : NULL;
    if (npc == NULL || !Func2FE4C0(npc)) {
        return NULL;
    }
    return npc;
}

// (inline) a record of the history of the villager (home[16])
DECOMP_ALWAYS_INLINE SvNpcHomeHistory* GetNpcHome(SvNpc* npc, u32 index)
{
    return index < 16 ? &npc->home[index] : NULL;
}

// (inline) netgame::NpcInfo::Set
DECOMP_ALWAYS_INLINE void SetVillagerBitInline(netgame::NpcInfo* info, u32 villager)
{
    if (villager >= VILLAGER_ID_NUM) {
        return;
    }
    info->data[villager >> 3] |= 1 << (villager & 7);
}

// (inline) the u16 list of villager ids of the npc data (SvNpcData::unk_0x1765A)
DECOMP_ALWAYS_INLINE const u16* GetNpcIdList(const SvNpcData* data)
{
    return data->unk_0x1765A;
}

// (inline) the u16 mask of villagers at g_NpcDayState +4
DECOMP_ALWAYS_INLINE u16* GetNpcDayStateMask()
{
    return &g_NpcDayState.unk_0x4;
}

// (inline) the clamp of the grass (like ClampValue 0x003180AC of dFieldQuery.cpp)
DECOMP_ALWAYS_INLINE s32 ClampGrass(s32 value, s32 low, s32 high)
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
void Func10A1A0(SvPlayerHouse* house, u32 player, s32 days)
{
    Func10BA08(house, player, days);
    for (u32 i = 0; i < 6; i++) {
        Func10B9AC(&house->rooms[i], player, i, days);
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
        Func305240(Func30521C(house, 1))) {
        if (Func305240(Func30521C(house, 2)) || Func305240(Func30521C(house, 3)) ||
            Func305240(Func30521C(house, 4)) || Func305240(Func30521C(house, 5)) ||
            Func7210A0(static_cast<const SvRoom*>(Func30521C(house, 1))) > 2) {
            SetPlayerFlagsUnk_0x30_5(&owner->playerFlags, 1);
        }
    }
    SvCockroachData* cockroaches = &house->cockroachData;
    if (GetGardenPlus()->data.townData.townFlags.unk_0xE_0 && PlayerGetOwnHouse2() == house) {
        cockroaches->Clear();
        return;
    }
    Func1DEE3C(cockroaches, player, days, house);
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
    u8 before[4][3] = {};
    u8 after[4][3] = {};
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
        if (npc == NULL || !Func2FE4C0(npc)) {
            npc = NULL;
        }
        if (npc != NULL && Func302050(&npc->npc)) {
            SetVillagerBitInline(info, npc->npc.villagerId);
        }
    }
    if (skipExtra != 0) {
        return;
    }
    const SvNpcData* data = SvNpcData::FromNpcs(villagers);
    const SvNpcRef* camper = &data->unk_0x1767A.unk_0x0;
    if (Func302050(camper)) {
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

// 0x00119244 (name is ours)
s32 Func119244(SvNpc* npcs)
{
    (void)npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        const NpcNmlRecord* record = Func2FE4A0(i);
        if (record != NULL && IsNpcNmlRecordUnk44Bit(record, 4)) {
            return i;
        }
    }
    return -1;
}

// 0x0011926C (name is ours)
bool Func11926C(SvNpc* npcs)
{
    const SvNpcData* data = SvNpcData::FromNpcs(npcs);
    return Func302050(&data->unk_0x1767A.unk_0x0) && data->unk_0x172F4_4 != 0;
}

// 0x001192A0 (name is ours)
void Func1192A0(SvNpc* npcs)
{
    u16* mask = GetNpcDayStateMask();
    *mask = 0;
    SvPlayer* player = Func3091F0(Func3091E4());
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        g_Unknown95D250[i] = 0xFFFF;
        SvNpc* npc = &npcs[i];
        if (!Func302050(&npc->npc)) {
            continue;
        }
        g_Unknown95D250[i] = npc->npc.villagerId;
        if (player == NULL) {
            continue;
        }
        const SvNpcHomeHistory* history = Func309D90(npc, &player->playerInfo);
        if (history != NULL && history->unk_0xBC_7) {
            *GetNpcDayStateMask() |= 1 << i;
        }
    }
}

// 0x00119320 (name is ours)
s32 Func119320(SvNpc* villagers)
{
    SvNpcData* data = SvNpcData::FromNpcs(villagers);
    if (static_cast<s8>(data->unk_0x19765) >= 0) {
        return static_cast<s8>(data->unk_0x19765);
    }
    SvNpc* npc = GetValidNpc(villagers, static_cast<s8>(data->unk_0x19766));
    if (npc == NULL) {
        return -1;
    }
    const s32 days = Func30AA74(npc) ? 10 : 7;
    return days - static_cast<s8>(data->unk_0x19764);
}

// 0x00119378 (name is ours)
s32 Func119378(SvNpc* npcs)
{
    (void)npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        const NpcNmlRecord* record = Func2FE4A0(i);
        if (record != NULL && IsNpcNmlRecordUnk44Bit(record, 3)) {
            return i;
        }
    }
    return -1;
}

// 0x001193A0 (name is ours)
void Func1193A0(SvNpc* npcs)
{
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        SvNpc* npc = &npcs[i];
        if (!Func302050(&npc->npc)) {
            continue;
        }
        FgDataItem items[ROOM_LAYOUT_ITEM_NUM];
        Func318FDC(items, ROOM_LAYOUT_SIZE, npc->roomLayout);
        Func1199C4(npc, items, NULL, NULL);
    }
}

// 0x001193E8 (name is ours)
u32 Func1193E8(const SvNpc* npcs, u16 villagerId)
{
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        if (Func302050(&npcs[i].npc) && npcs[i].npc.villagerId == villagerId) {
            return i;
        }
    }
    return static_cast<u32>(-1);
}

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

// 0x00119474 (name is ours)
bool Func119474(SvNpc* npcs, s32 value)
{
    if (value < 0) {
        for (s32 i = 0; i < 2; i++) {
            SvNpc* npc = GetValidNpc(npcs, GetBirthdayVillager(i));
            if (npc != NULL && Func309A14(npc)) {
                return true;
            }
        }
        return false;
    }
    SvNpc* npc = GetValidNpc(npcs, GetBirthdayVillager(value));
    return npc != NULL && Func309A14(npc);
}

// 0x001194F8 (name is ours)
s32 Func1194F8(SvNpc* npcs, u32 index)
{
    (void)npcs;
    return GetBirthdayVillager(index);
}

// 0x00119900 (name is ours)
bool Func119900(const SvNpc* npc)
{
    return npc->status.hasMoved;
}

// 0x00119910 (name is ours)
SvFgName* Func119910(SvNpc* npc, s32 index)
{
    return static_cast<u32>(index) < 4 ? &npc->unk_0x8D6[index] : NULL;
}

// 0x00119928 (name is ours)
s32 Func119928(SvNpc* npc)
{
    s32 count = 0;
    for (s32 i = 0; i < 4; i++) {
        if (!npc->unk_0x8C6[i].IsEmpty()) {
            count++;
        }
    }
    return count;
}

// 0x00119950 (name is ours)
bool HasNpcItem(SvNpc* npc, const SvFgName* item)
{
    for (s32 i = 0; i < static_cast<s32>(ROOM_FURNITURE_NUM); i++) {
        const SvFgName furniture = Func30B5A8(npc, i);
        if (Func2FE704(&furniture, item)) {
            return true;
        }
    }
    for (s32 i = 0; i < static_cast<s32>(ROOM_SLOT_NUM); i++) {
        const SvFgName slot = Func31082C(npc, i);
        if (Func2FE704(&slot, item)) {
            s32 x;
            s32 z;
            s32 orientation;
            return Func11AC64(npc, &x, &z, &orientation, i, false);
        }
    }
    return false;
}

// the items of the room of a villager are set into the layers (layer 0 the layout items, layer 1 the slot items) or into
// its house stage; the places that waited for it (g_UnknownAD655C) are set in the current stage too. A boxed villager
// has moving boxes on some places and no slot items. False for an invalid villager or a layout id that is not a place.
// 0x001199C4 (name is ours)
bool Func1199C4(SvNpc* npc, const FgDataItem* items, SvFgBlock* layer0, SvFgBlock* layer1)
{
    if (!Func302050(&npc->npc)) {
        return false;
    }
    const s32 villager = FindVillagerIndex(&npc->npc, GetGardenPlus()->data.npcData.npcs, VILLAGER_NUM);
    const u8 houseStage = static_cast<u8>(villager + stage::NAME_NPC_HOUSE_0);
    Func319650(&npc->npc, false);
    SvFgName item;
    SvFgName placed;
    const bool isBoxed = npc->status.isBoxed;
    u32 recordNum = 0;
    u32 kinds = 0;
    s32 recordItems[ROOM_FURNITURE_NUM];
    u8 recordOrientations[ROOM_FURNITURE_NUM + 2];
    u8 recordKinds[ROOM_FURNITURE_NUM + 2];
    u32 i;
    for (i = 0; i < ROOM_FURNITURE_NUM; i++) {
        u8 orientation;
        if (!GetRoomOrientation(items[i].id, &orientation)) {
            return false;
        }
        if (isBoxed) {
            switch (i) {
            case 0:
                item = SvFgName(SvFgName::NAME_MOVING_BOXES_LARGE);
                break;
            case 2:
                item = SvFgName(SvFgName::NAME_MOVING_BOXES_MEDIUM);
                break;
            case 4:
            case 6:
            case 8:
            case 9:
                item = SvFgName(SvFgName::NAME_MOVING_BOXES);
                break;
            default:
                item = SvFgName::s_Empty;
                break;
            }
        } else {
            item = Func30B5A8(npc, i);
        }
        if (item.IsEmpty()) {
            continue;
        }
        if (Func30B658(&item) && Func3196E0(&item)) {
            recordItems[recordNum] = i;
            recordOrientations[recordNum] = orientation;
            const u32 kind = Func3054B8(&item);
            recordKinds[recordNum] = kind;
            kinds |= 1 << kind;
            recordNum++;
        }
        PlaceRoomItem(item, orientation, items[i].x, items[i].z, layer0, 0, i, villager, houseStage, &placed);
    }
    for (i = ROOM_FURNITURE_NUM; i < ROOM_LAYOUT_ITEM_NUM; i++) {
        u8 orientation;
        if (!GetRoomOrientation(items[i].id, &orientation)) {
            return false;
        }
        if (isBoxed) {
            item = SvFgName::s_Empty;
        } else if (i == ROOM_FURNITURE_NUM) {
            item = GetNpcFurniture14(npc);
        } else {
            item = GetNpcFurniture15(npc);
        }
        if (item.IsEmpty()) {
            continue;
        }
        PlaceRoomItem(item, orientation, items[i].x, items[i].z, layer0, 0, i, villager, houseStage, &placed);
    }
    if (isBoxed || recordNum == 0) {
        return true;
    }
    // the slot items on the items that hold them
    switch (kinds) {
    case 1 << PLACE_KIND_0: {
        u32 record = 0;
        for (u32 slot = 0; slot < ROOM_SLOT_NUM && record < recordNum; slot++) {
            item = Func31082C(npc, slot);
            if (item.IsEmpty()) {
                continue;
            }
            const FgDataItem& base = items[recordItems[record]];
            PlaceRoomItem(item, recordOrientations[record], base.x, base.z, layer1, 1, ROOM_SLOT_PLACE_FIRST + slot,
                          villager, houseStage, &placed);
            record += 2;
        }
        break;
    }
    case 1 << PLACE_KIND_1:
    case 1 << PLACE_KIND_2: {
        const s8(*first)[2];
        const s8(*second)[2];
        if (kinds == 1 << PLACE_KIND_2) {
            first = s_RoomSlotOffsets2A;
            second = s_RoomSlotOffsets2B;
        } else {
            first = s_RoomSlotOffsets1A;
            second = s_RoomSlotOffsets1B;
        }
        u32 count = 0;
        u32 record = 0;
        for (u32 slot = 0; slot < ROOM_SLOT_NUM && record < recordNum; slot++) {
            item = Func31082C(npc, slot);
            if (item.IsEmpty()) {
                continue;
            }
            const u8 orientation = recordOrientations[record];
            const FgDataItem& base = items[recordItems[record]];
            const s8(*offsets)[2] = (count & 1) != 0 ? second : first;
            const s32 x = base.x + offsets[orientation][0];
            const s32 z = base.z + offsets[orientation][1];
            PlaceRoomItem(item, orientation, x, z, layer1, 1, ROOM_SLOT_PLACE_FIRST + slot, villager, houseStage, &placed);
            if (count != 0) {
                record++;
            }
            count++;
        }
        break;
    }
    default: {
        u32 record = 0;
        for (u32 slot = 0; slot < ROOM_SLOT_NUM && record < recordNum; slot++) {
            item = Func31082C(npc, slot);
            if (item.IsEmpty()) {
                continue;
            }
            const u8 orientation = recordOrientations[record];
            const FgDataItem& base = items[recordItems[record]];
            if (orientation >= ORIENTATION_NUM) {
                break;
            }
            s32 x;
            s32 z;
            switch (recordKinds[record]) {
            case PLACE_KIND_0:
                x = base.x;
                z = base.z;
                break;
            case PLACE_KIND_1:
                x = base.x + s_RoomSlotOffsets1B[orientation][0];
                z = base.z + s_RoomSlotOffsets1B[orientation][1];
                break;
            case PLACE_KIND_2:
                x = base.x + s_RoomSlotOffsets2A[orientation][0];
                z = base.z + s_RoomSlotOffsets2A[orientation][1];
                break;
            default:
                continue;
            }
            if (x == -1 || z == -1) {
                continue;
            }
            PlaceRoomItem(item, orientation, x, z, layer1, 1, ROOM_SLOT_PLACE_FIRST + slot, villager, houseStage, &placed);
            record++;
        }
        break;
    }
    }
    return true;
}

// 0x00119FE4 (name is ours)
bool Func119FE4(const SvNpc* npc)
{
    return npc->status.isBoxed && !npc->status.hasMoved;
}

// the sleeping hours of the villager by its personality (hour << 8 | minute; isEnd: the end, else the start), with the
// early bird / night owl ordinance (like Func309B70)
// 0x00119FFC (name is ours)
u32 GetNpcSleepHour(SvNpc* npc, u32 isEnd)
{
    const u32 personality = Func2FE510(npc);
    if (GetGardenPlus()->data.townData.townFlags.earlyBirdOrdinance) {
        if (isEnd != 0) {
            return s_SleepEndsEarlyBird[personality];
        }
        return s_SleepHours[personality].start;
    }
    if (GetGardenPlus()->data.townData.townFlags.nightOwlOrdinance) {
        if (isEnd != 0) {
            return s_SleepHours[personality].end;
        }
        return s_SleepStartsNightOwl[personality];
    }
    return (&s_SleepHours[personality].start)[isEnd];
}

// 0x0011A068 (name is ours)
SvMail* Func11A068(SvNpc* npc, u32 playerIndex)
{
    return playerIndex < 4 ? &npc->letter[playerIndex] : NULL;
}

// 0x0011A084 (name is ours)
s32 Func11A084(const SvNpc* npc)
{
    SvNpc* self = const_cast<SvNpc*>(npc);
    if (!Func302050(&npc->npc)) {
        return 2;
    }
    const s32 villager = FindVillagerIndex(&npc->npc, GetGardenPlus()->data.npcData.npcs, VILLAGER_NUM);
    if (FindBirthdayVillager(villager) >= 0 && Func309A14(self)) {
        return 1;
    }
    if (npc->status.isBoxed || npc->status.hasMoved) {
        return 1;
    }
    SvNpc* npcs = GetGardenPlus()->data.npcData.npcs;
    SvPlayer* current = SvGetCurrentPlayer();
    if (current != NULL) {
        SvPlayerUnk8DFA* request = &current->unk_0x8DFA;
        if (Func3097A8(request)) {
            if (request->unk_0xC == villager) {
                return 0;
            }
            if (request->villager == villager) {
                return 1;
            }
        }
    }
    // (an inline of the record of the kind; only its address is tested)
    const SvNpcDataUnk173A4* record;
    switch (Func30B848(npcs, &npc->npc)) {
    case 14:
    case 15:
        record = &SvNpcData::FromNpcs(npcs)->unk_0x173A4;
        break;
    case 16:
    case 17:
        record = &SvNpcData::FromNpcs(npcs)->unk_0x173CA;
        break;
    default:
        record = NULL;
        break;
    }
    if (record != NULL) {
        return 0;
    }
    if (GetSickVillager(npcs, false) == villager) {
        return 1;
    }
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL) {
        return 2;
    }
    SvNpc* villagers = GetGardenPlus()->data.npcData.npcs;
    const s32 index = FindVillagerIndex(&npc->npc, villagers, VILLAGER_NUM);
    const SvNpcHomeHistory* history = Func309D90(self, &player->playerInfo);
    if (history == NULL) {
        return 2;
    }
    const s32 other = static_cast<s8>(SvNpcData::FromNpcs(villagers)->unk_0x19766);
    const bool flag = history->unk_0xB8_1;
    if (other == index) {
        if (!flag) {
            return 0;
        }
    } else if (!flag) {
        return 2;
    }
    if (other == index) {
        return 2;
    }
    if (history->unk_0xBC_1) {
        return 2;
    }
    if (history->unk_0xBC_3) {
        return 2;
    }
    return 0;
}

// 0x0011A1B8 (name is ours)
s32 Func11A1B8(const SvNpc* npc)
{
    const SvFgName* item = npc->unk_0x8D6;
    s32 count = 0;
    for (s32 i = 0; i < 4; i++) {
        if (!item->IsEmpty()) {
            count++;
        }
        item++;
    }
    return count;
}

// 0x0011A1E0 (name is ours)
bool Func11A1E0(const SvNpc* npc)
{
    return npc->status.isBoxed;
}

// 0x0011A1EE (name is ours)
s32 FindNpcItemIndex(SvNpc* npc, const SvFgName* item)
{
    if (item->IsEmpty()) {
        return -1;
    }
    for (s32 i = 0; i < 16; i++) {
        const SvFgName other = Func310880(npc, i);
        if (Func2FE704(&other, item)) {
            return i;
        }
    }
    return -1;
}

// 0x0011A230 (name is ours)
bool HasNpcGivableItem(SvNpc* npc)
{
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.GetVillagerId());
    if (entry == NULL || !entry->unk21_7) {
        const SvFgName furniture = GetNpcFurniture14(npc);
        if (!furniture.IsEmpty()) {
            return true;
        }
    }
    if (entry == NULL || !entry->unk21_6) {
        const SvFgName furniture = GetNpcFurniture15(npc);
        if (!furniture.IsEmpty()) {
            return true;
        }
    }
    u32 mask = (1 << ROOM_FURNITURE_NUM) - 1;
    s32 count = ROOM_FURNITURE_NUM;
    for (s32 slot = 0; slot < static_cast<s32>(ROOM_SLOT_NUM); slot++) {
        const SvFgName item = Func31082C(npc, slot);
        if (item.IsEmpty()) {
            continue;
        }
        const s32 place = Func319CC8(npc, slot);
        if (place == -1 || static_cast<u32>(place) >= ROOM_FURNITURE_NUM) {
            continue;
        }
        if ((mask & (1 << place)) != 0) {
            mask &= ~(1 << place);
            count--;
        }
    }
    for (s32 i = 0; i < static_cast<s32>(ROOM_FURNITURE_NUM); i++) {
        bool isTaken;
        if (Func310588(entry, i)) {
            isTaken = true;
        } else {
            const SvFgName item = Func30B5A8(npc, i);
            if (item.IsEmpty()) {
                isTaken = true;
            } else {
                const item::Kind kind = item.GetKind();
                isTaken = kind == item::KIND_INSECT || kind == item::KIND_FISH || GetItemPrice(&item) >= 10000 ||
                          item.Func3132A8();
            }
        }
        if (isTaken && (mask & (1 << i)) != 0) {
            mask &= ~(1 << i);
            count--;
        }
    }
    return count > 0;
}

// 0x0011A3A8 (name is ours)
bool Func11A3A8(SvNpc* villager)
{
    if (netgame::IsMultiPlayer()) {
        return false;
    }
    SvNpc* npcs = GetGardenPlus()->data.npcData.npcs;
    const s32 index = FindVillagerIndex(&villager->npc, npcs, VILLAGER_NUM);
    const NpcNmlRecord* record = Func2FE4A0(index);
    if (record != NULL && IsNpcNmlRecordUnk44Bit(record, 5)) {
        return true;
    }
    if (static_cast<s8>(SvNpcData::FromNpcs(npcs)->unk_0x19767[0]) == index) {
        return false;
    }
    if (FindBirthdayVillager(index) < 0) {
        return false;
    }
    if (!Func309A14(villager)) {
        return false;
    }
    return time::GetCurrentDate()->hour >= 6;
}

// 0x0011A41C (name is ours)
bool IsAfterNpcTime(SvNpc* npc, const nn::fnd::DateTimeParameters* date)
{
    const nn::fnd::DateTimeParameters now = date != NULL ? *date : *time::GetCurrentDate();
    return Func2FB6DC(now, time::SvTimeToParameters(&npc->unk_0x8BE));
}

// 0x0011A458 (name is ours)
bool Func11A458(SvNpc* npc, script::MailChecker* checker, u32 unused, const nn::fnd::DateTimeParameters* now)
{
    (void)unused;
    const nn::fnd::DateTimeParameters begin = event::Func30A478(&npc->date2);
    nn::fnd::DateTimeParameters end = begin;
    time::Func30A5AC(&end, 14, 0, 0, 0);
    if (npc->unk_0x2508 == 0) {
        return false;
    }
    if (!IsDateInRange(*now, begin, end)) {
        return false;
    }
    if (!IsDateInRange(*time::GetCurrentDate(), begin, end)) {
        return false;
    }
    script::MailChecker::Evaluator* evaluator = checker->GetEvaluator();
    // (the kind 1: a letter about moving)
    evaluator->Start(1);
    evaluator->Evaluate();
    return static_cast<s32>(Func2FF638(100)) < evaluator->GetScore();
}

// 0x0011A504 (name is ours)
bool IsNpcItemType0(SvNpc* npc, s32 index)
{
    const SvFgName item = Func30B5A8(npc, index);
    return item.IsEmpty() && GetFurnitureType(&item) == 0;
}

// 0x0011A538 (name is ours)
s32 FindNpcFreeSlot(SvNpc* npc)
{
    for (s32 i = 0; i < static_cast<s32>(ROOM_SLOT_NUM); i++) {
        const SvFgName item = Func31082C(npc, i);
        if (item.IsEmpty()) {
            return i;
        }
    }
    return -1;
}

// 0x0011A56A (name is ours)
bool IsNpcItemType11(SvNpc* npc, s32 index)
{
    const SvFgName item = Func30B5A8(npc, index);
    return item.IsEmpty() && GetFurnitureType(&item) == 11;
}

// 0x0011A59E (name is ours)
bool IsNpcItemType8(SvNpc* npc, s32 index)
{
    const SvFgName item = Func30B5A8(npc, index);
    return item.IsEmpty() && GetFurnitureType(&item) == 8;
}

// 0x0011A5D2 (name is ours)
bool IsNpcShirtClothes(SvNpc* npc)
{
    const SvFgName shirt = GetNpcShirt(npc);
    if (shirt.IsEmpty()) {
        return false;
    }
    const item::Kind kind = shirt.GetKind();
    return kind == item::KIND_TOPS || kind == item::KIND_ONE_PIECE_OUTFIT;
}

// a letter of the villager (the fifth first, then the four of the players) has a sender other than the player
// 0x0011A60C (name is ours)
bool Func11A60C(const SvNpc* npc, const SvPlayer* player)
{
    if (player == NULL) {
        return false;
    }
    const SvPersonalId* playerInfo = &player->playerInfo;
    const SvPersonalId* sender = Func311C40(&npc->letter[4]);
    if (sender != NULL && !IsSamePersonalId(sender, playerInfo)) {
        return true;
    }
    for (s32 i = 0; i < 4; i++) {
        sender = Func311C40(&npc->letter[i]);
        if (sender != NULL && !IsSamePersonalId(sender, playerInfo)) {
            return true;
        }
    }
    return false;
}

// the place (x, z) and the orientation of the slot item index 12..15 of the villager on the item that holds it (like
// Func1199C4); flag: false for a boxed villager
// 0x0011AC64 (name is ours)
bool Func11AC64(const SvNpc* npc, s32* x, s32* z, s32* kind, u32 index, bool flag)
{
    SvNpc* self = const_cast<SvNpc*>(npc);
    if (static_cast<s32>(index) < static_cast<s32>(ROOM_SLOT_PLACE_FIRST) || index >= ROOM_PLACE_NUM) {
        return false;
    }
    if (flag && npc->status.isBoxed) {
        return false;
    }
    SvFgName item;
    FgDataItem items[ROOM_LAYOUT_ITEM_NUM];
    Func318FDC(items, ROOM_LAYOUT_SIZE, npc->roomLayout);
    u32 recordNum = 0;
    u32 kinds = 0;
    s32 recordItems[ROOM_FURNITURE_NUM];
    u8 recordOrientations[ROOM_FURNITURE_NUM + 2];
    u8 recordKinds[ROOM_FURNITURE_NUM + 2];
    for (u32 i = 0; i < ROOM_FURNITURE_NUM; i++) {
        item = Func30B5A8(self, i);
        if (!Func30B658(&item) || !Func3196E0(&item)) {
            continue;
        }
        u8 orientation;
        if (!GetRoomOrientation(items[i].id, &orientation)) {
            orientation = ORIENTATION_NONE;
        }
        recordItems[recordNum] = i;
        recordOrientations[recordNum] = orientation;
        const u32 placeKind = Func3054B8(&item);
        kinds |= 1 << placeKind;
        recordKinds[recordNum] = placeKind;
        recordNum++;
    }
    if (recordNum == 0) {
        return false;
    }
    switch (kinds) {
    case 1 << PLACE_KIND_0: {
        u32 record = 0;
        for (u32 slot = 0; slot < ROOM_SLOT_NUM && record < recordNum; slot++) {
            item = Func31082C(self, slot);
            if (item.IsEmpty() && index != slot + ROOM_SLOT_PLACE_FIRST) {
                continue;
            }
            if (index == slot + ROOM_SLOT_PLACE_FIRST) {
                const FgDataItem& base = items[recordItems[record]];
                *x = base.x;
                *z = base.z;
                *kind = recordOrientations[record];
                return true;
            }
            record += 2;
        }
        break;
    }
    case 1 << PLACE_KIND_1:
    case 1 << PLACE_KIND_2: {
        const s8(*first)[2];
        const s8(*second)[2];
        if (kinds == 1 << PLACE_KIND_2) {
            first = s_RoomSlotOffsets2A;
            second = s_RoomSlotOffsets2B;
        } else {
            first = s_RoomSlotOffsets1A;
            second = s_RoomSlotOffsets1B;
        }
        u32 count = 0;
        u32 record = 0;
        for (u32 slot = 0; slot < ROOM_SLOT_NUM && record < recordNum; slot++) {
            item = Func31082C(self, slot);
            if (item.IsEmpty() && index != slot + ROOM_SLOT_PLACE_FIRST) {
                continue;
            }
            if (index == slot + ROOM_SLOT_PLACE_FIRST) {
                const u8 orientation = recordOrientations[record];
                const FgDataItem& base = items[recordItems[record]];
                *kind = orientation;
                const s8(*offsets)[2] = (count & 1) != 0 ? second : first;
                *x = base.x + offsets[orientation][0];
                *z = base.z + offsets[orientation][1];
                return true;
            }
            if (count != 0) {
                record++;
            }
            count++;
        }
        break;
    }
    default: {
        u32 record = 0;
        for (u32 slot = 0; slot < ROOM_SLOT_NUM && record < recordNum; slot++) {
            item = Func31082C(self, slot);
            if (item.IsEmpty() && index != slot + ROOM_SLOT_PLACE_FIRST) {
                continue;
            }
            if (index != slot + ROOM_SLOT_PLACE_FIRST) {
                record++;
                continue;
            }
            const u8 orientation = recordOrientations[record];
            const FgDataItem& base = items[recordItems[record]];
            if (orientation >= ORIENTATION_NUM) {
                return false;
            }
            s32 placeX;
            s32 placeZ;
            switch (recordKinds[record]) {
            case PLACE_KIND_0:
                placeX = base.x;
                placeZ = base.z;
                break;
            case PLACE_KIND_1:
                placeX = base.x + s_RoomSlotOffsets1B[orientation][0];
                placeZ = base.z + s_RoomSlotOffsets1B[orientation][1];
                break;
            case PLACE_KIND_2:
                placeX = base.x + s_RoomSlotOffsets2A[orientation][0];
                placeZ = base.z + s_RoomSlotOffsets2A[orientation][1];
                break;
            default:
                return false;
            }
            if (placeX == -1 || placeZ == -1) {
                return false;
            }
            *kind = orientation;
            *x = placeX;
            *z = placeZ;
            return true;
        }
        break;
    }
    }
    return false;
}

// the first record of the history of the villager (home) that is valid and has the bit 1 of the byte 0xBC, -1 if none
// 0x0011AF60 (name is ours)
s32 Func11AF60(SvNpc* npc)
{
    for (u32 i = 0; i < 16; i++) {
        SvNpcHomeHistory* history = GetNpcHome(npc, i);
        if (history == NULL || !history->unk_0x0.IsValid()) {
            continue;
        }
        if (history->unk_0xBC_1) {
            return i;
        }
    }
    return -1;
}

// the villager is the one of SvNpcData::unk_0x19766 and its record of the person is valid with unk_0xBC_7 and without
// unk_0xB8_1
// 0x0011AFA0 (name is ours)
bool Func11AFA0(const SvNpc* npc, const SvPersonalId* person)
{
    SvNpc* npcs = GetGardenPlus()->data.npcData.npcs;
    if (!Func302050(&npc->npc)) {
        return false;
    }
    const s32 other = static_cast<s8>(SvNpcData::FromNpcs(npcs)->unk_0x19766);
    if (static_cast<u32>(other) >= VILLAGER_NUM) {
        return false;
    }
    if (FindVillagerIndex(&npc->npc, npcs, VILLAGER_NUM) != other) {
        return false;
    }
    const SvNpcHomeHistory* history =
        Func309D90(const_cast<SvNpc*>(npc), const_cast<SvPersonalId*>(person));
    if (history == NULL || !history->unk_0x0.IsValid() || !history->unk_0xBC_7) {
        return false;
    }
    return !history->unk_0xB8_1;
}
