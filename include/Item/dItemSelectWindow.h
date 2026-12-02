#pragma once

#include "decomp.h"
#include "Button/dButtonActionControlChoice.h"
#include "Button/dButtonActionNode.h"
#include "nn/math/math_Vector3.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dLayout.h"
#include "Other/dPaneVisible.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class TextBox;
} // namespace lyt
} // namespace nw

// The window of the choices of the talk as a list with a title (itm_slct_win.bclyt; member of script::ChoiceStandardItem):
// up to six rows with buttons, a cursor, the name window of the item above or below the pane it belongs to. Class name
// from the RTTI, the state names from the table, all other names are ours.
// RTTI 16ItemSelectWindow @ 0x008CC338
// vtable 0x008F2A74 (vptr 0x008F2A7C), offset_to_top 0, 3 entries
class ItemSelectWindow : public ::state::Mode<ItemSelectWindow>
{
public:
    static const s32 CHOICE_NUM = 6;

    // the text box of a choice, its underline (gets the width of the text), the ok sound of its button
    struct ChoiceText
    {
        nw::lyt::TextBox* pText;  // 0x0 T_slct_cntnt_NN
        nw::lyt::Pane* pPane;     // 0x4 P_undrLine_NN
        u32 sound;                // 0x8 SeID
    };

    ItemSelectWindow(); // 0x002BB0CC
    virtual ~ItemSelectWindow(); // 0x002BB248 slot 0x00
    // 0x002BB1D8 slot 0x04 (deleting dtor)
    virtual const char* GetName(Func func) const; // 0x0082BD00 slot 0x08

    // reads Layout/ItemWin/itm_slct_win.arc (true: read)
    bool ReadArchive(); // 0x002BAD54
    // the layout is built from reader (NULL: the own archive); true
    bool Setup(ssys::ma::lyt::ArcResAccReader* reader); // 0x002BA9BC
    void Update(); // 0x002BACB8
    bool Finalize(); // 0x002BAC6C
    // the name pane N_itm_nm_00 / the window N_slct_win are shown
    DECOMP_EMIT_COPY DECOMP_NOINLINE void SetNameVisible(bool visible) // 0x002BA070
    {
        m_IsNameVisible = visible;
        SetFlagVisible(m_Layout.FindPane("N_itm_nm_00"), m_IsNameVisible);
    }
    void SetWindowVisible(bool visible)
    {
        m_IsWindowVisible = visible;
        SetFlagVisible(m_Layout.FindPane("N_slct_win"), m_IsWindowVisible);
    }
    // the layout is drawn on the bottom screen
    void Draw(); // 0x002BA9A0
    // the window opens (the cancel choice; only while it waits)
    void Open(s32 cancel); // 0x002BB054
    // the window closes
    void RequestClose(); // 0x002BB0B4

    // (inline, copies in the shared area) the window is closed / goes in or out / waits
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsClosed() const { return GetState() == &ItemSelectWindow::State_End; } // 0x0071DD70
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsBusy() const // 0x0071DDC0
    {
        return (GetState() == &ItemSelectWindow::State_SelectOut) | (GetState() == &ItemSelectWindow::State_SelectIn);
    }
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsWaiting() const { return GetState() == &ItemSelectWindow::State_Wait; } // 0x0071DE5C

private:
    // the rows of the choices, the sizes of the window and the name window
    void UpdateChoices(); // 0x002B9B2C
    // the window and the name window at the attach position, inside the screen
    void UpdatePosition(); // 0x002B9E28
    // the cursor pane on a row
    void MoveCursor(s32 row); // 0x002BA34C
    // the vertical base position of pane (0 top, 1 center, 2 bottom) and its children moved by offset
    void SetBasePositionV(nw::lyt::Pane* pane, u32 vertical, f32 offset); // 0x002BA910
    // the buttons and panes of the layout
    void SetupButtons(); // 0x002BAD98

    // the states (names from the table)
    void State_Wait(); // 0x002BA068 待機
    void Trans_Wait(); // 0x002BA06C 待機
    void State_SelectIn(); // 0x002BA0A8 Select In
    void Trans_SelectIn(); // 0x002BA17C Select In
    void State_End(); // 0x002BA3A8 選択終了
    void State_SelectOut(); // 0x002BA3AC Select Out
    void Trans_End(); // 0x002BA650 選択終了
    void Trans_SelectOut(); // 0x002BA670 Select Out
    void State_Select(); // 0x002BA714 選択待ち
    void Trans_Select(); // 0x002BA8E0 選択待ち

    static const Info s_StateInfos[5]; // 0x0087A44C

public:
    // the rows, their texts and underlines, the groups of the buttons
    static const char* s_Buttons[CHOICE_NUM]; // 0x009542D8
    static const char* s_Texts[CHOICE_NUM]; // 0x009542F0
    static const char* s_Rows[CHOICE_NUM]; // 0x00954308
    static const char* s_Lines[CHOICE_NUM]; // 0x00954320
    static const char* s_Groups[CHOICE_NUM]; // 0x00954338
    // the row the cursor is on (the selected button)
    static s32 s_Cursor; // 0x009542D4

    ssys::ma::lyt::ArcResAccReader m_Reader;     // 0x024 itm_slct_win.arc
    ssys::ma::lyt::ArcResAccReader* m_pReader;   // 0x26C
    ::Layout m_Layout;                           // 0x270 itm_slct_win.bclyt
    ChoiceText m_Texts[CHOICE_NUM];              // 0x3BC
    nw::lyt::TextBox* m_pTitleText;              // 0x404 T_itm_nm_00
    ssys::ma::lyt::Animation m_InNameAnim;       // 0x408 itm_slct_win_in_itm_nm (G_name)
    ssys::ma::lyt::Animation m_InWindowAnim;     // 0x430 itm_slct_win_in_slct_win (G_W_slct)
    ssys::ma::lyt::Animation m_OutNameAnim;      // 0x458 itm_slct_win_out_itm_nm
    ssys::ma::lyt::Animation m_OutWindowAnim;    // 0x480 itm_slct_win_out_slct_win
    nw::lyt::Pane* m_pWindow;                    // 0x4A8 W_slct_00
    nw::lyt::Pane* m_pNameWindow;                // 0x4AC W_itm_nm_00
    nw::lyt::Pane* m_pAll;                       // 0x4B0 N_all
    nw::lyt::Pane* m_pAttachPane;                // 0x4B4 the pane the window shows at (DragIconControl::UpdateItemWindow)
    nw::lyt::Pane* m_pCursorPane;                // 0x4B8 N_slct_00
    s32 m_Cursor;                                // 0x4BC the chosen row (-1: none; the cancel row when canceled)
    s32 m_Count;                                 // 0x4C0 the rows with a text
    s32 m_CurrentRow;                            // 0x4C4 the row of the cursor pane
    s32 m_CancelIndex;                           // 0x4C8
    bool m_IsCanceled;                           // 0x4CC (a touch outside of the window)
    u8 m_IsFlipped;                              // 0x4CD the window is above the pane
    u8 m_Unknown0x4CE;                           // 0x4CE (only cleared)
    bool m_IsNameVisible;                        // 0x4CF N_itm_nm_00
    bool m_IsWindowVisible;                      // 0x4D0 N_slct_win
    u8 _padding0x4D1[3];                         // 0x4D1
    nn::math::VEC3 m_AttachPosition;             // 0x4D4
    u8 m_IsRead;                                 // 0x4E0 the archive is read
    u8 m_HandMode;                               // 0x4E1 BsMenuMgr::m_HandMode before the window
    u8 m_CanFlip;                                // 0x4E2 the window may go above the pane
    u8 m_IsCursorRestored;                       // 0x4E3 the hand cursor comes back after the window
    bool m_IsTabBlocked;                         // 0x4E4 BsMenuTab::DO_NOT_UPDATE_BUTTONS while the window is shown
    u8 _padding0x4E5;                            // 0x4E5
    u16 m_KeepCursorMask;                        // 0x4E6 the rows after which the hand cursor does not come back
    ButtonActionControlChoice m_Control;         // 0x4E8
    ButtonActionNode m_Nodes[CHOICE_NUM];        // 0x5D0 B_cntnts_NN
};
ASSERT_OFFSET(ItemSelectWindow, m_pReader, 0x26C);
ASSERT_OFFSET(ItemSelectWindow, m_Texts, 0x3BC);
ASSERT_OFFSET(ItemSelectWindow, m_InNameAnim, 0x408);
ASSERT_OFFSET(ItemSelectWindow, m_pWindow, 0x4A8);
ASSERT_OFFSET(ItemSelectWindow, m_IsCanceled, 0x4CC);
ASSERT_OFFSET(ItemSelectWindow, m_AttachPosition, 0x4D4);
ASSERT_OFFSET(ItemSelectWindow, m_KeepCursorMask, 0x4E6);
ASSERT_OFFSET(ItemSelectWindow, m_Control, 0x4E8);
ASSERT_OFFSET(ItemSelectWindow, m_Nodes, 0x5D0);
ASSERT_SIZE(ItemSelectWindow, 0xB10);
