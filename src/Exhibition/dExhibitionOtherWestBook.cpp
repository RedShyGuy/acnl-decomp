#include "Exhibition/dExhibitionOtherWestBook.h"

#include "field/dFdInfo.h"
#include "field/dFieldRect.h"
#include "field/dStrcPlacer.h"
#include "stage/stage_Api.h"

namespace {
// the size of the stage in acres when it has no field
const u32 DEFAULT_SIZE = 4;
// the structures of one acre
const u32 ACRE_STRC_NUM = 20;
} // namespace

// 0x0094F004
u32 ExhibitionOtherWestBook::s_Num;
// 0x009873D0
AddressBook::Entry ExhibitionOtherWestBook::s_Entries[ExhibitionOtherWestBook::ENTRY_NUM];

// 0x003353D4 (name is ours)
ExhibitionOtherWestBook::ExhibitionOtherWestBook()
{
    // (only the vptr is set)
}

// 0x003353E8
// 0x003353E4 (deleting dtor)
ExhibitionOtherWestBook::~ExhibitionOtherWestBook()
{
    // empty (in the original too)
}

// 0x00335214
void ExhibitionOtherWestBook::Build()
{
    s_Num = 0;
    u32 width = DEFAULT_SIZE;
    u32 height = DEFAULT_SIZE;
    const stage::Info* info = stage::GetInfo(stage::NAME_EXHIBITION_WEST);
    if (info == NULL) {
        return;
    }
    const stage::FieldLayout* field = info->field;
    if (field != NULL) {
        width = field->width;
        height = field->height;
    }
    const FieldRect blocks(Vector2i::Zero(), Vector2i(width - 1, height - 1));
    const FieldRect::iterator end = blocks.end();
    for (FieldRect::iterator it = blocks.begin(); it != end; ++it) {
        StrcDataEntry strcs[ACRE_STRC_NUM];
        const u32 num = GetStrcDataEntries(strcs, sizeof(strcs), field->acres[(*it).y * width + (*it).x]);
        for (u32 i = 0; i < num; i++) {
            const u16 structure = strcs[i].structure;
            const Vector2i unit = FdInfo::ToUnit(*it, Vector2i(strcs[i].unitX, strcs[i].unitZ));
            const u32 index = s_Num;
            Entry& entry = s_Entries[index];
            entry.unitX = unit.x;
            entry.unitZ = unit.y;
            entry.structure = structure;
            entry.index = index;
            s_Num = index + 1;
        }
    }
}

// 0x003353C0
void ExhibitionOtherWestBook::Reset()
{
    s_Num = 0;
}
