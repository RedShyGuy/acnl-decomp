#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"

// RTTI 12DowntownBook @ 0x008CB5E4
// vtable 0x008EE374 (vptr 0x008EE37C), offset_to_top 0, 8 entries
// The book of Main Street (ADDRESS_BOOK_DOWNTOWN): the fixed structures of its acres (StrcData), collected once for
// each side of the ocean of the town; the entries of the side of the town are used. Names are ours.
class DowntownBook : public ::AddressBook
{
public:
    // the entries of one side
    static const u32 ENTRY_NUM = 30;
    // the sides of the ocean (SvTownMap::oceanSide)
    static const u32 SIDE_NUM = 2;

    DowntownBook(); // 0x001FFA1C
    ~DowntownBook(); // 0x001FFA30 slot 0x00
    // 0x001FFA2C slot 0x04 (deleting dtor)
    void Build(); // 0x001FF730 slot 0x08
    void Reset(); // 0x001FFA04 slot 0x0C
    u32 GetNum(); // 0x00712FB8 slot 0x10
    // the entry of the side of the town (the first entry of side 0 when index is too large)
    Entry Get(u32 index); // 0x00712F1C slot 0x14

    // the numbers of entries of side 0 and side 1 (two variables: they lie in front of the arrays of the block)
    static u32 s_Num0;
    static u32 s_Num1;
    static Entry s_Entries[SIDE_NUM][ENTRY_NUM];
};

inline u32 DowntownBook::GetNum()
{
    const u8 side = GetGardenPlus()->data.townData.townMap.oceanSide;
    if (side == 0) {
        return s_Num0;
    }
    if (side == 1) {
        return s_Num1;
    }
    return 0;
}

inline AddressBook::Entry DowntownBook::Get(u32 index)
{
    if (index < GetNum()) {
        const u8 side = GetGardenPlus()->data.townData.townMap.oceanSide;
        if (side == 0) {
            return s_Entries[0][index];
        }
        if (side == 1) {
            return s_Entries[1][index];
        }
    }
    return s_Entries[0][0];
}
