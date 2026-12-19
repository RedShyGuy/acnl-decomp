#include "decomp.h"
#define ADDRESS_BOOK_EMIT_COPY DECOMP_EMIT_COPY
#include "Other/dAddressBook.h"

// 0x00AB8DF4
AddressBook* AddressBook::s_pBooks[ADDRESS_BOOK_NUM];

namespace {
// the value of each structure below STRUCTURE_EMPTY_SPACE (Func3149CC)
// 0x0088D530
const s8 s_Func3149CCValues[STRUCTURE_EMPTY_SPACE] = {
    -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 0, 0, 0, -5, 0, 0, 0, -2, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 2, 0, -1, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, -1, 0, 0, 0, 0,
    0, 0, 0, 0, -1, -1, -1, -1, 0, -3, -3, 0, 1, 1, 1, 0,
    -1, 0, 0, 0, 0, 0, 2, 2, 2, 3, -1, -1,
};
} // namespace

// (inline in the original; one copy is used by all books that keep the default)
// 0x001C0B40
s32 AddressBook::Add(const Location*)
{
    return 0;
}

// 0x001C0B3C
void AddressBook::Clear()
{
    // empty (in the original too)
}

// 0x00314890 (name is ours)
// 0x00242750 (copy)
AddressBook* GetAddressBook(u32 id)
{
    if (id < ADDRESS_BOOK_NUM) {
        return AddressBook::s_pBooks[id];
    }
    return AddressBook::s_pBooks[0];
}

// 0x003148A8 (name is ours)
AddressBook::Iterator GetAddressBookEnd(AddressBook* book)
{
    return AddressBook::Iterator(book, book->GetNum());
}

// 0x00314928 (name is ours)
AddressBook::Iterator::Iterator(AddressBook* book) : Iterator(book, 0)
{
}

// 0x00314990 (name is ours)
bool AddressBook::Iterator::operator!=(const Iterator& other) const
{
    return !(book != NULL && other.book != NULL && index == other.index);
}

// 0x0070E38C (name is ours)
bool AddressBook::Iterator::operator==(const Iterator& other) const
{
    return book != NULL && other.book != NULL && index == other.index;
}

template <typename TPredicate>
AddressBook::Iterator FindEntryIf(AddressBook* book, TPredicate predicate)
{
    AddressBook::Iterator it(book);
    AddressBook::Iterator end = GetAddressBookEnd(book);
    for (; it != end; ++it) {
        if (predicate(*it)) {
            return it;
        }
    }
    return end;
}

// 0x007C879C (name is ours)
template AddressBook::Iterator FindEntryIf<EntryOfIndex>(AddressBook*, EntryOfIndex);
// 0x007C8840 (name is ours)
template AddressBook::Iterator FindEntryIf<EntryOfStructure>(AddressBook::Iterator, AddressBook::Iterator, EntryOfStructure);

// 0x003149CC (name is ours)
s8 Func3149CC(u8 structure)
{
    if (structure < STRUCTURE_EMPTY_SPACE) {
        return s_Func3149CCValues[structure];
    }
    return 0;
}

// 0x003149E4 (name is ours)
AddressBook::Iterator& AddressBook::Iterator::operator++()
{
    if (book != NULL) {
        index++;
        if (book->GetNum() > index) {
            entry = book->Get(index);
        }
    }
    return *this;
}
