#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 18ExhibitionEastBook @ 0x008CC82C
// vtable 0x008F46CC (vptr 0x008F46D4), offset_to_top 0, 8 entries
class ExhibitionEastBook : public ::AddressBook
{
public:
    ExhibitionEastBook(); // ctor candidate(s) 0x002E11A0 (unverified)
    ~ExhibitionEastBook() override; // 0x002E11B4 slot 0x00
    // 0x002E11B0 slot 0x04 (deleting dtor)
    void vf_0x08() override; // 0x002E1198 slot 0x08
    void vf_0x0C() override; // 0x002E119C slot 0x0C
    void vf_0x10() override; // 0x007212E4 slot 0x10
    void vf_0x14() override; // 0x00721280 slot 0x14
};
