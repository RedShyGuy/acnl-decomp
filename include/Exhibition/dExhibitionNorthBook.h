#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 19ExhibitionNorthBook @ 0x008CC9F0
// vtable 0x008F4FF0 (vptr 0x008F4FF8), offset_to_top 0, 8 entries
// The book of the north section of the Happy Home Showcase (ADDRESS_BOOK_EXHIBITION_NORTH): a fixed table of its 16 structures (without units). Names are ours.
class ExhibitionNorthBook : public ::AddressBook
{
public:
    static const u32 ENTRY_NUM = 16;

    ExhibitionNorthBook(); // 0x002F96E4
    ~ExhibitionNorthBook() override; // 0x002F97C4 slot 0x00
    // 0x002F97C0 slot 0x04 (deleting dtor)
    void Build() override; // 0x002F96DC slot 0x08
    void Reset() override; // 0x002F96E0 slot 0x0C
    u32 GetNum() override; // 0x00724648 slot 0x10
    // the entry (the first one when index is too large)
    Entry Get(u32 index) override; // 0x007245E4 slot 0x14

    static Entry s_Entries[ENTRY_NUM];
};

inline u32 ExhibitionNorthBook::GetNum()
{
    return ENTRY_NUM;
}

inline AddressBook::Entry ExhibitionNorthBook::Get(u32 index)
{
    if (index < GetNum()) {
        return s_Entries[index];
    }
    return s_Entries[0];
}
