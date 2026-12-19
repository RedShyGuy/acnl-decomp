#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "stage/stage_Extern.h"

// (only dAddressBook.cpp sets it to DECOMP_EMIT_COPY: one copy of the inline operator->)
#ifndef ADDRESS_BOOK_EMIT_COPY
#define ADDRESS_BOOK_EMIT_COPY
#endif

// RTTI 11AddressBook @ 0x008CB22C
// The structures of a field ("addresses": the houses, the shops, the public works projects ...) in a list that the game
// walks through (the field builders, the structure manager BsStrcMgr, the map of the menu, the NPCs). The base of the
// fourteen books of the fields (one object of each is made by 0x0024418C and kept in the table 0x00AB8DF4, see
// AddressBookId; the step 0x00243668 calls Build on all of them). The binary has no vtable of the base (it is
// abstract); the class name is from the RTTI, the names of the slots and of the members are ours.
class AddressBook
{
public:
    // the unit of a structure and its id (the first part of an entry; the books that collect their entries get it with
    // Add)
    struct Location
    {
        s32 unitX;    // 0x0
        s32 unitZ;    // 0x4
        u8 structure; // 0x8 StructureId
    };

    // an address: the unit of a structure and its id
    struct Entry
    {
        // (inline) no structure
        void Clear()
        {
            unitX = 0;
            unitZ = 0;
            structure = STRUCTURE_EMPTY_SPACE;
            index = -1;
        }

        union
        {
            struct
            {
                s32 unitX;    // 0x0
                s32 unitZ;    // 0x4
                u8 structure; // 0x8 StructureId
            };
            Location location; // 0x0 (TourIslandBook::Add)
        };
        s32 index; // 0xC the number of the entry in the list it comes from (-1: none)
    };

    // the entries of a book, one by one (the current entry is a copy; names are ours)
    struct Iterator
    {
        Iterator(AddressBook* book); // 0x00314928 the first entry
        // (inline) the entry index (GetAddressBookEnd: the end)
        Iterator(AddressBook* book, u32 index);
        // (empty; armlink removed its calls: the iterators are passed by reference)
        ~Iterator() {}
        Iterator& operator++(); // 0x003149E4
        // the same entry: both have a book and the same index
        bool operator!=(const Iterator& other) const; // 0x00314990
        // (a copy in the shared area) both have a book and the same index
        bool operator==(const Iterator& other) const; // 0x0070E38C
        const Entry& operator*() const { return entry; }
        // (the users inline it; dAddressBook.cpp emits the out-of-line copy, which nothing calls)
        ADDRESS_BOOK_EMIT_COPY const Entry* operator->() const { return &entry; } // 0x003149C4

        u32 index;         // 0x00
        AddressBook* book; // 0x04
        Entry entry;       // 0x08 the current entry
    };

    // (inline: the constructors of the books only set their vptr)
    AddressBook() {}
    // (the destructors of all books are empty)
    virtual ~AddressBook() {}
    // the entries are collected when the stage is built / thrown away
    virtual void Build() = 0;
    virtual void Reset() = 0;
    virtual u32 GetNum() = 0;
    // the entry index (the empty entry or the first one when index is too large)
    virtual Entry Get(u32 index) = 0;
    // (TourIslandBook enters the location and returns the index of the entry) the default returns 0
    virtual s32 Add(const Location* location); // 0x001C0B40
    // (TourIslandBook, AutoCampBook and VillageSpBook clear their tables) the default does nothing
    virtual void Clear(); // 0x001C0B3C

    // the books (made by 0x0024418C)
    static AddressBook* s_pBooks[];
};
ASSERT_SIZE(AddressBook::Entry, 0x10);
ASSERT_SIZE(AddressBook::Iterator, 0x18);

// the books of the table 0x00AB8DF4 (names are ours, after the classes)
enum AddressBookId : u8
{
    ADDRESS_BOOK_VILLAGE = 0,
    ADDRESS_BOOK_EVENT = 1,
    ADDRESS_BOOK_DOWNTOWN = 2,
    ADDRESS_BOOK_LOBBY_ISLAND = 3,
    ADDRESS_BOOK_TOUR_ISLAND = 4,
    ADDRESS_BOOK_EXHIBITION_ENTRANCE = 5,
    ADDRESS_BOOK_EXHIBITION_NORTH = 6,
    ADDRESS_BOOK_EXHIBITION_EAST = 7,
    ADDRESS_BOOK_EXHIBITION_WEST = 8,
    ADDRESS_BOOK_EXHIBITION_OTHER_NORTH = 9,
    ADDRESS_BOOK_EXHIBITION_OTHER_EAST = 10,
    ADDRESS_BOOK_EXHIBITION_OTHER_WEST = 11,
    ADDRESS_BOOK_VILLAGE_SP = 12,
    ADDRESS_BOOK_AUTO_CAMP = 13,
    ADDRESS_BOOK_NUM = 14,
};
// the book id (the first book for an id out of range)
AddressBook* GetAddressBook(u32 id); // 0x00314890 (ModuleOutdoor imports it)
// the end of the entries of a book
AddressBook::Iterator GetAddressBookEnd(AddressBook* book); // 0x003148A8
// (called by the town evaluation Func2FAF88, Other/dHelpers2F.h) a value of a structure from the table s_Func3149CCValues
// (0 for no structure; small numbers -5..3 for some of the structures 0xB0..0xFF, summed into TownEvaluation::scoreB)
s8 Func3149CC(u8 structure); // 0x003149CC

// the entries of a book (names are ours): the entry with the structure / with the index
struct EntryOfStructure {
    explicit EntryOfStructure(u8 structure_) : structure(structure_) {}
    bool operator()(const AddressBook::Entry& entry) const { return structure == entry.structure; }

    u8 structure;
};
struct EntryOfIndex {
    explicit EntryOfIndex(s32 index_) : index(index_) {}
    bool operator()(const AddressBook::Entry& entry) const { return index == entry.index; }

    s32 index;
};
// (template functions; their instances lie in the template area) the first entry of [first, last) that the predicate
// accepts (last if none) / the first entry of the book that it accepts (the end of the book if none)
template <typename TPredicate>
DECOMP_NOINLINE AddressBook::Iterator FindEntryIf(AddressBook::Iterator first, AddressBook::Iterator last,
                                                  TPredicate predicate)
{
    for (; first != last; ++first) {
        if (predicate(*first)) {
            return first;
        }
    }
    return last;
}
template <typename TPredicate>
DECOMP_NOINLINE AddressBook::Iterator FindEntryIf(AddressBook* book, TPredicate predicate);

inline AddressBook::Iterator::Iterator(AddressBook* book, u32 index) : index(index), book(book), entry()
{
    if (book->GetNum() > this->index) {
        entry = book->Get(this->index);
    }
}
