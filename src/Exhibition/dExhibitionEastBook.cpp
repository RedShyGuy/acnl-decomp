#include "Exhibition/dExhibitionEastBook.h"

#include "Exhibition/dExhibitionPlaces.h"

// 0x0094F28C
AddressBook::Entry ExhibitionEastBook::s_Entries[ExhibitionEastBook::ENTRY_NUM] = {
    {{{g_ExhibitionPlaces[8].unitX, g_ExhibitionPlaces[8].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 0}}, 8},
    {{{g_ExhibitionPlaces[4].unitX, g_ExhibitionPlaces[4].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 1}}, 4},
    {{{g_ExhibitionPlaces[9].unitX, g_ExhibitionPlaces[9].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 2}}, 9},
    {{{g_ExhibitionPlaces[12].unitX, g_ExhibitionPlaces[12].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 3}}, 12},
    {{{g_ExhibitionPlaces[5].unitX, g_ExhibitionPlaces[5].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 4}}, 5},
    {{{g_ExhibitionPlaces[0].unitX, g_ExhibitionPlaces[0].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 5}}, 0},
    {{{g_ExhibitionPlaces[13].unitX, g_ExhibitionPlaces[13].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 6}}, 13},
    {{{g_ExhibitionPlaces[1].unitX, g_ExhibitionPlaces[1].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 7}}, 1},
    {{{g_ExhibitionPlaces[10].unitX, g_ExhibitionPlaces[10].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 8}}, 10},
    {{{g_ExhibitionPlaces[6].unitX, g_ExhibitionPlaces[6].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 9}}, 6},
    {{{g_ExhibitionPlaces[14].unitX, g_ExhibitionPlaces[14].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 10}}, 14},
    {{{g_ExhibitionPlaces[2].unitX, g_ExhibitionPlaces[2].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 11}}, 2},
    {{{g_ExhibitionPlaces[11].unitX, g_ExhibitionPlaces[11].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 12}}, 11},
    {{{g_ExhibitionPlaces[7].unitX, g_ExhibitionPlaces[7].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 13}}, 7},
    {{{g_ExhibitionPlaces[15].unitX, g_ExhibitionPlaces[15].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 14}}, 15},
    {{{g_ExhibitionPlaces[3].unitX, g_ExhibitionPlaces[3].unitZ, STRUCTURE_EXHIBITION_EAST_FIRST + 15}}, 3},
};

// 0x002E11A0 (name is ours)
ExhibitionEastBook::ExhibitionEastBook()
{
    // (only the vptr is set)
}

// 0x002E11B4
// 0x002E11B0 (deleting dtor)
ExhibitionEastBook::~ExhibitionEastBook()
{
    // empty (in the original too)
}

// 0x002E1198
void ExhibitionEastBook::Build()
{
    // empty (in the original too: the table is fixed)
}

// 0x002E119C
void ExhibitionEastBook::Reset()
{
    // empty (in the original too)
}
