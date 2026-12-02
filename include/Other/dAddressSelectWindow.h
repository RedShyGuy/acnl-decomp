#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionControlChoice.h"
#include "Button/dButtonActionNode.h"
#include "Other/dLayout.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class Pane;
class TextBox;
} // namespace lyt
} // namespace nw

namespace script {
class RenderGarden;
} // namespace script

// The window of the item menu that chooses the addressee of a letter (itm_slct_ltr.bclyt, title
// SYS_2D_UI_TITLE_SELECT_RECIPIENT): five rows per page with the future self of the player, the other players of the
// town, the villagers that can get letters and "Quit", and two arrow buttons for the pages. Class name from the RTTI, the state names
// from the table, all other names are ours.
// RTTI 19AddressSelectWindow @ 0x008CC934
// vtable 0x008F4D68 (vptr 0x008F4D70), offset_to_top 0, 3 entries
class AddressSelectWindow : public ::state::Mode<AddressSelectWindow>
{
public:
    // the entries of the rows
    enum Entry
    {
        ENTRY_NONE = -1,
        ENTRY_FUTURE_SELF = 0,   // SYS_2D_UI_FUTURE_SELF
        ENTRY_PLAYER = 1,        // 1..4: the players of the town (save number + 1)
        ENTRY_VILLAGER = 5,      // 5..14: the villagers (index + 5)
        ENTRY_CANCEL = 15,       // SYS_2D_UI_QUIT
    };

    static const u32 ROW_NUM = 5;
    static const u32 ENTRY_NUM = 15;

    AddressSelectWindow(); // 0x002EEB74
    // 0x002EECC4 (deleting dtor)
    virtual ~AddressSelectWindow(); // 0x002EED78 slot 0x00

    // reads Layout/ItemWin/itm_slct_win.arc (true: read)
    bool ReadArchive(); // 0x002EEB30
    // builds the layout, the buttons and the entries (false while the archive is not read)
    bool Setup(); // 0x002EE2E8
    // the window comes in (parent: the pane of the item the letter belongs to)
    void Open(nw::lyt::Pane* parent); // 0x002ED7B8
    void Update(); // 0x002EEA6C
    void Draw(); // 0x002EE27C
    bool Finalize(); // 0x002EE974
    // whether the window has gone out again
    bool IsClosed() const; // 0x002EE298

private:
    // the entries of the town (players, villagers, cancel)
    void BuildEntries(); // 0x002ED1A4
    // the texts and buttons of the rows of the current page
    void Refresh(); // 0x002ED7F0
    // an arrow button was pressed: the previous / next page
    void ChangePage(); // 0x002ECE2C
    // the cursor pane follows the current row
    void UpdateCursor(); // 0x002EDD2C
    // (inline) the off animation of an arrow (frame 1: off) and its button
    void SetArrow(s32 index, f32 frame, bool active);

    // the states (names from the table)
    void State_Wait(); // 0x002EDD24 待機
    void Trans_Wait(); // 0x002EDD28 待機
    void State_SelectIn(); // 0x002EDDA8 Select In
    void Trans_SelectIn(); // 0x002EDE14 Select In
    void State_End(); // 0x002EDEB4 選択終了
    void State_SelectOut(); // 0x002EDEB8 Select Out
    void Trans_End(); // 0x002EDF2C 選択終了
    void Trans_SelectOut(); // 0x002EDF30 Select Out
    void State_Select(); // 0x002EDF94 選択待ち
    void Trans_Select(); // 0x002EE20C 選択待ち

    static const Info s_StateInfos[5]; // 0x008461A4
    // the ok sounds of the arrow buttons (left, right)
    static const SeID s_ArrowSeOk[2]; // 0x00846194
    // the panes of the arrows, their buttons and groups, the groups of the rows
    static const char* s_ArrowPanes[2]; // 0x0094F38C
    static const char* s_ArrowButtons[2]; // 0x0094F394
    static const char* s_ArrowGroups[2]; // 0x0094F39C
    static const char* s_RowGroups[ROW_NUM]; // 0x0094F3A4

public:
    // the entry that was chosen (read by the item menu; -1 at the start)
    static s32 s_SelectedEntry; // 0x00950DA0

    ssys::ma::lyt::ArcResAccReader m_Reader;     // 0x024 itm_slct_win.arc
    ssys::ma::lyt::ArcResAccReader* m_pReader;   // 0x26C the reader of the layout (m_Reader unless set before Setup)
    ::Layout m_Layout;                           // 0x270 itm_slct_ltr.bclyt
    nw::lyt::Pane* m_pParentPane;                // 0x3BC (Open; not read again)
    nw::lyt::Pane* m_pCursorPane;                // 0x3C0 N_slct_00
    ssys::ma::lyt::Animation m_InAnim;           // 0x3C4 itm_slct_ltr_in
    ssys::ma::lyt::Animation m_OutAnim;          // 0x3EC itm_slct_ltr_out
    ssys::ma::lyt::Animation m_KindAnim;         // 0x414 itm_slct_ltr_kind (frame: the rows of the window)
    ssys::ma::lyt::Animation m_ArrowAnims[2];    // 0x43C itm_slct_ltr_ng on G_btnL_00 / G_btnR_00
    nw::lyt::TextBox* m_pTextBoxes[ROW_NUM];     // 0x48C T_slct_cntnt_NN
    nw::lyt::TextBox* m_pTitleBox;               // 0x4A0 T_msg
    script::RenderGarden* m_pRenders[ROW_NUM];   // 0x4A4
    script::RenderGarden* m_pTitleRender;        // 0x4B8
    ButtonActionControlChoice m_Choice;          // 0x4BC the rows
    ButtonActionNode m_Nodes[ROW_NUM];           // 0x5A4 B_cntnts_NN
    ButtonActionControl m_Arrows;                // 0xA04
    ButtonActionNode m_ArrowNodes[2];            // 0xAE8 B_btnL_00 / B_btnR_00
    s32 m_Entries[ENTRY_NUM];                    // 0xCA8 Entry
    u8 m_IsRead;                                 // 0xCE4 the archive is read
    bool m_IsOpen;                               // 0xCE5 from Select In until Select Out is done
    u8 m_IsCanceled;                             // 0xCE6
    u8 m_IsChangeAddressee;                      // 0xCE7 (set by the item menu: the decide sound of a letter)
    bool m_IsCancelShown;                        // 0xCE8 the cancel row is on the page (else B cancels directly)
    u8 m_HandMode;                               // 0xCE9 BsMenuMgr::m_HandMode before the window
    u32 m_Unknown0xCEC;                          // 0xCEC (never accessed)
    s32 m_First;                                 // 0xCF0 the entry of the first row
    s32 m_Count;                                 // 0xCF4 the number of entries
    s32 m_Cursor;                                // 0xCF8 the current row
    s32 m_ShownCursor;                           // 0xCFC the row the cursor pane is on
    s32 m_Unknown0xD00;                          // 0xD00 (only set to -1)
    s32 m_Page;                                  // 0xD04
    s32 m_LastPage;                              // 0xD08
};
ASSERT_OFFSET(AddressSelectWindow, m_pReader, 0x26C);
ASSERT_OFFSET(AddressSelectWindow, m_Layout, 0x270);
ASSERT_OFFSET(AddressSelectWindow, m_InAnim, 0x3C4);
ASSERT_OFFSET(AddressSelectWindow, m_pTextBoxes, 0x48C);
ASSERT_OFFSET(AddressSelectWindow, m_Choice, 0x4BC);
ASSERT_OFFSET(AddressSelectWindow, m_Nodes, 0x5A4);
ASSERT_OFFSET(AddressSelectWindow, m_Arrows, 0xA04);
ASSERT_OFFSET(AddressSelectWindow, m_ArrowNodes, 0xAE8);
ASSERT_OFFSET(AddressSelectWindow, m_Entries, 0xCA8);
ASSERT_OFFSET(AddressSelectWindow, m_IsRead, 0xCE4);
ASSERT_OFFSET(AddressSelectWindow, m_First, 0xCF0);
ASSERT_SIZE(AddressSelectWindow, 0xD0C);
