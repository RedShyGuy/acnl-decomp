#pragma once

#include "decomp.h"
#include "script/dRenderGarden.h"

namespace script {
class IWord;
} // namespace script

// A row of BsMenuBestFriendRegister: the name and the town of a player and an On/Off text. Class name from the RTTI, all
// other names are ours.
// RTTI 17VisitedPlayerData @ 0x008CC708
// vtable 0x008F3E4C (vptr 0x008F3E54), offset_to_top 0, 2 entries
class VisitedPlayerData
{
public:
    VisitedPlayerData(); // 0x002D5CA8 (name after the RTTI)
    // 0x002D5CE0 (deleting dtor)
    virtual ~VisitedPlayerData(); // 0x002D5D10 slot 0x00

    // the town (the width of the text box fits the word)
    void SetTown(const script::IWord* town); // 0x002D58C4
    // On (true) or Off
    void SetOnOff(bool isOn); // 0x002D5A38
    // the name (the width of the text box fits the word)
    void SetName(const script::IWord* name); // 0x002D5B34

    script::RenderGarden m_Name;    // 0x004
    script::RenderGarden m_Town;    // 0x0C8
    script::RenderGarden m_OnOff;   // 0x18C
};
ASSERT_OFFSET(VisitedPlayerData, m_Town, 0xC8);
ASSERT_OFFSET(VisitedPlayerData, m_OnOff, 0x18C);
ASSERT_SIZE(VisitedPlayerData, 0x250);
