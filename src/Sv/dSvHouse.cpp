#include "Sv/dSvHouse.h"

#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "bg/bg_Extern.h"
#include "field/field_Extern.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvDayChangeB.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "field/dField.h"
#include "ftr/ftr_Extern.h"
#include "Sv/dSvTown.h"
#include "sead/seadFileDevice.h"
#include "Sv/dSvPlayer.h"
#include "Player/dPlayerWork.h"
#include "Ac/dAcFtr.h"
#include "Other/dCatalogList.h"
#include "Other/dPlayerScoreRecord.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvNpcMove.h"

// 0x0072108C (name is ours)
u8 SvPlayerHouse::GetRoomSize(u32 room) const
{
    return rooms[room].flags.roomSize;
}

// 0x0024DFF4 (name is ours)
SvCockroachData* SvPlayerHouse::GetCockroachData()
{
    return &cockroachData;
}

// 0x001DEA64 (name is ours)
void SvCockroachData::Remove(u32 room, u32 index)
{
    cockroachAmount &= ~((index + 1) << (room * 2));
}

// 0x001DEA7C (name is ours)
u32 SvCockroachData::GetTotalNum() const
{
    u32 num = 0;
    for (s32 room = 0; room < 6; room++) {
        num += GetNum(room);
    }
    return num;
}

// 0x001DED8C (name is ours)
u32 SvCockroachData::GetNum(u32 room) const
{
    const u32 bits = (cockroachAmount >> (room * 2)) & 3;
    if (bits == 3) {
        return 2;
    }
    return bits != 0 ? 1 : 0;
}

// 0x001DEDB4 (name is ours)
bool SvCockroachData::Has(u32 room, u32 index) const
{
    return ((cockroachAmount >> (room * 2)) & 3 & (index + 1)) != 0;
}

// 0x001DEDF0 (name is ours)
void SvCockroachData::Clear()
{
    cockroachAmount = 0;
    unk_0x2 = 30;
}

// 0x0032D20C
void SvPlayerHouse::SetDefaultExteriors()
{
    exterior1.houseSize = 0;
    exterior1.houseStyle = 0;
    exterior1.houseDoorShape = 0;
    exterior1.houseBrick = 1;
    exterior1.houseRoof = 1;
    exterior1.houseDoor = 1;
    exterior1.houseFence = 0;
    exterior1.housePavement = 1;
    exterior1.houseMailBox = 11;
    exterior2 = exterior1;
}

// 0x001DEDD4
void SvPlayerHouse::Reset(u32)
{
    SetDefaultExteriors();
    cockroachData.Clear();
}

// 0x001DEE04
void SvClearFirstHouseCockroaches()
{
    GetGardenData()->GetPlayerHouse(0)->GetCockroachData()->Clear();
}

// 0x003180E4
// 0x007171D4 (copy)
SvRoom* SvPlayerHouse::GetRoom(u8 index)
{
    if (index >= 6) {
        return &rooms[0];
    }
    return &rooms[index];
}

// 0x00318104 (name is ours)
// a room of the house of the player was built: the items in front of its doorway in the main room move into the new room
// (three units in a line, each with the second unit of a two-unit item; a one-unit item of Func30B658 on the first unit
// stays)
void Func318104(u32 room, u32 player)
{
    Field* src = stage::GetField(ftr::GetPlayerHouseFieldName(player, SV_ROOM_MAIN));
    Field* dst = stage::GetField(ftr::GetPlayerHouseFieldName(player, room));
    if (src == NULL || dst == NULL) {
        return;
    }
    const stage::Name srcStage = ftr::GetPlayerHouseRoomStage(player, SV_ROOM_MAIN);
    const stage::Name dstStage = ftr::GetPlayerHouseRoomStage(player, room);
    switch (room) {
    case SV_ROOM_RIGHT:
        for (s32 z = 9; z <= 11; z++) {
            if (z == 9) {
                const SvFgName* item = src->GetFg(12, z, 0);
                if (item != NULL && item->Func30B658() && item->GetFtrShape() == 0) {
                    continue;
                }
            }
            ftr::MoveFgItem(src, dst, srcStage, dstStage, 12, z, 8, z, 0, 1, true);
        }
        break;
    case SV_ROOM_LEFT:
        for (s32 z = 12; z >= 10; z--) {
            if (z == 12) {
                const SvFgName* item = src->GetFg(3, z, 0);
                if (item != NULL && item->Func30B658() && item->GetFtrShape() == 0) {
                    continue;
                }
            }
            ftr::MoveFgItem(src, dst, srcStage, dstStage, 3, z, 7, z, 0, -1, true);
        }
        break;
    case SV_ROOM_BACK:
        for (s32 x = 6; x <= 8; x++) {
            if (x == 6) {
                const SvFgName* item = src->GetFg(x, 4, 0);
                if (item != NULL && item->Func30B658() && item->GetFtrShape() == 0) {
                    continue;
                }
            }
            ftr::MoveFgItem(src, dst, srcStage, dstStage, x, 4, x, 8, 1, 0, true);
        }
        break;
    default:
        break;
    }
}

// 0x001DEEB8
SvCockroachData::SvCockroachData() : cockroachAmount(0), unk_0x2(0)
{
}

// 0x002EC334
void SvPlayerHouseList::ResetAll()
{
    for (u32 i = 0; i < 4; i++) {
        houses[i].Reset(i);
    }
}

// 0x002EC368
void SvPlayerHouseList::SetUpNewAll()
{
    for (u32 i = 0; i < 4; i++) {
        houses[i].SetUpNew(i);
    }
}

// 0x002EC314
void SvPlayerHouseList::SetUpNewOf(u8 index)
{
    if (index < 4) {
        houses[index].SetUpNew(index);
    }
}

// 0x0030F770 (name is ours)
// 0x003180C8 (copy)
SvPlayerHouse* SvPlayerHouseList::Get(u8 index)
{
    if (index >= 4) {
        return &houses[0];
    }
    return &houses[index];
}

namespace {
// (ARMCC inlines SvRoomActiveFlags::SetAllActive into the functions of both layers)
inline void SetAllActiveInline(SvRoomActiveFlags* flags)
{
    for (u16* state = flags->activeStates; state < flags->activeStates + 0x10; state++) {
        *state = 0xFFFF;
    }
}

inline void SetAllLayersActiveInline(SvRoomActiveLayers* states)
{
    for (SvRoomActiveFlags* layer = states->layers; layer < states->layers + 2; layer++) {
        SetAllActiveInline(layer);
    }
}
} // namespace

// 0x005835CC (name is ours)
void SvRoomActiveFlags::SetAllActive()
{
    SetAllActiveInline(this);
}

// 0x005835F0 (name is ours)
SvRoomActiveFlags::SvRoomActiveFlags()
{
    SetAllActive();
}

// 0x0058358C (name is ours)
void SvRoomActiveLayers::SetAllActive()
{
    SetAllLayersActiveInline(this);
}

// 0x00583648 (name is ours)
SvRoomActiveLayers::SvRoomActiveLayers()
{
    SetAllLayersActiveInline(this);
}

// 0x0032D1D8 (name is ours)
void SvHouseExterior::SetDefault()
{
    houseSize = 0;
    houseStyle = 0;
    houseDoorShape = 0;
    houseBrick = 1;
    houseRoof = 1;
    houseDoor = 1;
    houseFence = 0;
    housePavement = 1;
    houseMailBox = 11;
}

// 0x002D5624 (name is ours)
void SvRoom::SetItem(const SvFgName& item, u32 x, u32 z, u32 layer)
{
    if (layer == 0) {
        if (x < 10 && z < 10) {
            roomItems[z * 10 + x] = item;
        }
    } else if (layer == 1) {
        if (x < 8 && z < 8) {
            roomItemsPlacedOnOtherRoomItems[z * 8 + x] = item;
        }
    }
}

namespace {
// (names are ours) the active flags of the rooms that are not in the save data (built by the static
// initializer 0x007849B0 of the game, which builds globals of several files)
// 0x00AD5AF4
SvRoomActiveLayers s_CampingCarActiveLayers[2];
// 0x00AD5B74
SvRoomActiveLayers s_NpcHouseActiveLayers[10];
// 0x00AD5DF4
SvRoomActiveLayers s_CampNpcActiveLayers;
// 0x00AD5E34
SvRoomActiveLayers s_ModelHouseActiveLayers[6];
// 0x00AD5FB4
SvRoomActiveLayers s_TrainStationActiveLayers;
// 0x00AD5FF4
SvRoomActiveLayers s_MuseumShopActiveLayers;
// 0x00AD6034
SvRoomActiveLayers s_Club444DjKKActiveLayers;
// 0x00AD6074
SvRoomActiveLayers s_RecycleShopActiveLayers;
// 0x00AD60B4
SvRoomActiveLayers s_DepartmentStore3FActiveLayers;
// 0x00AD60F4
SvRoomActiveLayers s_TailorActiveLayers;
// 0x00AD6134
SvRoomActiveLayers s_AccessoryShopActiveLayers;
// 0x00AD6174
SvRoomActiveLayers s_ShoeShopActiveLayers;
// 0x00AD61B4
SvRoomActiveLayers s_TourDeskActiveLayers;
// 0x00AD61F4
SvRoomActiveLayers s_IslandHutActiveLayers[6];
} // namespace

// 0x005831D0
SvRoomActiveLayers* Func5831D0(u32 stage)
{
    const stage::Name name = static_cast<stage::Name>(stage);
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, name) || stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, name)) {
        SvRoom* room = Func6FA758(stage);
        if (room != NULL) {
            return &room->activeStates;
        }
        return NULL;
    }
    if (stage::IsCampingCar(name)) {
        u32 index = stage - stage::NAME_CAMPING_CAR_A;
        if (index < 2) {
            return &s_CampingCarActiveLayers[index];
        }
        return NULL;
    }
    if (stage::IsKind(stage::KIND_NPC_HOUSE, name)) {
        u32 index = stage::GetIndexOfKind(stage::KIND_NPC_HOUSE, name);
        if (index < 10) {
            return &s_NpcHouseActiveLayers[index];
        }
        return NULL;
    }
    if (stage::IsKind(stage::KIND_MODEL_HOUSE, name)) {
        u32 index = Func6FBB80(stage);
        if (index < 6) {
            return &s_ModelHouseActiveLayers[index];
        }
        return NULL;
    }
    if (stage == stage::NAME_CAMP_NPC) {
        return &s_CampNpcActiveLayers;
    }
    if (stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, name)) {
        return &s_TrainStationActiveLayers;
    }
    if (stage == stage::NAME_MUSEUM_SHOP) {
        return &s_MuseumShopActiveLayers;
    }
    if (stage == stage::NAME_CLUB444_DJKK) {
        if (Func6CC54C()) {
            return &s_Club444DjKKActiveLayers;
        }
    } else if (stage == stage::NAME_RECYCLE_SHOP) {
        return &s_RecycleShopActiveLayers;
    } else if (stage == stage::NAME_DEPARTMENT_STORE_3F) {
        return &s_DepartmentStore3FActiveLayers;
    } else if (stage == stage::NAME_TAILOR) {
        return &s_TailorActiveLayers;
    } else if (stage == stage::NAME_ACCESSORY_SHOP) {
        return &s_AccessoryShopActiveLayers;
    } else if (stage == stage::NAME_SHOE_SHOP) {
        return &s_ShoeShopActiveLayers;
    } else if (stage == stage::NAME_TOUR_DESK) {
        return &s_TourDeskActiveLayers;
    }
    if (IsTourStage() && stage::IsHutOfBorrowingRace(name)) {
        u32 index = stage - stage::NAME_ISLAND_HUT_0;
        if (index < 6) {
            return &s_IslandHutActiveLayers[index];
        }
    }
    return NULL;
}

// (the item at a unit of a room: layer 0 the 10 x 10 units on the floor, layer 1 the 8 x 8 units on the furniture; the
// first item of the floor otherwise)
// 0x00721010
const SvFgName* SvRoom::Func721010(s32 x, s32 z, u32 layer) const
{
    switch (layer) {
    case 0:
        if (static_cast<u32>(x) < 10 && static_cast<u32>(z) < 10) {
            return &roomItems[z * 10 + x];
        }
        break;
    case 1:
        if (static_cast<u32>(x) < 8 && static_cast<u32>(z) < 8) {
            return &roomItemsPlacedOnOtherRoomItems[z * 8 + x];
        }
        break;
    }
    return &roomItems[0];
}

// 0x00890048
const u32 SvPlayerHouse::s_UpgradeCosts[6][5] = {
    {10000, 0, 39800, 98000, 198000}, {0, 0, 298000, 498000, 598000}, {0, 0, 428000, 498000, 598000},
    {0, 0, 348000, 498000, 598000},   {0, 0, 348000, 498000, 598000}, {0, 0, 348000, 498000, 598000},
};

// 0x00717010 (name is ours)
u32 SvPlayerHouse::CalcPaidAmount(const SvPlayer* player) const
{
    u32 amount = 0;
    for (u32 i = 0; i < 6; i++) {
        const SvRoom* room = &rooms[i];
        if (room->IsCountedSize()) {
            const u8 size = room->flags.roomSize;
            for (u32 k = 0; k < size; k++) {
                amount += s_UpgradeCosts[i][k];
            }
        }
    }
    if (player->playerFlags.unlockedSecretStorage) {
        amount += SECRET_STORAGE_COST;
    }
    if (!player->playerFlags.tomNookDownFirstPayment && amount >= TENT_COST) {
        amount -= TENT_COST;
    }
    if (player->GetDebtAmount() <= amount) {
        amount -= player->GetDebtAmount();
    }
    GetPlayerScoreRecord()->houseScore = amount;
    return amount;
}

// 0x00721074 (name is ours)
bool SvRoom::IsCountedSize() const
{
    return flags.roomSize != 1 && flags.roomSize != 5;
}

// 0x00717120 (name is ours)
u8 SvPlayerHouse::GetLevel() const
{
    switch (rooms[SV_ROOM_MAIN].flags.roomSize) {
    case 1:
        break;
    case 0:
        return 1;
    case 2:
    case 3:
        return rooms[SV_ROOM_MAIN].flags.roomSize;
    case 4: {
        if (rooms[SV_ROOM_UPSTAIRS].flags.roomSize == 1) {
            return 4;
        }
        u8 built = 0;
        if (Func305240(const_cast<SvRoom*>(&rooms[SV_ROOM_BASEMENT]))) {
            built = 1;
        }
        if (Func305240(const_cast<SvRoom*>(&rooms[SV_ROOM_LEFT]))) {
            built++;
        }
        if (Func305240(const_cast<SvRoom*>(&rooms[SV_ROOM_RIGHT]))) {
            built++;
        }
        if (Func305240(const_cast<SvRoom*>(&rooms[SV_ROOM_BACK]))) {
            built++;
        }
        return built + 5;
    }
    }
    return 0;
}

// 0x00717268 (name is ours)
bool SvPlayerHouse::IsAnyRoomUpgrading() const
{
    for (u32 i = 0; i < 6; i++) {
        if (rooms[i].IsUpgrading()) {
            return true;
        }
    }
    return false;
}

// 0x00721000 (name is ours)
bool SvRoom::IsUpgrading() const
{
    return flags.isRoomUpgrading != 0;
}

// 0x007210A8
const SvFgName* SvRoom::GetFlooring() const
{
    return &flooring;
}

// 0x00720FD4
const SvFgName* SvRoom::GetWallpaper() const
{
    return &wallpaper;
}

// 0x00720FE0
bool SvRoom::HasNextSong() const
{
    return nextSong.GetKind() == item::KIND_MUSIC;
}

// (returns the house unchanged)
// 0x007172B0
SvPlayerHouse* Func7172B0(SvPlayerHouse* house)
{
    return house;
}

// 0x007210A0
u8 Func7210A0(const SvRoom* room)
{
    return room->flags.roomSize;
}

// 0x00726180
u8 Func726180(const SvPlayerHouse* house)
{
    return house->exterior1.houseSize;
}

// 0x00725E34
SvFgName SvPlayerHouse::GetDoorItem() const
{
    const u32 first = exterior2.houseDoorShape == 0 ? SvFgName::NAME_ARCHED_CIRCLE_DOOR : SvFgName::NAME_BASIC_DOOR;
    return SvFgName(static_cast<SvFgName::ID>(first + exterior1.houseDoor));
}

// 0x00725E5C
SvFgName SvPlayerHouse::GetMailboxItem() const
{
    return SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_RED_MAILBOX + exterior1.houseMailBox));
}

// 0x00725E6C
SvFgName SvPlayerHouse::GetRoofItem() const
{
    return SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_RED_ROOF + exterior1.houseRoof));
}

// 0x00725E7C
SvFgName SvPlayerHouse::GetWallItem() const
{
    return SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_BRICK_EXTERIOR + exterior1.houseBrick));
}

// 0x00720F90
s16 SvRoom::GetLampCount(u32 kind) const
{
    return flags.lampCounts[kind];
}

// (no address: armlink put the store in the place of its calls and removed it)
void SvRoom::SetWallpaperParam(u8 param)
{
    flags.unk_0x20 = param;
}

// (no address: armlink put the store in the place of its calls and removed it)
void SvRoom::SetFlooringParam(u8 param)
{
    flags.unk_0x21 = param;
}
