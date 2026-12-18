#include "Other/dVillageBook.h"

// 0x001E5E38 (name is ours)
VillageBook::VillageBook()
{
    // (only the vptr is set)
}

// 0x001E5E4C
// 0x001E5E48 (deleting dtor)
VillageBook::~VillageBook()
{
    // empty (in the original too)
}

// 0x001E5E30
void VillageBook::Build()
{
    // empty (in the original too: the entries are read from the save data)
}

// 0x001E5E34
void VillageBook::Reset()
{
    // empty (in the original too)
}
