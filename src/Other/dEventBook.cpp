#include "Other/dEventBook.h"

// 0x006E5374 (name is ours)
EventBook::EventBook()
{
    // (only the vptr is set)
}

// 0x006E5388
// 0x006E5384 (deleting dtor)
EventBook::~EventBook()
{
    // empty (in the original too)
}

// 0x006E536C
void EventBook::Build()
{
    // empty (in the original too: the entries are read from the save data)
}

// 0x006E5370
void EventBook::Reset()
{
    // empty (in the original too)
}
