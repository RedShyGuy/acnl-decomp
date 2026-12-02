#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Other/dLayout.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw

// The number pad of the menus (Layout/common/nmbr_key.arc; the ATM, BsMenuNumberInput): the digits 0-9, C (clear) and B
// (back, only while there are digits); a value up to m_Max, or a number of digits up to m_DigitMax, and the digits are
// spoken (a PIN all with the same sound). Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 9TenkeyPad @ 0x008CD7F0
// vtable 0x008FA834 (vptr 0x008FA83C), offset_to_top 0, 3 entries
class TenkeyPad : public ::state::Mode<TenkeyPad>
{
public:
    static const s32 BUTTON_NUM = 12;
    static const s32 TEXT_NUM = 11;
    // the buttons after the digits 0-9
    static const s32 BUTTON_CLEAR = 10;
    static const s32 BUTTON_BACK = 11;
    // m_Mode: the sounds of the buttons
    enum Mode
    {
        MODE_DEFAULT = 0, // the sounds of the software keyboard
        MODE_ATM = 1,     // the sounds of the ATM
    };

    // (inline in the owners)
    TenkeyPad()
        : m_pBackPane(NULL), m_Mode(0), m_IsSecret(false), m_IsDigitMode(false), m_IsFirstInput(false), m_IsDisabled(false),
          m_Max(0), m_Value(0), m_DigitNum(0), m_DigitMax(0), m_Texts{2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}
    {
    }
    // 0x006F6ACC (deleting dtor)
    virtual ~TenkeyPad(); // 0x006F6B4C slot 0x00

    // the digits after the press of the buttons: 0 for C, one less for B (the press is being chosen)
    s8 GetNextDigitNum(); // 0x006F5EBC
    // a press of a button (index: BUTTON_*, a digit below 10)
    void OnPress(s32 index); // 0x006F5F2C
    // the digits are counted up to maxDigits (instead of a value up to m_Max)
    void SetDigitMode(s8 maxDigits); // 0x006F620C
    // no input any more
    void Disable(); // 0x006F6224
    void Draw(); // 0x006F6430
    // the layout, the texts of the buttons and the state machine
    bool Setup(); // 0x006F644C
    bool Finalize(); // 0x006F6674
    // the hand cursor follows the menus, the buttons and the state machine
    void Update(); // 0x006F6694
    bool ReadArchive(); // 0x006F67CC
    // the pad comes in (while it waits) / goes out (while it waits or chooses)
    void StartIn(); // 0x006F69D0
    void StartOut(); // 0x006F6A44
    // the pad is coming in or going out (copy in the common area)
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsBusy() const // 0x00771B84
    {
        return (GetState() == &TenkeyPad::State_Out) | (GetState() == &TenkeyPad::State_In);
    }

private:
    // the buttons B_nmBtn_nn with the animations nmbr_key_*
    void SetupButtons(); // 0x006F67F4

    // the states (names from the table)
    void State_Wait(); // 0x006F6204 待機 (waiting)
    void Trans_Wait(); // 0x006F6208 待機
    void State_In(); // 0x006F623C In
    void Trans_In(); // 0x006F62B0 In
    void State_Out(); // 0x006F630C Out
    void Trans_Out(); // 0x006F6374 Out
    void State_Select(); // 0x006F63F0 Select
    void Trans_Select(); // 0x006F642C Select

    static const Info s_StateInfos[4]; // 0x00891228

public:
    // the panes, groups and text boxes of the buttons and the texts of the digits
    static const char* s_ButtonNames[BUTTON_NUM]; // 0x0095D434
    static const char* s_TextNames[TEXT_NUM];     // 0x0095D464
    static const char* s_GroupNames[BUTTON_NUM];  // 0x0095D490
    static const char16* s_DigitTexts[TEXT_NUM];  // 0x0095D4C0

    ssys::ma::lyt::ArcResAccReader m_Reader;      // 0x024 Layout/common/nmbr_key.arc
    ::Layout m_Layout;                            // 0x26C nmbr_key
    ssys::ma::lyt::Animation m_InAnim;            // 0x3B8 nmbr_key_in
    ssys::ma::lyt::Animation m_OutAnim;           // 0x3E0 nmbr_key_out
    nw::lyt::Pane* m_pBackPane;                   // 0x408 N_nmBtn_B
    u8 m_Mode;                                    // 0x40C Mode
    bool m_IsSecret;                              // 0x40D the digits all speak the same sound (158; the PIN)
    bool m_IsDigitMode;                           // 0x40E see SetDigitMode
    bool m_IsFirstInput;                          // 0x40F the next digit replaces the value
    bool m_IsDisabled;                            // 0x410
    u8 _padding411[7];                            // 0x411
    u64 m_Max;                                    // 0x418
    u64 m_Value;                                  // 0x420
    s8 m_DigitNum;                                // 0x428
    s8 m_DigitMax;                                // 0x429
    u8 _padding42A[2];                            // 0x42A
    script::RenderGarden m_Texts[BUTTON_NUM];     // 0x42C T_btn_nn
    ButtonActionControl m_Control;                // 0xD5C
    ButtonActionNode m_Buttons[BUTTON_NUM];       // 0xE40
};
ASSERT_OFFSET(TenkeyPad, m_Reader, 0x24);
ASSERT_OFFSET(TenkeyPad, m_Layout, 0x26C);
ASSERT_OFFSET(TenkeyPad, m_pBackPane, 0x408);
ASSERT_OFFSET(TenkeyPad, m_Max, 0x418);
ASSERT_OFFSET(TenkeyPad, m_DigitNum, 0x428);
ASSERT_OFFSET(TenkeyPad, m_Texts, 0x42C);
ASSERT_OFFSET(TenkeyPad, m_Control, 0xD5C);
ASSERT_OFFSET(TenkeyPad, m_Buttons, 0xE40);
ASSERT_SIZE(TenkeyPad, 0x18C0);
