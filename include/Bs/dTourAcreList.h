#pragma once

#include "decomp.h"
#include "ssys/ma/dLoadSplit.h"

namespace sead {
class Heap;
} // namespace sead

// The acre kinds of the tour fields from a file of the BsTourFieldResMgr ("TemplateData/village/sea_side_left.bin" etc.;
// all names are ours): entries of ACRE_KIND_NUM kinds (u16, 40 bytes each), m_Num of them.
struct TourAcreList
{
    // the kinds of an entry
    static const u32 ACRE_KIND_NUM = 20;

    TourAcreList(); // 0x002EEF5C
    ~TourAcreList(); // 0x002EEF70

    // copies the kinds of an entry (nothing for an index outside or without a file)
    void Copy(u16* kinds, u32 index) const; // 0x002EEE30
    // loads the file at once (true when it is there; on an error the file is freed)
    bool LoadSync(const char* path, sead::Heap* heap); // 0x002EEE64
    // frees the file
    bool Unload(); // 0x002EEEE8
    // starts / goes on loading the file (true when it is there)
    bool Load(const char* path, sead::Heap* heap); // 0x002EEF04

    ::ssys::ma::LoadSplit m_File; // 0x00
    u32 m_Num;                    // 0xEC the number of the entries
};
ASSERT_SIZE(TourAcreList, 0xF0);
