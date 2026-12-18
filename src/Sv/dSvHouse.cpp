#include "Sv/dSvHouse.h"

#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"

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
    GetGardenData()->townData.playerHouses.Get(0)->GetCockroachData()->Clear();
}

// 0x003180E4
SvRoom* SvPlayerHouse::GetRoom(u8 index)
{
    if (index >= 6) {
        return &rooms[0];
    }
    return &rooms[index];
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
void SvPlayerHouseList::SetUpNewOf(u32 index)
{
    if (index < 4) {
        houses[index].SetUpNew(index);
    }
}

// 0x0030F770 (name is ours)
// 0x003180C8 (copy)
SvPlayerHouse* SvPlayerHouseList::Get(u32 index)
{
    if (index >= 4) {
        return &houses[0];
    }
    return &houses[index];
}

namespace {
// (ARMCC inlines SvRoomActiveFlags::SetAllActive into the functions of both layers)
DECOMP_ALWAYS_INLINE void SetAllActiveInline(SvRoomActiveFlags* flags)
{
    for (u16* state = flags->activeStates; state < flags->activeStates + 0x10; state++) {
        *state = 0xFFFF;
    }
}

DECOMP_ALWAYS_INLINE void SetAllLayersActiveInline(SvRoomActiveLayers* states)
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
