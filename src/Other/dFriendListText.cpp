#include "Other/dFriendListText.h"

namespace {
// the most characters of the name and of the town
const u32 TEXT_LENGTH = 14;
} // namespace

// 0x0026B8E4 (name after the RTTI)
FriendListText::FriendListText() : m_Name(TEXT_LENGTH), m_Town(TEXT_LENGTH)
{
}

// 0x0026B938 slot 0x00
// 0x0026B910 (deleting dtor)
FriendListText::~FriendListText()
{
    // (only the members are destroyed)
}
