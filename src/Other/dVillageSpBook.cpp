#include "Other/dVillageSpBook.h"
#include "ssys/ma/dVec3.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "field/dFdInfo.h"
#include "field/dFieldQuery.h"

// 0x00986DF0
AddressBook::Entry VillageSpBook::s_Entry;

// 0x0024F3A0 (name is ours)
void VillageSpBook::Clear()
{
    s_Entry.Clear();
}

// 0x0024F3C8
void VillageSpBook::Build()
{
    UpdateFenceLock(false);
}

// 0x0024F3D0 (name is ours)
void VillageSpBook::UpdateFenceLock(bool isForced)
{
    if (s_Entry.structure < STRUCTURE_EMPTY_SPACE) {
        s_Entry.Clear();
    }
    if (!isForced && !IsDreamOrFirstDay()) {
        return;
    }
    // (the entry was cleared above)
    if (s_Entry.structure < STRUCTURE_EMPTY_SPACE) {
        if (GetGardenPlus()->data.townData.townMap.oceanSide == 1) {
            if (s_Entry.structure == STRUCTURE_CAMPGROUND_FENCE_LOCK_1) {
                return;
            }
        } else if (s_Entry.structure == STRUCTURE_CAMPGROUND_FENCE_LOCK_2) {
            return;
        }
    }
    ssys::ma::Vec3 position;
    GetAutoCampPositionIfAny(&position);
    s32 x = 0;
    s32 z = 0;
    FdInfo::ToUnit(x, z, position);
    if (GetGardenPlus()->data.townData.townMap.oceanSide == 1) {
        s_Entry.unitX = x;
        s_Entry.unitZ = z;
        s_Entry.structure = STRUCTURE_CAMPGROUND_FENCE_LOCK_1;
        s_Entry.index = 0;
        return;
    }
    s_Entry.unitX = x;
    s_Entry.unitZ = z;
    s_Entry.structure = STRUCTURE_CAMPGROUND_FENCE_LOCK_2;
    s_Entry.index = 0;
}

// 0x0024F4E8
void VillageSpBook::Reset()
{
    Clear();
}

// 0x0024F4F4 (name is ours)
VillageSpBook::VillageSpBook()
{
    s_Entry.Clear();
}

// 0x0024F52C
// 0x0024F528 (deleting dtor)
VillageSpBook::~VillageSpBook()
{
    // empty (in the original too)
}

// 0x007191A8 (name is ours)
AddressBook::Entry* VillageSpBook::GetEntry(u32 index)
{
    return &s_Entry;
}
