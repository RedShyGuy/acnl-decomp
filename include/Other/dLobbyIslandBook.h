#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 15LobbyIslandBook @ 0x008CC0BC
// vtable 0x008F1AF8 (vptr 0x008F1B00), offset_to_top 0, 8 entries
class LobbyIslandBook : public ::AddressBook
{
public:
    LobbyIslandBook(); // ctor candidate(s) 0x0029BE60 (unverified)
    ~LobbyIslandBook() override; // 0x0029BE74 slot 0x00
    // 0x0029BE70 slot 0x04 (deleting dtor)
    void vf_0x08() override; // 0x0029BE58 slot 0x08
    void vf_0x0C() override; // 0x0029BE5C slot 0x0C
    void vf_0x10() override; // 0x0071BF20 slot 0x10
    void vf_0x14() override; // 0x0071BE4C slot 0x14
};
