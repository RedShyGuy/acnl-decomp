#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 14TourIslandBook @ 0x008CBE4C
// vtable 0x008F09DC (vptr 0x008F09E4), offset_to_top 0, 8 entries
// The book of the field of an island tour (ADDRESS_BOOK_TOUR_ISLAND): the builders of the tour enter positions with Add
// (the entries keep the position instead of a unit). Names are ours.
class TourIslandBook : public ::AddressBook
{
public:
    static const u32 ENTRY_NUM = 13;

    TourIslandBook(); // 0x0027C86C
    ~TourIslandBook() override; // 0x0027C880 slot 0x00
    // 0x0027C87C slot 0x04 (deleting dtor)
    // (both clear the table)
    void Build() override; // 0x0027C818 slot 0x08
    void Reset() override; // 0x0027C860 slot 0x0C
    u32 GetNum() override; // 0x0071B51C slot 0x10
    // the entry (the first one when index is too large)
    Entry Get(u32 index) override; // 0x0071B4FC slot 0x14
    // the next entry gets the position; returns its index
    s32 Add(const nn::math::VEC3* position) override; // 0x0027C824 slot 0x18
    void Clear() override; // 0x0027C7C0 slot 0x1C

    static u32 s_Num;
    static Entry s_Entries[ENTRY_NUM];
};

inline u32 TourIslandBook::GetNum()
{
    return s_Num;
}

inline AddressBook::Entry TourIslandBook::Get(u32 index)
{
    if (index < ENTRY_NUM) {
        return s_Entries[index];
    }
    return s_Entries[0];
}
