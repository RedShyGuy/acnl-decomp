#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 24ExhibitionOtherNorthBook @ 0x008CCFF4
// vtable 0x008F7874 (vptr 0x008F787C), offset_to_top 0, 8 entries
// The book of the north section of the Happy Home Showcase (ADDRESS_BOOK_EXHIBITION_OTHER_NORTH): the fixed structures of the acres of its stage (StrcData). Names are ours.
class ExhibitionOtherNorthBook : public ::AddressBook
{
public:
    static const u32 ENTRY_NUM = 50;

    ExhibitionOtherNorthBook(); // 0x0033DDB4
    ~ExhibitionOtherNorthBook() override; // 0x0033DDC8 slot 0x00
    // 0x0033DDC4 slot 0x04 (deleting dtor)
    void Build() override; // 0x0033DBF4 slot 0x08
    void Reset() override; // 0x0033DDA0 slot 0x0C
    u32 GetNum() override; // 0x00726754 slot 0x10
    // the entry (the empty entry when index is too large)
    Entry Get(u32 index) override; // 0x00726704 slot 0x14

    static u32 s_Num;
    static Entry s_Entries[ENTRY_NUM];
};

inline u32 ExhibitionOtherNorthBook::GetNum()
{
    return s_Num;
}

inline AddressBook::Entry ExhibitionOtherNorthBook::Get(u32 index)
{
    if (index < s_Num) {
        return s_Entries[index];
    }
    Entry entry;
    entry.Clear();
    return entry;
}
