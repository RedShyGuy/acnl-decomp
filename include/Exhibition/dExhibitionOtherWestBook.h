#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 23ExhibitionOtherWestBook @ 0x008CCEFC
// vtable 0x008F7208 (vptr 0x008F7210), offset_to_top 0, 8 entries
// The book of the west section of the Happy Home Showcase (ADDRESS_BOOK_EXHIBITION_OTHER_WEST): the fixed structures of the acres of its stage (StrcData). Names are ours.
class ExhibitionOtherWestBook : public ::AddressBook
{
public:
    static const u32 ENTRY_NUM = 50;

    ExhibitionOtherWestBook(); // 0x003353D4
    ~ExhibitionOtherWestBook() override; // 0x003353E8 slot 0x00
    // 0x003353E4 slot 0x04 (deleting dtor)
    void Build() override; // 0x00335214 slot 0x08
    void Reset() override; // 0x003353C0 slot 0x0C
    u32 GetNum() override; // 0x00726618 slot 0x10
    // the entry (the empty entry when index is too large)
    Entry Get(u32 index) override; // 0x007265C8 slot 0x14

    static u32 s_Num;
    static Entry s_Entries[ENTRY_NUM];
};

inline u32 ExhibitionOtherWestBook::GetNum()
{
    return s_Num;
}

inline AddressBook::Entry ExhibitionOtherWestBook::Get(u32 index)
{
    if (index < s_Num) {
        return s_Entries[index];
    }
    Entry entry;
    entry.Clear();
    return entry;
}
