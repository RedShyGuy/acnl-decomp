#include "Exhibition/dExhibitionWestBook.h"

// 0x0094F08C
AddressBook::Entry ExhibitionWestBook::s_Entries[ExhibitionWestBook::ENTRY_NUM] = {
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 0}}, 11},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 1}}, 7},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 2}}, 10},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 3}}, 15},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 4}}, 6},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 5}}, 3},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 6}}, 14},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 7}}, 2},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 8}}, 9},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 9}}, 5},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 10}}, 13},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 11}}, 1},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 12}}, 8},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 13}}, 4},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 14}}, 12},
    {{{0, 0, STRUCTURE_EXHIBITION_WEST_FIRST + 15}}, 0},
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
