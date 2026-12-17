#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 19ExhibitionNorthBook @ 0x008CC9F0
// vtable 0x008F4FF0 (vptr 0x008F4FF8), offset_to_top 0, 8 entries
class ExhibitionNorthBook : public ::AddressBook
{
public:
    ExhibitionNorthBook(); // ctor candidate(s) 0x002F96E4 (unverified)
    ~ExhibitionNorthBook() override; // 0x002F97C4 slot 0x00
    // 0x002F97C0 slot 0x04 (deleting dtor)
    void vf_0x08() override; // 0x002F96DC slot 0x08
    void vf_0x0C() override; // 0x002F96E0 slot 0x0C
    void vf_0x10() override; // 0x00724648 slot 0x10
    void vf_0x14() override; // 0x007245E4 slot 0x14
};
