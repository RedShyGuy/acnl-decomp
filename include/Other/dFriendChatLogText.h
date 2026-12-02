#pragma once

#include "decomp.h"
#include "script/dRenderGarden.h"

// A row of the log of the best friends (BsMenuFriendChatLog): the name, the town, the text and the time. Class name from
// the RTTI, all other names are ours.
// RTTI 17FriendChatLogText @ 0x008CC654
// vtable 0x008F3A98 (vptr 0x008F3AA0), offset_to_top 0, 2 entries
class FriendChatLogText
{
public:
    FriendChatLogText(); // 0x002CDF44 (name after the RTTI)
    // 0x002CDF88 (deleting dtor)
    virtual ~FriendChatLogText(); // 0x002CDFC0 slot 0x00

    script::RenderGarden m_Name;    // 0x004 T_name_nn
    script::RenderGarden m_Town;    // 0x0C8 T_village_nn
    script::RenderGarden m_Message; // 0x18C T_msg_nn
    script::RenderGarden m_Time;    // 0x250 T_stamp_nn
};
ASSERT_OFFSET(FriendChatLogText, m_Town, 0xC8);
ASSERT_OFFSET(FriendChatLogText, m_Time, 0x250);
ASSERT_SIZE(FriendChatLogText, 0x314);
