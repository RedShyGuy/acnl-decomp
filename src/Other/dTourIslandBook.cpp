#include "Other/dTourIslandBook.h"

// 0x0094EFF8
u32 TourIslandBook::s_Num = 0;

// 0x00986E00
AddressBook::Entry TourIslandBook::s_Entries[TourIslandBook::ENTRY_NUM];

// 0x0027C7C0 (name is ours)
void TourIslandBook::Clear()
{
    for (u32 i = 0; i < ENTRY_NUM; i++) {
        s_Entries[i].Clear();
    }
    s_Num = 0;
}

// 0x0027C818
void TourIslandBook::Build()
{
    Clear();
}

// 0x0027C824 (name is ours)
s32 TourIslandBook::Add(const nn::math::VEC3* position)
{
    const u32 num = s_Num;
    s_Entries[num].position = *position;
    s_Entries[num].index = num;
    s_Num = num + 1;
    return s_Entries[s_Num - 1].index;
}

// 0x0027C860
void TourIslandBook::Reset()
{
    Clear();
}

// 0x0027C86C (name is ours)
TourIslandBook::TourIslandBook()
{
    // (only the vptr is set)
}

// 0x0027C880
// 0x0027C87C (deleting dtor)
TourIslandBook::~TourIslandBook()
{
    // empty (in the original too)
}
