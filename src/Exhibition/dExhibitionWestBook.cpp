#include "Exhibition/dExhibitionWestBook.h"

#include "Exhibition/dExhibitionPlaces.h"

// 0x0094F08C
AddressBook::Entry ExhibitionWestBook::s_Entries[ExhibitionWestBook::ENTRY_NUM] = {
    {{{g_ExhibitionPlaces[11].unitX, g_ExhibitionPlaces[11].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 0}}, 11},
    {{{g_ExhibitionPlaces[7].unitX, g_ExhibitionPlaces[7].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 1}}, 7},
    {{{g_ExhibitionPlaces[10].unitX, g_ExhibitionPlaces[10].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 2}}, 10},
    {{{g_ExhibitionPlaces[15].unitX, g_ExhibitionPlaces[15].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 3}}, 15},
    {{{g_ExhibitionPlaces[6].unitX, g_ExhibitionPlaces[6].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 4}}, 6},
    {{{g_ExhibitionPlaces[3].unitX, g_ExhibitionPlaces[3].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 5}}, 3},
    {{{g_ExhibitionPlaces[14].unitX, g_ExhibitionPlaces[14].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 6}}, 14},
    {{{g_ExhibitionPlaces[2].unitX, g_ExhibitionPlaces[2].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 7}}, 2},
    {{{g_ExhibitionPlaces[9].unitX, g_ExhibitionPlaces[9].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 8}}, 9},
    {{{g_ExhibitionPlaces[5].unitX, g_ExhibitionPlaces[5].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 9}}, 5},
    {{{g_ExhibitionPlaces[13].unitX, g_ExhibitionPlaces[13].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 10}}, 13},
    {{{g_ExhibitionPlaces[1].unitX, g_ExhibitionPlaces[1].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 11}}, 1},
    {{{g_ExhibitionPlaces[8].unitX, g_ExhibitionPlaces[8].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 12}}, 8},
    {{{g_ExhibitionPlaces[4].unitX, g_ExhibitionPlaces[4].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 13}}, 4},
    {{{g_ExhibitionPlaces[12].unitX, g_ExhibitionPlaces[12].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 14}}, 12},
    {{{g_ExhibitionPlaces[0].unitX, g_ExhibitionPlaces[0].unitZ, STRUCTURE_EXHIBITION_WEST_FIRST + 15}}, 0},
};

// 0x002E1E88 (name is ours)
ExhibitionWestBook::ExhibitionWestBook()
{
    // (only the vptr is set)
}

// 0x002E1E9C
// 0x002E1E98 (deleting dtor)
ExhibitionWestBook::~ExhibitionWestBook()
{
    // empty (in the original too)
}

// 0x002E1E80
void ExhibitionWestBook::Build()
{
    // empty (in the original too: the table is fixed)
}

// 0x002E1E84
void ExhibitionWestBook::Reset()
{
    // empty (in the original too)
}
