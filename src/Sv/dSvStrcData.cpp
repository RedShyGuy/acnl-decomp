#include "Sv/dSvStrc.h"

#include <cstring>

#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "stage/stage_Extern.h"
#include "decomp.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Other/dCatalogList.h"
#include "Sv/dSvTown.h"

namespace {
// the number of the normal / event structures (name is ours)
const u32 STRC_NUM = 0x38;
const u32 EVENT_PWP_NUM = 2;
// the first id that is no structure
const u16 STRC_ID_EMPTY = 0xFC;

// (inline) a structure with this id and place is removed
DECOMP_ALWAYS_INLINE bool RemoveStrcInline(SvStrcData* data, u8 id, u8 x, u8 y)
{
    for (u32 i = 0; i < STRC_NUM; i++) {
        SvStrc* strc = &data->strcs.strcs[i];
        if (strc->IsEmpty()) {
            continue;
        }
        if (strc->GetId() == id && strc->xCoord == x && strc->yCoord == y) {
            strc->Clear();
            data->normalPwPsAmount--;
            return true;
        }
    }
    return false;
}

// (inline) the words of the unlocked public works projects
DECOMP_ALWAYS_INLINE u32* GetUnlockWords(SvStrcData* data)
{
    return reinterpret_cast<u32*>(&data->unlockedPwPs);
}
} // namespace

// 0x00718EC8 (name is ours)
bool SvStrc::IsEmpty() const
{
    return id >= STRC_ID_EMPTY;
}

// 0x00718EB4 (name is ours)
bool SvStrc::IsValidOrEmpty() const
{
    return id <= STRC_ID_EMPTY;
}

// 0x00718E88 (name is ours)
u8 SvStrc::GetX() const
{
    return xCoord;
}

// 0x00718EAC (name is ours)
u8 SvStrc::GetY() const
{
    return yCoord;
}

// 0x00302720 (name is ours)
u8 SvStrc::GetId() const
{
    return id;
}

// 0x0024EF94 (name is ours)
void SvStrc::Set(u16 newId, u8 x, u8 y)
{
    if (id >= STRC_ID_EMPTY && newId < STRC_ID_EMPTY) {
        xCoord = x;
        id = newId;
        yCoord = y;
    }
}

// 0x0024EFD8 (name is ours)
void SvStrc::Clear()
{
    id = STRC_ID_EMPTY;
    xCoord = 0;
    yCoord = 0;
}

// 0x005CE370 (name is ours)
void SvStrcData::RemovePlayerHouse(u32 saveNo)
{
    if (saveNo >= 4) {
        return;
    }
    u8 house = STRUCTURE_PLAYER_1_HOUSE;
    if (saveNo == 0) {
        house = STRUCTURE_PLAYER_1_HOUSE;
    } else if (saveNo == 1) {
        house = STRUCTURE_PLAYER_2_HOUSE;
    } else if (saveNo == 2) {
        house = STRUCTURE_PLAYER_3_HOUSE;
    } else if (saveNo == 3) {
        house = STRUCTURE_PLAYER_4_HOUSE;
    }
    for (u32 i = 0; i < STRC_NUM; i++) {
        SvStrc* strc = GetStrc(i);
        if (strc->IsEmpty() || strc->GetId() != house) {
            continue;
        }
        RemoveStrcInline(this, strc->GetId(), strc->xCoord, strc->yCoord);
        return;
    }
}

// 0x005CE494 (name is ours)
void SvStrcData::UnlockPwp(SvPwpUnlockId index)
{
    if (index < PWP_UNLOCK_NUM) {
        GetUnlockWords(this)[index >> 5] |= 1 << (index & 31);
    }
}

// 0x005CE4C8 (name is ours)
// 0x0075A28C (copy)
SvStrc* SvStrcData::GetStrc(u32 index)
{
    if (index < STRC_NUM) {
        return &strcs.strcs[index];
    }
    return &strcs.strcs[0];
}

// 0x00759EC0 (name is ours)
u32 SvStrcData::GetNormalPwpNum() const
{
    return normalPwPsAmount;
}

// 0x0075A274 (name is ours)
u32 SvStrcData::GetEventPwpNum() const
{
    return eventPwPsAmount;
}

// 0x0075A27C (name is ours)
u32 SvStrcData::GetTownTreeSize() const
{
    if (townTreeSize > TOWN_TREE_SIZE_MAX) {
        return TOWN_TREE_SIZE_MAX;
    }
    return townTreeSize;
}

// 0x0075A29C (name is ours)
SvStrc* SvStrcData::GetEventPwp(u32 index)
{
    if (index < EVENT_PWP_NUM) {
        return &strcs.eventPwps[index];
    }
    return &strcs.eventPwps[0];
}

// 0x005CE4D8 (name is ours)
bool SvStrcData::ClearEventPwps()
{
    for (u32 i = 0; i < EVENT_PWP_NUM; i++) {
        strcs.eventPwps[i].Clear();
    }
    eventPwPsAmount = 0;
    return true;
}

// 0x005CE50C (name is ours)
SvDesignStand* SvStrcData::GetDesignStands()
{
    return stands;
}

// 0x005CE514 (name is ours)
u32 SvStrcData::AddStrc(u16 id, u8 x, u8 y)
{
    for (u32 i = 0; i < STRC_NUM; i++) {
        if (strcs.strcs[i].IsEmpty()) {
            strcs.strcs[i].Set(id, x, y);
            normalPwPsAmount++;
            return i;
        }
    }
    return 0;
}

// 0x005CE584 (name is ours)
u32 SvStrcData::AddEventPwp(u16 id, u8 x, u8 y)
{
    for (u32 i = 0; i < EVENT_PWP_NUM; i++) {
        if (strcs.eventPwps[i].IsEmpty()) {
            strcs.eventPwps[i].Set(id, x, y);
            eventPwPsAmount++;
            return i;
        }
    }
    return 0;
}

// 0x005CE5F4 (name is ours)
bool SvStrcData::RemoveStrc(u16 id, u8 x, u8 y)
{
    for (u32 i = 0; i < STRC_NUM; i++) {
        SvStrc* strc = &strcs.strcs[i];
        if (strc->IsEmpty()) {
            continue;
        }
        if (strc->GetId() == id && strc->xCoord == x && strc->yCoord == y) {
            strc->Clear();
            normalPwPsAmount--;
            return true;
        }
    }
    return false;
}

// 0x005CE688 (name is ours)
void SvStrcData::SetupNewTown()
{
    townTreeSize = 0;
    Func27A61C(stands);
    u32* words = GetUnlockWords(this);
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
}

// 0x005CE6C8 (name is ours)
void SvStrcData::Clear()
{
    normalPwPsAmount = 0;
    eventPwPsAmount = 0;
    for (u32 i = 0; i < STRC_NUM; i++) {
        strcs.strcs[i].Clear();
    }
    for (u32 i = 0; i < EVENT_PWP_NUM; i++) {
        strcs.eventPwps[i].Clear();
    }
    townTreeSize = 0;
    Func27A65C(stands);
    u32* words = GetUnlockWords(this);
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
}

// 0x005CE748 (name is ours)
void SvStrcData::UpdateTownTreeSize()
{
    const s32 hours = GetGardenData()->townData.playtime / 3600;
    u8 size;
    if (hours < 5) {
        size = 0;
    } else if (hours < 20) {
        size = 1;
    } else if (hours < 50) {
        size = 2;
    } else if (hours < 100) {
        size = 3;
    } else if (hours < 150) {
        size = 4;
    } else if (hours < 200) {
        size = 5;
    } else if (hours < 250) {
        size = 6;
    } else {
        size = 7;
    }
    townTreeSize = size;
    const u16 days = GetGardenPlus()->data.townData.dayInfo.daysPlayed;
    u8 sizeByDays;
    if (days < 5) {
        sizeByDays = 0;
    } else if (days < 20) {
        sizeByDays = 1;
    } else if (days < 50) {
        sizeByDays = 2;
    } else if (days < 100) {
        sizeByDays = 3;
    } else if (days < 180) {
        sizeByDays = 4;
    } else if (days < 300) {
        sizeByDays = 5;
    } else if (days < 500) {
        sizeByDays = 6;
    } else {
        sizeByDays = 7;
    }
    if (townTreeSize > sizeByDays) {
        townTreeSize = sizeByDays;
    }
}

// 0x001B1F98 (name is ours)
void SvPwpProject::Pay(u32 bells)
{
    paidBells += bells;
    if (unk_0x2 == 2 || unk_0x2 == 1) {
        if (totalCost != 0 && paidBells != 0 && totalCost <= paidBells) {
            unk_0x2 = 2;
        }
    }
}

// 0x001B1FD4 (name is ours)
void SvPwpProject::AdvanceFromState2()
{
    if (unk_0x2 == 2) {
        unk_0x2 = 4;
    }
}

// 0x001B1FE8 (name is ours)
void SvPwpProject::SetUnk0And1(u8 unk0, u8 unk1)
{
    unk_0x0 = unk0;
    unk_0x1 = unk1;
}

// 0x001B1FF4 (name is ours)
void SvPwpProject::SetState3()
{
    unk_0x2 = 3;
}

// 0x001B2000
SvPwpProject::SvPwpProject()
{
    unk_0x0 = 0;
    unk_0x1 = 0;
    unk_0x2 = 0;
    totalCost = 0;
    paidBells = 0;
    strcs.Clear();
}

// 0x0024EFB8 (name is ours)
void SvPwpProject::Clear()
{
    unk_0x0 = 0;
    unk_0x1 = 0;
    unk_0x2 = 0;
    totalCost = 0;
    paidBells = 0;
    strcs.Clear();
}

// 0x0070BE38 (name is ours)
bool SvPwpProject::IsState3() const
{
    return unk_0x2 == 3;
}

// 0x0070BE84 (name is ours)
bool SvPwpProject::IsPaid() const
{
    if ((unk_0x2 == 2 || unk_0x2 == 1) && totalCost != 0 && paidBells != 0 && totalCost <= paidBells) {
        return true;
    }
    return false;
}

// 0x0070BEF4 (name is ours)
bool SvPwpProject::IsState4() const
{
    return unk_0x2 == 4;
}

// 0x0024EF44 (name is ours)
void SvStrc::ReplaceId(u16 newId)
{
    if (id < STRC_ID_EMPTY && newId < STRC_ID_EMPTY) {
        id = newId;
    }
}

// 0x0020C0E0 (name is ours)
SvTownDataUnk1AE90::SvTownDataUnk1AE90()
{
    strc.Clear();
}

// 0x0020C0DC (name is ours)
void SvTownDataUnk1AE90::Clear()
{
    strc.Clear();
}

// 0x00713350 (name is ours)
bool SvTownDataUnk1AE90::HasStructure() const
{
    return !strc.IsEmpty();
}

// (NextPwpAccessor::GetStrcId falls through it into SvStrc::GetId)
// 0x003026FC (name is ours)
SvStrc* SvPwpProject::GetStrc()
{
    return &strcs;
}

// 0x0070BE64 (name is ours)
u32 SvPwpProject::GetPaidBells() const
{
    return paidBells;
}

// 0x0070BED4 (name is ours)
u32 SvPwpProject::GetTotalCost() const
{
    return totalCost;
}

// 0x0070BF08 (name is ours)
bool SvPwpProject::IsFortuneShopPaid() const
{
    bool result = false;
    // (the original calls it and ignores the result)
    GetGardenPlus();
    if ((unk_0x2 == 2 || unk_0x2 == 1) && totalCost != 0 && paidBells != 0 && totalCost <= paidBells) {
        if (!strcs.IsEmpty() && strcs.GetId() == STRUCTURE_FORTUNE_SHOP) {
            result = true;
        }
    }
    return result;
}

// 0x0070BF88 (name is ours)
s8 SvPwpProject::GetUnk0() const
{
    return unk_0x0;
}

// 0x0070BFA8 (name is ours)
s8 SvPwpProject::GetUnk1() const
{
    return unk_0x1;
}

// 0x0070BFC8 (name is ours)
s32 SvPwpProject::GetRemainingBells() const
{
    if (paidBells < totalCost) {
        return totalCost - paidBells;
    }
    return 0;
}

// 0x0070BFDC (name is ours)
bool SvPwpProject::HasTotalCost() const
{
    return totalCost != 0;
}

// the object of NextPwpAccessor::Get (an empty object; its methods read the save data)
// 0x00958234
NextPwpAccessor g_NextPwpAccessor;

// 0x0030CEDC (name is ours)
NextPwpAccessor* NextPwpAccessor::Get()
{
    return &g_NextPwpAccessor;
}

namespace {
// (inline) the project of the save data
inline SvPwpProject* GetNextPwp()
{
    return &GetGardenPlus()->data.townData.nextPwpToBuild;
}
} // namespace

// 0x00302704 (name is ours)
u32 NextPwpAccessor::GetStrcId() const
{
    return GetNextPwp()->strcs.GetId();
}

// 0x00718E6C (name is ours)
u8 NextPwpAccessor::GetUnitX() const
{
    return GetNextPwp()->strcs.GetX();
}

// 0x00718E90 (name is ours)
u8 NextPwpAccessor::GetUnitZ() const
{
    return GetNextPwp()->strcs.GetY();
}

// 0x00314A50 (name is ours)
bool NextPwpAccessor::IsInProgress() const
{
    if (GetNextPwp()->unk_0x2 == 0) {
        return false;
    }
    return !GetNextPwp()->IsState4();
}

// 0x0070BE20 (name is ours)
bool NextPwpAccessor::IsState3() const
{
    return GetNextPwp()->IsState3();
}

// 0x0070BE4C (name is ours)
u32 NextPwpAccessor::GetPaidBells() const
{
    return GetNextPwp()->GetPaidBells();
}

// 0x0070BE6C (name is ours)
bool NextPwpAccessor::IsPaid() const
{
    return GetNextPwp()->IsPaid();
}

// 0x0070BEBC (name is ours)
u32 NextPwpAccessor::GetTotalCost() const
{
    return GetNextPwp()->GetTotalCost();
}

// 0x0070BEDC (name is ours)
bool NextPwpAccessor::IsState4() const
{
    return GetNextPwp()->IsState4();
}

// 0x0070BF70 (name is ours)
s8 NextPwpAccessor::GetUnk0() const
{
    return GetNextPwp()->GetUnk0();
}

// 0x0070BF90 (name is ours)
s8 NextPwpAccessor::GetUnk1() const
{
    return GetNextPwp()->GetUnk1();
}

// 0x0070BFB0 (name is ours)
s32 NextPwpAccessor::GetRemainingBells() const
{
    return GetNextPwp()->GetRemainingBells();
}
