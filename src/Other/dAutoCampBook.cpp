#include "Other/dAutoCampBook.h"
#include "Npc/dNpcId.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"

// 0x00987A10
AddressBook::Entry AutoCampBook::s_Entries[AutoCampBook::ENTRY_NUM];

namespace {
// the entries of the camping cars
const u32 ENTRY_CAMPING_CAR_1 = 3;
const u32 ENTRY_CAMPING_CAR_2 = 4;
} // namespace

// 0x001F847C (name is ours)
void AutoCampBook::SetupCampingCars(bool isRight)
{
    s_Entries[ENTRY_CAMPING_CAR_1].Clear();
    s_Entries[ENTRY_CAMPING_CAR_2].Clear();
    SvCampground* campground = &GetGardenPlus()->data.townData.shops.campground;
    if (campground == NULL) {
        return;
    }
    if (isRight) {
        if (IsValidNpcId(campground->campingCars[0])) {
            s_Entries[ENTRY_CAMPING_CAR_1].unitX = 9;
            s_Entries[ENTRY_CAMPING_CAR_1].unitZ = 3;
            s_Entries[ENTRY_CAMPING_CAR_1].structure = STRUCTURE_CAMPING_CAR_1;
            s_Entries[ENTRY_CAMPING_CAR_1].index = ENTRY_CAMPING_CAR_1;
        }
        if (IsValidNpcId(campground->campingCars[1])) {
            s_Entries[ENTRY_CAMPING_CAR_2].unitX = 12;
            s_Entries[ENTRY_CAMPING_CAR_2].unitZ = 6;
            s_Entries[ENTRY_CAMPING_CAR_2].structure = STRUCTURE_CAMPING_CAR_2;
            s_Entries[ENTRY_CAMPING_CAR_2].index = ENTRY_CAMPING_CAR_2;
        }
        return;
    }
    if (IsValidNpcId(campground->campingCars[0])) {
        s_Entries[ENTRY_CAMPING_CAR_1].unitX = 10;
        s_Entries[ENTRY_CAMPING_CAR_1].unitZ = 3;
        s_Entries[ENTRY_CAMPING_CAR_1].structure = STRUCTURE_CAMPING_CAR_1;
        s_Entries[ENTRY_CAMPING_CAR_1].index = ENTRY_CAMPING_CAR_1;
    }
    if (IsValidNpcId(campground->campingCars[1])) {
        s_Entries[ENTRY_CAMPING_CAR_2].unitX = 13;
        s_Entries[ENTRY_CAMPING_CAR_2].unitZ = 6;
        s_Entries[ENTRY_CAMPING_CAR_2].structure = STRUCTURE_CAMPING_CAR_2;
        s_Entries[ENTRY_CAMPING_CAR_2].index = ENTRY_CAMPING_CAR_2;
    }
}

// 0x001F8590
void AutoCampBook::Build()
{
    if (GetGardenPlus()->data.townData.townMap.oceanSide != 0) {
        Setup(true);
        return;
    }
    Setup(false);
}

// 0x001F85D0 (name is ours)
void AutoCampBook::Setup(bool isRight)
{
    Clear();
    if (isRight) {
        s_Entries[0].unitX = 8;
        s_Entries[0].unitZ = 12;
        s_Entries[0].structure = STRUCTURE_FIRE_PIT;
        s_Entries[0].index = 0;
        s_Entries[1].unitX = 3;
        s_Entries[1].unitZ = 12;
        s_Entries[1].structure = STRUCTURE_HAMMOCK;
        s_Entries[1].index = 1;
        s_Entries[2].unitX = 2;
        s_Entries[2].unitZ = 9;
        s_Entries[2].structure = STRUCTURE_WATER_PUMP;
        s_Entries[2].index = 2;
    } else {
        s_Entries[0].unitX = 6;
        s_Entries[0].unitZ = 12;
        s_Entries[0].structure = STRUCTURE_FIRE_PIT;
        s_Entries[0].index = 0;
        s_Entries[1].unitX = 11;
        s_Entries[1].unitZ = 12;
        s_Entries[1].structure = STRUCTURE_HAMMOCK;
        s_Entries[1].index = 1;
        s_Entries[2].unitX = 14;
        s_Entries[2].unitZ = 10;
        s_Entries[2].structure = STRUCTURE_WATER_PUMP;
        s_Entries[2].index = 2;
    }
    SetupCampingCars(isRight);
}

// 0x001F86A4 (name is ours)
void AutoCampBook::Clear()
{
    for (u32 i = 0; i < ENTRY_NUM; i++) {
        s_Entries[i].Clear();
    }
}

// 0x001F870C
void AutoCampBook::Reset()
{
    Clear();
}

// 0x001F8718 (name is ours)
AutoCampBook::AutoCampBook()
{
    for (u32 i = 0; i < ENTRY_NUM; i++) {
        s_Entries[i].Clear();
    }
}

// 0x001F8790
// 0x001F878C (deleting dtor)
AutoCampBook::~AutoCampBook()
{
    // empty (in the original too)
}

// 0x007128EC (name is ours)
AddressBook::Entry* AutoCampBook::GetEntry(u32 index)
{
    if (index < ENTRY_NUM) {
        return &s_Entries[index];
    }
    return &s_Entries[0];
}
