#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"

// RTTI 9EventBook @ 0x008CD784
// vtable 0x008FA658 (vptr 0x008FA660), offset_to_top 0, 8 entries
// The book of the event structures of the town (ADDRESS_BOOK_EVENT): SvStrcData::eventPwps (the index of an entry is
// 100 + the place in that list). Names are ours.
class EventBook : public ::AddressBook
{
public:
    // the index of the first event structure in the entries
    static const s32 INDEX_FIRST = 100;

    EventBook(); // 0x006E5374
    ~EventBook() override; // 0x006E5388 slot 0x00
    // 0x006E5384 slot 0x04 (deleting dtor)
    void Build() override; // 0x006E536C slot 0x08
    void Reset() override; // 0x006E5370 slot 0x0C
    u32 GetNum() override; // 0x0075A25C slot 0x10
    // the index-th event structure that is not empty
    Entry Get(u32 index) override; // 0x0077083C slot 0x14
};

inline u32 EventBook::GetNum()
{
    return GetGardenPlus()->data.strcData.GetEventPwpNum();
}

inline AddressBook::Entry EventBook::Get(u32 index)
{
    Entry entry;
    entry.Clear();
    u32 num = 0;
    SvStrcData* strcData = &GetGardenPlus()->data.strcData;
    for (u32 i = 0; i < GetNum(); i++) {
        SvStrc* strc = strcData->GetEventPwp(i);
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
        entry.index = INDEX_FIRST + i;
        return entry;
    }
    return entry;
}
