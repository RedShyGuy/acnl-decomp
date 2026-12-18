#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 22ExhibitionEntranceBook @ 0x008CCDD4
// vtable 0x008F6A20 (vptr 0x008F6A28), offset_to_top 0, 8 entries
// The book of the entrance of the Happy Home Showcase (ADDRESS_BOOK_EXHIBITION_ENTRANCE): the fixed structures of the acres of its stage (StrcData). Names are ours.
class ExhibitionEntranceBook : public ::AddressBook
{
public:
    static const u32 ENTRY_NUM = 30;

    ExhibitionEntranceBook(); // 0x00330090
    ~ExhibitionEntranceBook() override; // 0x003300A4 slot 0x00
    // 0x003300A0 slot 0x04 (deleting dtor)
    void Build() override; // 0x0032FED0 slot 0x08
    void Reset() override; // 0x0033007C slot 0x0C
    u32 GetNum() override; // 0x0072622C slot 0x10
    // the entry (the empty entry when index is too large)
    Entry Get(u32 index) override; // 0x007261DC slot 0x14

    static u32 s_Num;
    static Entry s_Entries[ENTRY_NUM];
};

inline u32 ExhibitionEntranceBook::GetNum()
{
    return s_Num;
}

inline AddressBook::Entry ExhibitionEntranceBook::Get(u32 index)
{
    if (index < s_Num) {
        return s_Entries[index];
    }
    Entry entry;
    entry.Clear();
    return entry;
}
