#include "Exhibition/dExhibitionEastBook.h"

// 0x0094F28C
AddressBook::Entry ExhibitionEastBook::s_Entries[ExhibitionEastBook::ENTRY_NUM] = {
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 0}}, 8},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 1}}, 4},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 2}}, 9},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 3}}, 12},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 4}}, 5},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 5}}, 0},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 6}}, 13},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 7}}, 1},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 8}}, 10},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 9}}, 6},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 10}}, 14},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 11}}, 2},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 12}}, 11},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 13}}, 7},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 14}}, 15},
    {{{0, 0, STRUCTURE_EXHIBITION_EAST_FIRST + 15}}, 3},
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
