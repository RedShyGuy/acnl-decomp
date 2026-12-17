#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 13VillageSpBook @ 0x008CBB1C
// vtable 0x008EF910 (vptr 0x008EF918), offset_to_top 0, 8 entries
class VillageSpBook : public ::AddressBook
{
public:
    VillageSpBook(); // ctor candidate(s) 0x0024F4F4 (unverified)
    ~VillageSpBook() override; // 0x0024F52C slot 0x00
    // 0x0024F528 slot 0x04 (deleting dtor)
    void vf_0x08() override; // 0x0024F3C8 slot 0x08
    void vf_0x0C() override; // 0x0024F4E8 slot 0x0C
    void vf_0x10() override; // 0x0071918C slot 0x10
    void vf_0x14() override; // 0x0071911C slot 0x14
    void vf_0x1C() override; // 0x0024F3A0 slot 0x1C
};
