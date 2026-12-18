#include "Other/dLobbyIslandBook.h"

// 0x0029BE60 (name is ours)
LobbyIslandBook::LobbyIslandBook()
{
    // (only the vptr is set)
}

// 0x0029BE74
// 0x0029BE70 (deleting dtor)
LobbyIslandBook::~LobbyIslandBook()
{
    // empty (in the original too)
}

// 0x0029BE58
void LobbyIslandBook::Build()
{
    // empty (in the original too: the entries are read from the island map)
}

// 0x0029BE5C
void LobbyIslandBook::Reset()
{
    // empty (in the original too)
}
