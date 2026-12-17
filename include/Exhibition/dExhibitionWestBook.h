#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 18ExhibitionWestBook @ 0x008CC838
// vtable 0x008F46F4 (vptr 0x008F46FC), offset_to_top 0, 8 entries
class ExhibitionWestBook : public ::AddressBook
{
public:
    ExhibitionWestBook(); // ctor candidate(s) 0x002E1E88 (unverified)
    ~ExhibitionWestBook() override; // 0x002E1E9C slot 0x00
    // 0x002E1E98 slot 0x04 (deleting dtor)
    void vf_0x08() override; // 0x002E1E80 slot 0x08
    void vf_0x0C() override; // 0x002E1E84 slot 0x0C
    void vf_0x10() override; // 0x00721350 slot 0x10
    void vf_0x14() override; // 0x007212EC slot 0x14
};
