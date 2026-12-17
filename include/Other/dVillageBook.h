#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 11VillageBook @ 0x008CB370
// vtable 0x008ECE20 (vptr 0x008ECE28), offset_to_top 0, 8 entries
class VillageBook : public ::AddressBook
{
public:
    VillageBook(); // ctor candidate(s) 0x001E5E38 (unverified)
    ~VillageBook() override; // 0x001E5E4C slot 0x00
    // 0x001E5E48 slot 0x04 (deleting dtor)
    void vf_0x08() override; // 0x001E5E30 slot 0x08
    void vf_0x0C() override; // 0x001E5E34 slot 0x0C
    void vf_0x10() override; // 0x00759EA8 slot 0x10
    void vf_0x14() override; // 0x0071248C slot 0x14
};
