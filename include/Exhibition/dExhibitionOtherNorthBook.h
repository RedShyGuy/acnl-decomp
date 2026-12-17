#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 24ExhibitionOtherNorthBook @ 0x008CCFF4
// vtable 0x008F7874 (vptr 0x008F787C), offset_to_top 0, 8 entries
class ExhibitionOtherNorthBook : public ::AddressBook
{
public:
    ExhibitionOtherNorthBook(); // ctor candidate(s) 0x0033DDB4 (unverified)
    ~ExhibitionOtherNorthBook() override; // 0x0033DDC8 slot 0x00
    // 0x0033DDC4 slot 0x04 (deleting dtor)
    void vf_0x08() override; // 0x0033DBF4 slot 0x08
    void vf_0x0C() override; // 0x0033DDA0 slot 0x0C
    void vf_0x10() override; // 0x00726754 slot 0x10
    void vf_0x14() override; // 0x00726704 slot 0x14
};
