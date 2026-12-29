#pragma once

#include "decomp.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dComTitle.h"
#include "Other/dMenuBase.h"
#include "Other/dTenkeyPad.h"
#include "Sound/dSoundLabel.h"
#include "state/dMode.h"

// The number input of the menus with the number pad (TenkeyPad) and the title window (ComTitle); the kind is the argument
// of the menu (ComTitle::Kind): a quantity, a price, an amount of bells, a PIN of four digits or a dream address of twelve
// digits (OK only with all digits). The result is BsMenuMgr::s_Result (the button), the value goes into
// BsMenuMgr::s_InputNumber / s_InputAddress or BsMenuMgr::SetDigits. Class name from the RTTI, the state names from the
// table, all other names are ours.
// RTTI 17BsMenuNumberInput @ (see the vtable)
// vtable 0x008F3570 (vptr 0x008F3578), offset_to_top 0, 25 entries
// vtable 0x008F35DC (vptr 0x008F35E4), offset_to_top -40, 3 entries
class BsMenuNumberInput : public ::MenuBase, public ::state::Mode<BsMenuNumberInput>
{
public:
    // (inline in the factory 0x007F09CC)
    BsMenuNumberInput() : m_IsOkDisabled(1), m_SeOk(static_cast<SeID>(0)), m_Result(0) {}
    // 0x002C952C (deleting dtor)
    // 0x002C952C (deleting dtor)
    // 0x00777798 (thunk)
    // 0x00777784 (deleting thunk)
    virtual ~BsMenuNumberInput() // 0x002C953C slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x002C8F88 slot 0x0C
    oml::framework::Result Finalize(); // 0x002C931C slot 0x18
    oml::framework::Result Calc(); // 0x002C9104 slot 0x24
    oml::framework::Result Draw(); // 0x002C8F58 slot 0x30

    // the menu is open (read by other menus)
    static u8 s_IsOpen; // 0x00951008

private:
    // the title, the largest value and the digits of the kind
    void SetupKind(); // 0x002C9380

    // the states (names from the table)
    void State_WindowIn(); // 0x002C8D24 window In
    // (in the file of ComTitle: falls into ComTitle::StartIn)
    void Trans_WindowIn(); // 0x006A47B8 window In
    void State_WindowOut(); // 0x002C8DD4 window Out
    // (in the file of ComTitle: falls into ComTitle::StartOut)
    void Trans_WindowOut(); // 0x006A4B80 window Out
    void State_ButtonIn(); // 0x002C8CF0 button In
    void Trans_ButtonIn(); // 0x002C8D68 button In
    void State_ButtonOut(); // 0x002C8DA0 button Out
    void Trans_ButtonOut(); // 0x002C8E24 button Out
    void State_Wait(); // 0x002C8E30 Wait
    void Trans_Wait(); // 0x002C8F54 Wait
    void State_Idle(); // 0x002C8CE8 待機 (waiting)
    void Trans_Idle(); // 0x002C8CEC 待機

    static const Info s_StateInfos[6]; // 0x0085356C

public:
    TenkeyPad m_Tenkey;        // 0x0050
    ComTitle m_Title;          // 0x1910
    ComButton2Lyt m_Button;    // 0x2260 quit / OK
    s8 m_IsOkDisabled;         // 0x3140 OK is disabled (not all digits yet)
    u8 _padding3141[3];        // 0x3141
    SeID m_SeOk;               // 0x3144 the sound of OK
    u8 m_Result;               // 0x3148 the decided button
};
ASSERT_OFFSET(BsMenuNumberInput, m_Tenkey, 0x50);
ASSERT_OFFSET(BsMenuNumberInput, m_Title, 0x1910);
ASSERT_OFFSET(BsMenuNumberInput, m_Button, 0x2260);
ASSERT_OFFSET(BsMenuNumberInput, m_IsOkDisabled, 0x3140);
ASSERT_OFFSET(BsMenuNumberInput, m_Result, 0x3148);
ASSERT_SIZE(BsMenuNumberInput, 0x3150);
