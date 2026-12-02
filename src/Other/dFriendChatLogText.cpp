#include "Other/dFriendChatLogText.h"

// 0x002CDF44
FriendChatLogText::FriendChatLogText() : m_Name(9), m_Town(12), m_Message(33), m_Time(30)
{
}

// 0x002CDFC0 slot 0x00
// 0x002CDF88 (deleting dtor)
FriendChatLogText::~FriendChatLogText()
{
    // (only the members are destroyed)
}
