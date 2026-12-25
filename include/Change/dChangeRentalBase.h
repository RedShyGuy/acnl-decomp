#pragma once

#include "decomp.h"
#include "Other/dControl1Button.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The base of the windows that exchange things with a storage (Layout/Change/change.arc: the layout m_pLayoutName of the
// derived class with in/out animations and one common button, SYS_2D_UI_BUTTON_CLOSE). Class name from the RTTI, the state names
// from the table, all other names are ours.
// RTTI 16ChangeRentalBase @ 0x008CC2E4
// vtable 0x008F2978 (vptr 0x008F2980), offset_to_top 0, 7 entries
class ChangeRentalBase : public ::state::Mode<ChangeRentalBase>
{
public:
    ChangeRentalBase(); // 0x002B7F04 (name after the RTTI)
    // (pure in the vtable, 0x0011C12F __cxa_pure_virtual; the body is called by the derived destructors)
    virtual ~ChangeRentalBase() = 0; // 0x002B7FB4 slot 0x00
    virtual void Finalize(); // 0x002B7BA0 slot 0x0C
    virtual void Update(); // 0x002B7E48 slot 0x10
    // whether nothing is going on (inline: the copy lies with the other inline copies)
    virtual bool IsIdle() const { return IsState(&ChangeRentalBase::State_Idle); } // 0x0071DC60 slot 0x14
    // builds the layout and the button over several frames (true when done)
    virtual bool Initialize(); // 0x002B7BC8 slot 0x18

    // the layout is animated and registered
    void Draw(); // 0x002B7B64
    // the window comes in / goes out
    void StartIn(); // 0x002B7B88
    void StartOut(); // 0x002B7EDC
    // whether the archive is read
    bool ReadArchive(); // 0x002B7EF4

    // the states (names from the table)
    void State_In(); // 0x002B7A38 入場
    void Trans_In(); // 0x002B7A94 入場
    void State_Out(); // 0x002B7AD0 退場
    void Trans_Out(); // 0x002B7B20 退場
    void State_Idle(); // 0x002B7B5C 何もしない
    void Trans_Idle(); // 0x002B7B60 何もしない

    static const Info s_StateInfos[3]; // 0x0087B17C

    const char* m_pLayoutName;                 // 0x024 set by the derived classes
    ssys::ma::lyt::ArcResAccReader m_Reader;   // 0x028 change.arc
    ::Layout m_Layout;                         // 0x270
    ssys::ma::lyt::Animation m_InAnim;         // 0x3BC <name>_in
    ssys::ma::lyt::Animation m_OutAnim;        // 0x3E4 <name>_out
    Control1Button m_Button;                   // 0x40C
    s32 m_InitStep;                            // 0xA3C
};
ASSERT_OFFSET(ChangeRentalBase, m_pLayoutName, 0x24);
ASSERT_OFFSET(ChangeRentalBase, m_Layout, 0x270);
ASSERT_OFFSET(ChangeRentalBase, m_Button, 0x40C);
ASSERT_SIZE(ChangeRentalBase, 0xA40);
