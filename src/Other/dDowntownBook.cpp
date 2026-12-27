#include "Other/dDowntownBook.h"

#include "field/dFdInfo.h"
#include "field/dFieldRect.h"
#include "field/dStrcPlacer.h"
#include "field/field_Extern.h"
#include "stage/stage_Api.h"

namespace {
// the size of Main Street in acres when its stage has no field
const u32 DEFAULT_WIDTH = 4;
const u32 DEFAULT_HEIGHT = 2;
// the acres of Main Street
const u32 ACRE_NUM = DEFAULT_WIDTH * DEFAULT_HEIGHT;
// the structures of one acre
const u32 ACRE_STRC_NUM = 20;
} // namespace

// 0x0094EFF0
u32 DowntownBook::s_Num0;
// 0x0094EFF4
u32 DowntownBook::s_Num1;
// 0x00986A30
AddressBook::Entry DowntownBook::s_Entries[DowntownBook::SIDE_NUM][DowntownBook::ENTRY_NUM];
// the units of the tables of the Exhibition West/North/East books (the group of the address books)
// 0x007956DC (static initializer)

// 0x001FFA1C (name is ours)
DowntownBook::DowntownBook()
{
    // (only the vptr is set)
}

// 0x001FFA30
// 0x001FFA2C (deleting dtor)
DowntownBook::~DowntownBook()
{
    // empty (in the original too)
}

// 0x001FF730
void DowntownBook::Build()
{
    s_Num0 = 0;
    s_Num1 = 0;
    u32 width = DEFAULT_WIDTH;
    u32 height = DEFAULT_HEIGHT;
    const stage::Info* info = stage::GetInfo(stage::NAME_DOWNTOWN);
    if (info != NULL && info->field != NULL) {
        width = info->field->width;
        height = info->field->height;
    }
    const FieldRect blocks(Vector2i::Zero(), Vector2i(width - 1, height - 1));
    const FieldRect::iterator end = blocks.end();

    // the side 0
    u16 acres[ACRE_NUM];
    Func6FB288(acres, sizeof(acres), 0);
    for (FieldRect::iterator it = blocks.begin(); it != end; ++it) {
        StrcDataEntry strcs[ACRE_STRC_NUM];
        const u32 num = GetStrcDataEntries(strcs, sizeof(strcs), acres[(*it).y * width + (*it).x]);
        for (u32 i = 0; i < num; i++) {
            const u16 structure = strcs[i].structure;
            const Vector2i unit = FdInfo::ToUnit(*it, Vector2i(strcs[i].unitX, strcs[i].unitZ));
            const u32 index = s_Num0;
            Entry& entry = s_Entries[0][index];
            entry.unitX = unit.x;
            entry.unitZ = unit.y;
            entry.structure = structure;
            entry.index = index;
            s_Num0 = index + 1;
        }
    }

    // the side 1
    Func6FB288(acres, sizeof(acres), 1);
    for (FieldRect::iterator it = blocks.begin(); it != end; ++it) {
        StrcDataEntry strcs[ACRE_STRC_NUM];
        const u32 num = GetStrcDataEntries(strcs, sizeof(strcs), acres[(*it).y * width + (*it).x]);
        for (u32 i = 0; i < num; i++) {
            const u16 structure = strcs[i].structure;
            const Vector2i unit = FdInfo::ToUnit(*it, Vector2i(strcs[i].unitX, strcs[i].unitZ));
            const u32 index = s_Num1;
            Entry& entry = s_Entries[1][index];
            entry.unitX = unit.x;
            entry.unitZ = unit.y;
            entry.structure = structure;
            entry.index = index;
            s_Num1 = index + 1;
        }
    }
}

// 0x001FFA04
void DowntownBook::Reset()
{
    s_Num0 = 0;
    s_Num1 = 0;
}
