#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 18ExhibitionEastBook @ 0x008CC82C
// vtable 0x008F46CC (vptr 0x008F46D4), offset_to_top 0, 8 entries
// The book of the east section of the Happy Home Showcase (ADDRESS_BOOK_EXHIBITION_EAST): a fixed table of its 16 structures (without units). Names are ours.
class ExhibitionEastBook : public ::AddressBook
{
public:
    static const u32 ENTRY_NUM = 16;

    ExhibitionEastBook(); // 0x002E11A0
    ~ExhibitionEastBook() override; // 0x002E11B4 slot 0x00
    // 0x002E11B0 slot 0x04 (deleting dtor)
    void Build() override; // 0x002E1198 slot 0x08
    void Reset() override; // 0x002E119C slot 0x0C
    u32 GetNum() override; // 0x007212E4 slot 0x10
    // the entry (the first one when index is too large)
    Entry Get(u32 index) override; // 0x00721280 slot 0x14

    static Entry s_Entries[ENTRY_NUM];
};

inline u32 ExhibitionEastBook::GetNum()
{
    return ENTRY_NUM;
}

inline AddressBook::Entry ExhibitionEastBook::Get(u32 index)
{
    if (index < GetNum()) {
        return s_Entries[index];
    }
    return s_Entries[0];
}
