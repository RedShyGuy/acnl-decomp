#pragma once

#include "decomp.h"
#include "Other/dControl1Button.h"
#include "Other/dMenuBase.h"
#include "Other/dSantaBagWindow.h"

// The menu that only shows the bag of presents (SantaBagWindow in KIND_VIEW) with one button to close it. Class name from
// the RTTI, all other names are ours.
// RTTI 18BsMenuSantaBagView @ 0x008CC7E8
// vtable 0x008F4550 (vptr 0x008F4558), offset_to_top 0, 25 entries
class BsMenuSantaBagView : public ::MenuBase
{
public:
    // the steps of the menu (m_Step, index into s_Steps)
    enum Step : u8
    {
        STEP_IN = 0,    // the window and the button come in
        STEP_MAIN = 1,  // the bag is shown
        STEP_OUT = 2,   // the window and the button go out
        STEP_DONE = 3,  // the menu has stopped itself
        STEP_NONE = 4,  // not initialized yet
    };

    // (inline in the factory 0x007F13A4)
    BsMenuSantaBagView() : m_Step(STEP_NONE) {}
    // 0x002DE898 (deleting dtor)
    virtual ~BsMenuSantaBagView(); // 0x002DE9A0 slot 0x00
    oml::framework::Result Initialize() override; // 0x002DE5B4 slot 0x0C
    oml::framework::Result Finalize() override; // 0x002DE854 slot 0x18
    oml::framework::Result Calc() override; // 0x002DE794 slot 0x24
    oml::framework::Result Draw() override; // 0x002DE5A0 slot 0x30

    // the menu is open
    static bool IsOpen(); // 0x002DE888

    // the button was pressed: the window and the button go out
    void Close(); // 0x002DE26C
    // the steps
    void Step_In(); // 0x002DE3B0
    void Step_Main(); // 0x002DE59C
    void Step_Out(); // 0x002DE528
    void Step_Done(); // 0x002DE598

    typedef void (BsMenuSantaBagView::*StepFunc)();
    static StepFunc s_Steps[4]; // 0x00951040
    static bool s_IsOpen; // 0x0095103C

    u8 m_Step;                                    // 0x0028 Step
    u8 _padding29[3];                             // 0x0029
    SantaBagWindow m_Window;                      // 0x002C
    Control1Button m_Button;                      // 0x2CD4 close
};
ASSERT_OFFSET(BsMenuSantaBagView, m_Step, 0x28);
ASSERT_OFFSET(BsMenuSantaBagView, m_Window, 0x2C);
ASSERT_OFFSET(BsMenuSantaBagView, m_Button, 0x2CD4);
ASSERT_SIZE(BsMenuSantaBagView, 0x3304);
