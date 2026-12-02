#pragma once

#include "decomp.h"
#include "script/dRenderGarden.h"

// The texts of a row of the best friends list (BsMenuBestFriendList): the name and the town of the friend. Class name
// from the RTTI, the member names are ours.
// RTTI 14FriendListText @ 0x008CBCD8
// vtable 0x008F037C (vptr 0x008F0384), offset_to_top 0, 2 entries
class FriendListText
{
public:
    FriendListText(); // 0x0026B8E4 (name after the RTTI)
    // 0x0026B910 slot 0x04 (deleting dtor)
    virtual ~FriendListText(); // 0x0026B938 slot 0x00

    script::RenderGarden m_Name;    // 0x004 T_name
    script::RenderGarden m_Town;    // 0x0C8 T_village
};
ASSERT_OFFSET(FriendListText, m_Town, 0xC8);
ASSERT_SIZE(FriendListText, 0x18C);
