#include "Exhibition/dExhibitionNorthBook.h"

#include "Exhibition/dExhibitionPlaces.h"

// 0x0094F18C
AddressBook::Entry ExhibitionNorthBook::s_Entries[ExhibitionNorthBook::ENTRY_NUM] = {
    {{{g_ExhibitionPlaces[1].unitX, g_ExhibitionPlaces[1].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 0}}, 1},
    {{{g_ExhibitionPlaces[2].unitX, g_ExhibitionPlaces[2].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 1}}, 2},
    {{{g_ExhibitionPlaces[5].unitX, g_ExhibitionPlaces[5].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 2}}, 5},
    {{{g_ExhibitionPlaces[6].unitX, g_ExhibitionPlaces[6].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 3}}, 6},
    {{{g_ExhibitionPlaces[0].unitX, g_ExhibitionPlaces[0].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 4}}, 0},
    {{{g_ExhibitionPlaces[3].unitX, g_ExhibitionPlaces[3].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 5}}, 3},
    {{{g_ExhibitionPlaces[4].unitX, g_ExhibitionPlaces[4].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 6}}, 4},
    {{{g_ExhibitionPlaces[7].unitX, g_ExhibitionPlaces[7].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 7}}, 7},
    {{{g_ExhibitionPlaces[9].unitX, g_ExhibitionPlaces[9].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 8}}, 9},
    {{{g_ExhibitionPlaces[10].unitX, g_ExhibitionPlaces[10].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 9}}, 10},
    {{{g_ExhibitionPlaces[8].unitX, g_ExhibitionPlaces[8].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 10}}, 8},
    {{{g_ExhibitionPlaces[11].unitX, g_ExhibitionPlaces[11].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 11}}, 11},
    {{{g_ExhibitionPlaces[13].unitX, g_ExhibitionPlaces[13].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 12}}, 13},
    {{{g_ExhibitionPlaces[14].unitX, g_ExhibitionPlaces[14].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 13}}, 14},
    {{{g_ExhibitionPlaces[12].unitX, g_ExhibitionPlaces[12].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 14}}, 12},
    {{{g_ExhibitionPlaces[15].unitX, g_ExhibitionPlaces[15].unitZ, STRUCTURE_EXHIBITION_NORTH_FIRST + 15}}, 15},
};

// 0x002F96E4 (name is ours)
ExhibitionNorthBook::ExhibitionNorthBook()
{
    // (only the vptr is set)
}

// 0x002F97C4
// 0x002F97C0 (deleting dtor)
ExhibitionNorthBook::~ExhibitionNorthBook()
{
    // empty (in the original too)
}

// 0x002F96DC
void ExhibitionNorthBook::Build()
{
    // empty (in the original too: the table is fixed)
}

// 0x002F96E0
void ExhibitionNorthBook::Reset()
{
    // empty (in the original too)
}
