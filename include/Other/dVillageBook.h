#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"

// RTTI 11VillageBook @ 0x008CB370
// vtable 0x008ECE20 (vptr 0x008ECE28), offset_to_top 0, 8 entries
// The book of the town (ADDRESS_BOOK_VILLAGE): the structures of the save data (SvStrcData::strcs; the index of an
// entry is the place in that list). Names are ours.
class VillageBook : public ::AddressBook
{
public:
    VillageBook(); // 0x001E5E38
    ~VillageBook() override; // 0x001E5E4C slot 0x00
    // 0x001E5E48 slot 0x04 (deleting dtor)
    void Build() override; // 0x001E5E30 slot 0x08
    void Reset() override; // 0x001E5E34 slot 0x0C
    u32 GetNum() override; // 0x00759EA8 slot 0x10
    // the index-th structure that is not empty
    Entry Get(u32 index) override; // 0x0071248C slot 0x14
};

inline u32 VillageBook::GetNum()
{
    return GetGardenPlus()->data.strcData.GetNormalPwpNum();
}

inline AddressBook::Entry VillageBook::Get(u32 index)
{
    Entry entry;
    entry.Clear();
    u32 num = 0;
    SvStrcData* strcData = &GetGardenPlus()->data.strcData;
    for (u32 i = 0; i < SvStrcList::STRC_NUM; i++) {
        SvStrc* strc = strcData->GetStrc(i);
        if (strc->IsEmpty()) {
            continue;
        }
        if (num != index) {
            num++;
            continue;
        }
        entry.unitX = strc->xCoord;
        entry.unitZ = strc->yCoord;
        entry.structure = strc->GetId();
        entry.index = i;
        return entry;
    }
    return entry;
}
