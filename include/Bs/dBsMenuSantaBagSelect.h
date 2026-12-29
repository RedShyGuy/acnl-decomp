#pragma once

#include "decomp.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dComTitle.h"
#include "Other/dMenuBase.h"
#include "Other/dSantaBagWindow.h"
#include "state/dMode.h"

// The menu in which an item of the bag of presents is chosen (SantaBagWindow in KIND_TITLE under a ComTitle, buttons Quit
// and Confirm; Confirm is disabled while no item is chosen). The pressed button is written to BsMenuMgr::s_Result, the item
// to BsMenuMgr::s_SantaBagIndex. Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 20BsMenuSantaBagSelect @ 0x008CCB14
// vtable 0x008F5678 (vptr 0x008F5680), offset_to_top 0, 25 entries
// vtable 0x008F56E4 (vptr 0x008F56EC), offset_to_top -40, 3 entries
class BsMenuSantaBagSelect : public ::MenuBase, public ::state::Mode<BsMenuSantaBagSelect>
{
public:
    // (inline in the factory 0x007F1EAC)
    BsMenuSantaBagSelect() : m_IsConfirmDisabled(false) {}
    // 0x0031C7E0 (deleting dtor)
    // 0x0031C7E0 (deleting dtor)
    // 0x00777A84 (deleting thunk)
    // 0x00777A98 (thunk)
    virtual ~BsMenuSantaBagSelect() // 0x0031C7F0 slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x0031C56C slot 0x0C
    oml::framework::Result Finalize(); // 0x0031C7B4 slot 0x18
    oml::framework::Result Calc(); // 0x0031C714 slot 0x24
    oml::framework::Result Draw(); // 0x0031C4B4 slot 0x30

    // the states (names from the table)
    void State_In(); // 0x0031BFC0 In
    void Trans_In(); // 0x0031C02C In
    void State_Neutral(); // 0x0031BC48 Neutral
    void Trans_Neutral(); // 0x0031BD18 Neutral
    void State_Out(); // 0x0031C150 Out
    void Trans_Out(); // 0x0031C1DC Out
    void State_CommonButtonIn(); // 0x0031C41C CommonButtonIn
    void Trans_CommonButtonIn(); // 0x0031C45C CommonButtonIn
    void State_CommonButtonOut(); // 0x0031C468 CommonButtonOut
    void Trans_CommonButtonOut(); // 0x0031C4A8 CommonButtonOut
    void State_Idle(); // 0x0031BC40 Idle
    void Trans_Idle(); // 0x0031BC44 Idle

    static const Info s_StateInfos[6]; // 0x00853FA0

    ComTitle m_Title;                             // 0x0050
    SantaBagWindow m_Window;                      // 0x09A0
    ComButton2Lyt m_Buttons;                      // 0x3648 quit / confirm
    s8 m_IsConfirmDisabled;                       // 0x4528 no item is chosen
};
ASSERT_OFFSET(BsMenuSantaBagSelect, m_Title, 0x50);
ASSERT_OFFSET(BsMenuSantaBagSelect, m_Window, 0x9A0);
ASSERT_OFFSET(BsMenuSantaBagSelect, m_Buttons, 0x3648);
ASSERT_OFFSET(BsMenuSantaBagSelect, m_IsConfirmDisabled, 0x4528);
ASSERT_SIZE(BsMenuSantaBagSelect, 0x4530);
