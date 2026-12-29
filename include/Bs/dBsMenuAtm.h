#pragma once

#include "decomp.h"
#include "Other/dAtmWindow.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dMenuBase.h"
#include "Other/dTenkeyPad.h"
#include "state/dMode.h"

// The ATM menu: the window of the kind (AtmWindow::Kind, the argument of the menu), the number pad and quit / OK; OK makes
// the transaction (AtmWindow::Apply). The result is BsMenuMgr::s_Result. Class name from the RTTI, the state names from
// the table, all other names are ours.
// RTTI 9BsMenuAtm @ 0x008CD6C8
// vtable 0x008FA2F4 (vptr 0x008FA2FC), offset_to_top 0, 25 entries
// vtable 0x008FA360 (vptr 0x008FA368), offset_to_top -40, 3 entries
class BsMenuAtm : public ::MenuBase, public ::state::Mode<BsMenuAtm>
{
public:
    // (inline in the factory 0x007F37D4)
    BsMenuAtm() {}
    // 0x006D1E10 (deleting dtor)
    // 0x006D1E10 (deleting dtor)
    // 0x00778048 (thunk)
    // 0x00778034 (deleting thunk)
    virtual ~BsMenuAtm() // 0x006D1E20 slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x006D1B18 slot 0x0C
    oml::framework::Result Finalize(); // 0x006D1DD0 slot 0x18
    oml::framework::Result Calc(); // 0x006D1CE4 slot 0x24
    oml::framework::Result Draw(); // 0x006D1AE8 slot 0x30

private:
    // the states (names from the table)
    void State_WindowIn(); // 0x006D1968 window In
    // (in the file of TenkeyPad: falls into TenkeyPad::StartIn)
    void Trans_WindowIn(); // 0x006F69B0 window In
    void State_WindowOut(); // 0x006D19EC window Out
    // (in the file of TenkeyPad: falls into TenkeyPad::StartOut)
    void Trans_WindowOut(); // 0x006F6A24 window Out
    void State_ButtonIn(); // 0x006D1934 button In
    void Trans_ButtonIn(); // 0x006D19AC button In
    void State_ButtonOut(); // 0x006D19B8 button Out
    void Trans_ButtonOut(); // 0x006D1A3C button Out
    void State_Wait(); // 0x006D1A48 Wait
    void Trans_Wait(); // 0x006D1AE4 Wait
    void State_Idle(); // 0x006D192C 待機 (waiting)
    void Trans_Idle(); // 0x006D1930 待機

    static const Info s_StateInfos[6]; // 0x008485D0

public:
    AtmWindow m_Window;      // 0x004C
    TenkeyPad m_Tenkey;      // 0x0B78
    ComButton2Lyt m_Button;  // 0x2438 quit / OK
};
ASSERT_OFFSET(BsMenuAtm, m_Window, 0x4C);
ASSERT_OFFSET(BsMenuAtm, m_Tenkey, 0xB78);
ASSERT_OFFSET(BsMenuAtm, m_Button, 0x2438);
ASSERT_SIZE(BsMenuAtm, 0x3318);
