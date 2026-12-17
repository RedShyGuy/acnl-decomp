#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"

// RTTI 14TourIslandBook @ 0x008CBE4C
// vtable 0x008F09DC (vptr 0x008F09E4), offset_to_top 0, 8 entries
class TourIslandBook : public ::AddressBook
{
public:
    TourIslandBook(); // ctor candidate(s) 0x0027C86C (unverified)
    ~TourIslandBook() override; // 0x0027C880 slot 0x00
    // 0x0027C87C slot 0x04 (deleting dtor)
    void vf_0x08() override; // 0x0027C818 slot 0x08
    void vf_0x0C() override; // 0x0027C860 slot 0x0C
    void vf_0x10() override; // 0x0071B51C slot 0x10
    void vf_0x14() override; // 0x0071B4FC slot 0x14
    s32 vf_0x18(const nn::math::VEC3* position) override; // 0x0027C824 slot 0x18
    void vf_0x1C() override; // 0x0027C7C0 slot 0x1C
};
