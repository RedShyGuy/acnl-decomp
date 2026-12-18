#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 12AutoCampBook @ 0x008CB4FC
// vtable 0x008EDF9C (vptr 0x008EDFA4), offset_to_top 0, 8 entries
// The book of the campground (ADDRESS_BOOK_AUTO_CAMP): the fire pit, the hammock and the water pump at fixed units (by the
// side of the ocean) and the two camping cars when a character stays in them. Names are ours.
class AutoCampBook : public ::AddressBook
{
public:
    static const u32 ENTRY_NUM = 5;

    AutoCampBook(); // 0x001F8718
    ~AutoCampBook() override; // 0x001F8790 slot 0x00
    // 0x001F878C slot 0x04 (deleting dtor)
    // Setup by the side of the ocean of the town
    void Build() override; // 0x001F8590 slot 0x08
    // (clears the table)
    void Reset() override; // 0x001F870C slot 0x0C
    // the entries with a structure
    u32 GetNum() override; // 0x007128A0 slot 0x10
    // the index-th entry with a structure
    Entry Get(u32 index) override; // 0x00712770 slot 0x14
    void Clear() override; // 0x001F86A4 slot 0x1C

    // the table is set for the side isRight of the ocean (also called by 0x0024186C and 0x006A6E64)
    void Setup(bool isRight); // 0x001F85D0
    // the entries 3 and 4: the camping cars that have a character (SvCampground::campingCars)
    void SetupCampingCars(bool isRight); // 0x001F847C
    // the entry index (the first one when index is too large)
    Entry* GetEntry(u32 index); // 0x007128EC

    static Entry s_Entries[ENTRY_NUM];
};

inline u32 AutoCampBook::GetNum()
{
    u32 num = 0;
    for (u32 i = 0; i < ENTRY_NUM; i++) {
        if (s_Entries[i].structure < STRUCTURE_EMPTY_SPACE) {
            num++;
        }
    }
    return num;
}

inline AddressBook::Entry AutoCampBook::Get(u32 index)
{
    Entry entry;
    entry.Clear();
    if (index >= ENTRY_NUM) {
        return entry;
    }
    s32 num = -1;
    for (u32 i = 0; i < ENTRY_NUM; i++) {
        if (s_Entries[i].structure < STRUCTURE_EMPTY_SPACE) {
            num++;
        }
        if (num == static_cast<s32>(index)) {
            return s_Entries[i];
        }
    }
    return entry;
}
