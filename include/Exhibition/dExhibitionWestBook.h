#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 18ExhibitionWestBook @ 0x008CC838
// vtable 0x008F46F4 (vptr 0x008F46FC), offset_to_top 0, 8 entries
// The book of the west section of the Happy Home Showcase (ADDRESS_BOOK_EXHIBITION_WEST): a fixed table of its 16 structures (without units). Names are ours.
class ExhibitionWestBook : public ::AddressBook
{
public:
    static const u32 ENTRY_NUM = 16;

    ExhibitionWestBook(); // 0x002E1E88
    ~ExhibitionWestBook() override; // 0x002E1E9C slot 0x00
    // 0x002E1E98 slot 0x04 (deleting dtor)
    void Build() override; // 0x002E1E80 slot 0x08
    void Reset() override; // 0x002E1E84 slot 0x0C
    u32 GetNum() override; // 0x00721350 slot 0x10
    // the entry (the first one when index is too large)
    Entry Get(u32 index) override; // 0x007212EC slot 0x14

    static Entry s_Entries[ENTRY_NUM];
};

inline u32 ExhibitionWestBook::GetNum()
{
    return ENTRY_NUM;
}

inline AddressBook::Entry ExhibitionWestBook::Get(u32 index)
{
    if (index < GetNum()) {
        return s_Entries[index];
    }
    return s_Entries[0];
}
