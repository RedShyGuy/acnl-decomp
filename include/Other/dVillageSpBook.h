#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 13VillageSpBook @ 0x008CBB1C
// vtable 0x008EF910 (vptr 0x008EF918), offset_to_top 0, 8 entries
// The extra book of the town (ADDRESS_BOOK_VILLAGE_SP): one entry, the lock of the fence of the campground
// (STRUCTURE_CAMPGROUND_FENCE_LOCK_1/_2 by the side of the ocean) at the position of the campground; it exists only on
// the first day of the player and in a dream town (or when it is forced). Names are ours.
class VillageSpBook : public ::AddressBook
{
public:
    VillageSpBook(); // 0x0024F4F4
    ~VillageSpBook() override; // 0x0024F52C slot 0x00
    // 0x0024F528 slot 0x04 (deleting dtor)
    // UpdateFenceLock(false)
    void Build() override; // 0x0024F3C8 slot 0x08
    // (clears the entry)
    void Reset() override; // 0x0024F4E8 slot 0x0C
    u32 GetNum() override; // 0x0071918C slot 0x10
    // the entry (index 0 only)
    Entry Get(u32 index) override; // 0x0071911C slot 0x14
    void Clear() override; // 0x0024F3A0 slot 0x1C

    // the entry is cleared and, when isForced or on the first day of the player / in a dream town, set again to the lock
    // of the fence (also called by 0x0024296C and 0x00242CA4)
    void UpdateFenceLock(bool isForced); // 0x0024F3D0
    // the entry itself (index is not used)
    Entry* GetEntry(u32 index); // 0x007191A8

    static Entry s_Entry;
};

inline u32 VillageSpBook::GetNum()
{
    if (s_Entry.structure < STRUCTURE_EMPTY_SPACE) {
        return 1;
    }
    return 0;
}

inline AddressBook::Entry VillageSpBook::Get(u32 index)
{
    Entry entry;
    entry.Clear();
    if (index != 0) {
        return entry;
    }
    if (s_Entry.structure < STRUCTURE_EMPTY_SPACE) {
        return s_Entry;
    }
    return entry;
}
