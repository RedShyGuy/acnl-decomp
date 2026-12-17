#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 12AutoCampBook @ 0x008CB4FC
// vtable 0x008EDF9C (vptr 0x008EDFA4), offset_to_top 0, 8 entries
class AutoCampBook : public ::AddressBook
{
public:
    AutoCampBook(); // ctor candidate(s) 0x001F8718 (unverified)
    ~AutoCampBook() override; // 0x001F8790 slot 0x00
    // 0x001F878C slot 0x04 (deleting dtor)
    void vf_0x08() override; // 0x001F8590 slot 0x08
    void vf_0x0C() override; // 0x001F870C slot 0x0C
    void vf_0x10() override; // 0x007128A0 slot 0x10
    void vf_0x14() override; // 0x00712770 slot 0x14
    void vf_0x1C() override; // 0x001F86A4 slot 0x1C
};
