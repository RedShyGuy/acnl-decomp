#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 9EventBook @ 0x008CD784
// vtable 0x008FA658 (vptr 0x008FA660), offset_to_top 0, 8 entries
class EventBook : public ::AddressBook
{
public:
    EventBook(); // ctor candidate(s) 0x006E5374 (unverified)
    ~EventBook() override; // 0x006E5388 slot 0x00
    // 0x006E5384 slot 0x04 (deleting dtor)
    void vf_0x08() override; // 0x006E536C slot 0x08
    void vf_0x0C() override; // 0x006E5370 slot 0x0C
    void vf_0x10() override; // 0x0075A25C slot 0x10
    void vf_0x14() override; // 0x0077083C slot 0x14
};
