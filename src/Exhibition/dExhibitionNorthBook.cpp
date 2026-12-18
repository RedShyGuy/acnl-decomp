#include "Exhibition/dExhibitionNorthBook.h"

// 0x0094F18C
AddressBook::Entry ExhibitionNorthBook::s_Entries[ExhibitionNorthBook::ENTRY_NUM] = {
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 0}}, 1},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 1}}, 2},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 2}}, 5},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 3}}, 6},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 4}}, 0},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 5}}, 3},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 6}}, 4},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 7}}, 7},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 8}}, 9},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 9}}, 10},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 10}}, 8},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 11}}, 11},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 12}}, 13},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 13}}, 14},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 14}}, 12},
    {{{0, 0, STRUCTURE_EXHIBITION_NORTH_FIRST + 15}}, 15},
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
