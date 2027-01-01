#pragma once

#include "decomp.h"
#include "Button/dButtonActionControlChoice.h"
#include "Button/dButtonActionNode.h"
#include "nn/math/math_Vector2.h"
#include "nw/lyt/lyt_Types.h"
#include "Other/dControl1Button.h"
#include "Other/dLayout.h"
#include "Other/dPaneVisible.h"
#include "ssys/ma/dLoadSplit.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace font {
class Font;
} // namespace font
namespace lyt {
class TextBox;
class Pane;
} // namespace lyt
} // namespace nw

// The window of the choices of the talk (member of script::ChoiceStandardWin): up to six rows with buttons and a cursor,
// or (only KIND_NORMAL) a slider between two texts with a decide button. Class name from the RTTI, the names of the
// states in the comments from the table, all other names are ours.
// RTTI 12SelectWindow @ 0x008CB800
// vtable 0x008EE808 (vptr 0x008EE810), offset_to_top 0, 3 entries
class SelectWindow : public ::state::Mode<SelectWindow>
{
public:
    static const s32 CHOICE_NUM = 6;
    // the texts of the two ends of the slider
    static const s32 SLIDER_TEXT_TOP = 0;
    static const s32 SLIDER_TEXT_BOTTOM = 3;

    // the layout (m_Kind)
    enum Kind
    {
        KIND_NORMAL,    // slct_win, from the resident archive
        KIND_COMMON,    // cmn_slct_win, from an archive of its own
        KIND_NUM,
    };

    // the text boxes of a choice (text and ruby), a pane that gets the width of the text, the sound of its button
    struct ChoiceText
    {
        nw::lyt::TextBox* pText;   // 0x0 T_meg_NN
        nw::lyt::TextBox* pRuby;   // 0x4 RT_meg_NN
        nw::lyt::Pane* pPane;      // 0x8 P_undrLine_NN
        u32 sound;                 // 0xC SeID
    };
    // the second text boxes of a choice (the shadow)
    struct ChoiceText2
    {
        nw::lyt::TextBox* pText;   // 0x0 S_meg_NN
        nw::lyt::TextBox* pRuby;   // 0x4 RS_meg_NN
        nw::lyt::Pane* pPane;      // 0x8 (always NULL)
        u32 _unknown0xC;
    };

    SelectWindow(); // 0x0020A254
    // 0x0020A3A8 slot 0x04 (deleting dtor)
    virtual ~SelectWindow() {} // 0x0020A454 slot 0x00
    virtual const char* GetName(Func func) const; // 0x0082AD88 slot 0x08

    // loads the archive of KIND_NORMAL (true: loaded)
    static bool LoadArchive(); // 0x00209D2C
    // the window is prepared (true when its layout is ready) with the fonts of the messages
    bool Setup(u32 kind); // 0x00209914
    void Update(); // 0x00209C80
    // the window is released
    bool Release(); // 0x00209C48
    // the layout of the window is drawn (registered with the layout manager)
    void Draw(); // 0x002098F8
    // the window opens with the slider (the button that cancels; -1: none)
    void Open(s32 cancel); // 0x00208E64
    // the window opens with the choices (the choice that cancels; -1: none)
    void OpenWithCancel(s32 cancel); // 0x0020A18C
    // the window closes
    void Close(); // 0x002082FC

    // (the states with what is called when they begin; the names in the comments are the names of the table)
    void State_Wait(); // 0x0020899C 待機
    void Enter_Wait(); // 0x002089A0
    // the open animation plays (then State_Choose follows)
    void State_Open(); // 0x002089A4 選択肢ウインドウＩＮ
    void Enter_Open(); // 0x00208A20
    // the window closes
    void State_Close(); // 0x00208CD0 選択肢ウインドウＯＵＴ
    void Enter_Close(); // 0x00208DD0
    // a button can be chosen
    void State_Choose(); // 0x00208B24 選択待ち
    void Enter_Choose(); // 0x00208D88
    // a choice was made (an empty state, named State_Select so far)
    void State_Select(); // 0x00209464 選択終了
    void Enter_Select(); // 0x00209468
    // the open animation of the window with the slider plays (then State_Slider follows)
    void State_OpenSlider(); // 0x002094A4 analog選択肢ウインドウＩＮ
    void Enter_OpenSlider(); // 0x00209520
    // the slider can be moved
    void State_Slider(); // 0x002095D8 選択待ち
    void Enter_Slider(); // 0x002098EC

    // whether a choice was made
    bool IsClosed(); // 0x007131DC
    // whether the open or close animation plays
    bool IsBusy(); // 0x0071322C
    // (inline) whether the ok animation of the chosen button is done
    bool IsSelectDone() const { return m_Control.IsSelectOkDone(); }

private:
    // the layout of kind with the two fonts of the texts
    bool SetupLayout(u32 kind, const char* fontName, const nw::font::Font* font, const char* fontName2,
                     const nw::font::Font* font2); // 0x002099BC
    // the buttons and panes of the layout
    void SetupPanes(); // 0x00209D88
    // the visible choices, the sizes of the window and its rows
    void UpdateChoices(); // 0x00208314
    // the same for the window with the slider
    void UpdateSlider(); // 0x00208F44
    // the scale of the pattern of the window
    void UpdatePattern(const nw::lyt::Size& windowSize, const nw::lyt::Size& patternSize); // 0x00208EC4
    // the slider moves by offset (with a sound at each of its marks)
    void MoveSlider(f32 offset); // 0x00208870

    // (inline) the cursor pane on a row
    void MoveCursor(s32 row)
    {
        const nn::math::VEC3 translate = m_Layout.FindPane(s_Rows[row])->m_Translate;
        m_pCursorPane->SetTranslate(translate);
    }
    // (inline) the cursor pane is shown and the cross pad repeats, or not
    void SetCursorVisible(bool visible, u8 repeatDelay, u8 repeatPulse);
    // (inline) the look of the touched slider
    void SetSliderTouched(bool touched);

public:
    // the names of the animation group and the root pane of the window per kind, the layout files and their animations
    static const char* const s_WindowGroups[KIND_NUM]; // 0x008887B4
    static const char* const s_LayoutNames[KIND_NUM]; // 0x008887BC
    static const char* const s_SelectAnims[KIND_NUM]; // 0x008887C4
    static const char* const s_TouchAnims[KIND_NUM]; // 0x008887CC
    static const char* const s_SelectOkAnims[KIND_NUM]; // 0x008887D4
    static const char* const s_TouchOkAnims[KIND_NUM]; // 0x008887DC
    static const char* const s_Windows[KIND_NUM]; // 0x008887E4
    // the rows: the buttons, the texts, their shadows and underlines and the groups of the buttons
    static const char* const s_Buttons[KIND_NUM][CHOICE_NUM]; // 0x008887F4
    static const char* const s_Texts[KIND_NUM][CHOICE_NUM]; // 0x00888824
    static const char* const s_Rubies[KIND_NUM][CHOICE_NUM]; // 0x00888854
    static const char* const s_Shadows[KIND_NUM][CHOICE_NUM]; // 0x00888884
    static const char* const s_ShadowRubies[KIND_NUM][CHOICE_NUM]; // 0x008888B4
    static const char* const s_Lines[KIND_NUM][CHOICE_NUM]; // 0x008888E4
    static const char* const s_Groups[KIND_NUM][CHOICE_NUM]; // 0x00888914
    static const char* const s_Rows[CHOICE_NUM]; // 0x00888944
    // the in and the out animation of the window
    static const char* const s_InOutAnims[KIND_NUM][2]; // 0x0088895C
    static const Info s_StateInfos[7]; // 0x0088896C

    // the row the cursor is on (the selected button)
    static s32 s_Cursor; // 0x00958334
    // slct_win.arc
    static ssys::ma::LoadSplit s_Archive; // 0x00ABF0B8

    ::Layout m_Layout;                              // 0x024 slct_win.bclyt / cmn_slct_win.bclyt
    ssys::ma::lyt::ArcResAccReader m_Reader;        // 0x170
    ssys::ma::lyt::Animation m_InAnim;              // 0x3B8 slct_win_in
    ssys::ma::lyt::Animation m_OutAnim;             // 0x3E0 slct_win_out
    ssys::ma::lyt::Animation m_TouchAnim;           // 0x408 slct_win_touch (the slider)
    nw::lyt::Pane* m_pCursorPane;                   // 0x430 N_slct_00
    nw::lyt::Pane* m_pSlider;                       // 0x434 P_anlg_crsl_00
    nw::lyt::Pane* m_pSliderTouch;                  // 0x438 B_anlg_crsl_00
    ChoiceText m_Texts[CHOICE_NUM];                 // 0x43C
    ChoiceText2 m_Texts2[CHOICE_NUM];               // 0x49C
    s32 m_Kind;                                     // 0x4FC Kind
    s32 m_Num;                                      // 0x500 the choices with a text
    s32 m_Cursor;                                   // 0x504 the chosen one (negative: none)
    s32 m_CurrentRow;                               // 0x508 the row of the cursor pane
    s32 m_Unknown0x50C;                             // 0x50C (only set to -1)
    s32 m_CancelIndex;                              // 0x510
    bool m_IsCanceled;                              // 0x514
    nw::lyt::Size m_WindowSize;                     // 0x518 W_slct_00 in the layout file
    nw::lyt::Size m_PatternSize;                    // 0x520 P_pattern_00 in the layout file
    nn::math::VEC2 m_TouchPosition;                 // 0x528 the last position of the touch that moves the slider
    bool m_IsSlider;                                // 0x530 open with the slider
    f32 m_SliderValue;                              // 0x534 the position of the fixed choices (0..1)
    ButtonActionControlChoice m_Control;            // 0x538 the buttons of the choices
    ButtonActionNode m_Nodes[CHOICE_NUM];           // 0x620 B_cntnts_NN
    Control1Button m_Button;                        // 0xB60 the decide button of the slider
    bool m_IsSliderTouched;                         // 0x1190
    bool m_IsSetup;                                 // 0x1191
    u8 m_IsNoCancelSound;                           // 0x1192 the sounds of the ATM menu
    u8 m_IsTextChanged;                             // 0x1193 the texts are set again
    s32 m_RequestCursor;                            // 0x1194 the choice the net play makes (-1: none)
};
ASSERT_OFFSET(SelectWindow, m_Layout, 0x24);
ASSERT_OFFSET(SelectWindow, m_Texts, 0x43C);
ASSERT_OFFSET(SelectWindow, m_Cursor, 0x504);
ASSERT_OFFSET(SelectWindow, m_Control, 0x538);
ASSERT_OFFSET(SelectWindow, m_Nodes, 0x620);
ASSERT_OFFSET(SelectWindow, m_Button, 0xB60);
ASSERT_OFFSET(SelectWindow, m_IsSliderTouched, 0x1190);
ASSERT_OFFSET(SelectWindow, m_RequestCursor, 0x1194);
ASSERT_SIZE(SelectWindow, 0x1198);
