#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 12DowntownBook @ 0x008CB5E4
// vtable 0x008EE374 (vptr 0x008EE37C), offset_to_top 0, 8 entries
class DowntownBook : public ::AddressBook
{
public:
    DowntownBook(); // ctor candidate(s) 0x001FFA1C (unverified)
    ~DowntownBook() override; // 0x001FFA30 slot 0x00
    // 0x001FFA2C slot 0x04 (deleting dtor)
    void vf_0x08() override; // 0x001FF730 slot 0x08
    void vf_0x0C() override; // 0x001FFA04 slot 0x0C
    void vf_0x10() override; // 0x00712FB8 slot 0x10
    void vf_0x14() override; // 0x00712F1C slot 0x14
};
