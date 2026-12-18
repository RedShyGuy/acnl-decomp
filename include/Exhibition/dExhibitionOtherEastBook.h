#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 23ExhibitionOtherEastBook @ 0x008CCEF0
// vtable 0x008F71E0 (vptr 0x008F71E8), offset_to_top 0, 8 entries
// The book of the east section of the Happy Home Showcase (ADDRESS_BOOK_EXHIBITION_OTHER_EAST): the fixed structures of the acres of its stage (StrcData). Names are ours.
class ExhibitionOtherEastBook : public ::AddressBook
{
public:
    static const u32 ENTRY_NUM = 50;

    ExhibitionOtherEastBook(); // 0x003351FC
    ~ExhibitionOtherEastBook() override; // 0x00335210 slot 0x00
    // 0x0033520C slot 0x04 (deleting dtor)
    void Build() override; // 0x0033503C slot 0x08
    void Reset() override; // 0x003351E8 slot 0x0C
    u32 GetNum() override; // 0x007265B8 slot 0x10
    // the entry (the empty entry when index is too large)
    Entry Get(u32 index) override; // 0x00726568 slot 0x14

    static u32 s_Num;
    static Entry s_Entries[ENTRY_NUM];
};

inline u32 ExhibitionOtherEastBook::GetNum()
{
    return s_Num;
}

inline AddressBook::Entry ExhibitionOtherEastBook::Get(u32 index)
{
    if (index < s_Num) {
        return s_Entries[index];
    }
    Entry entry;
    entry.Clear();
    return entry;
}
