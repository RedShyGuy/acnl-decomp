#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 22ExhibitionEntranceBook @ 0x008CCDD4
// vtable 0x008F6A20 (vptr 0x008F6A28), offset_to_top 0, 8 entries
class ExhibitionEntranceBook : public ::AddressBook
{
public:
    ExhibitionEntranceBook(); // ctor candidate(s) 0x00330090 (unverified)
    ~ExhibitionEntranceBook() override; // 0x003300A4 slot 0x00
    // 0x003300A0 slot 0x04 (deleting dtor)
    void vf_0x08() override; // 0x0032FED0 slot 0x08
    void vf_0x0C() override; // 0x0033007C slot 0x0C
    void vf_0x10() override; // 0x0072622C slot 0x10
    void vf_0x14() override; // 0x007261DC slot 0x14
};
