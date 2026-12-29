#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "List/dCommonScrollBarWidth.h"
#include "List/dContentNode.h"
#include "Other/dBookIconBase.h"
#include "Other/dExplainBookContent.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

struct ItemNameRange;
namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw

// The encyclopedia of the insects, the fish and the sea creatures (Layout/bookWin/m_book.arc): three tabs (touch or left/right of the +Control Pad),
// the icons of a kind in columns of three that scroll sideways (27 icons, the first and the last columns are outside), the
// caught ones with their pictures; a chosen icon shows its explanation in the upper screen (ExplainBookContent). Class name
// from the RTTI, the state names from the table, all other names are ours.
// RTTI 10BsMenuBook @ 0x008CAF84
// vtable 0x008EBDBC (vptr 0x008EBDC4), offset_to_top 0, 25 entries
// vtable 0x008EBE28 (vptr 0x008EBE30), offset_to_top -40, 3 entries
class BsMenuBook : public ::MenuBase, public ::state::Mode<BsMenuBook>
{
public:
    static const s32 ICON_NUM = 27;
    static const s32 ROW_NUM = 3;
    // the icons from FIRST_VISIBLE_ICON to LAST_VISIBLE_ICON can be chosen (the others are the columns outside)
    static const s32 FIRST_VISIBLE_ICON = 3;
    static const s32 LAST_VISIBLE_ICON = 21;

    BsMenuBook(); // 0x0019344C (name after the RTTI)
    // 0x00193634 (deleting dtor)
    // 0x00193634 (deleting dtor)
    // 0x00776DE8 (thunk)
    // 0x00776DD4 (deleting thunk)
    virtual ~BsMenuBook() // 0x00193644 slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x00192B48 slot 0x0C
    oml::framework::Result Finalize(); // 0x001932B8 slot 0x18
    oml::framework::Result Calc(); // 0x00193164 slot 0x24
    oml::framework::Result Draw(); // 0x00192AB4 slot 0x30

private:
    // a chosen icon becomes the selected one (and the explanation comes)
    void UpdateIconSelection(); // 0x00190FDC
    // the icons follow the panes N_pos_nn
    void UpdateIconPositions(); // 0x00191254
    // the scroll bar calls it when the scroll changes (falls into UpdateIcons)
    static void OnScrollCallback(void* container); // 0x001912E4
    // the items of the scrolled columns on the icons (the caught ones with their pictures)
    void UpdateIcons(); // 0x001912E8
    // the kind of the icons, the frame of the tabs and the item number of the scroll bar (BookIconBase::Kind)
    void SetKind(s8 kind); // 0x00191564
    // left and right of the +Control Pad change the tab (not while the touch screen is held)
    void UpdateTabKeys(); // 0x00191728
    // the scroll bar with the icons as its contents
    void SetupScrollBar(); // 0x00191920
    // the tab buttons (B_bug_tab_00 / B_fish_tab_00 / B_sea_tab_00)
    void SetupTabs(); // 0x00191CA8
    // a touched tab changes the kind
    void UpdateTabs(); // 0x00193330

    // the states (names from the table)
    void State_In(); // 0x00191E4C In
    void Trans_In(); // 0x00191EEC In
    void State_Neutral(); // 0x00191A38 Neutral
    void Trans_Neutral(); // 0x00191B04 Neutral
    void State_Out(); // 0x00191F80 Out
    void Trans_Out(); // 0x0019205C Out
    void State_PlaySelectAnime(); // 0x00192818 PlaySelectAnime
    void Trans_PlaySelectAnime(); // 0x001929DC PlaySelectAnime
    void State_ExplainWindowIn(); // 0x001927B8 ExplainWindowIn
    void Trans_ExplainWindowIn(); // 0x00192868 ExplainWindowIn
    void State_IconFadeIn(); // 0x00192138 IconFadeIn
    void Trans_IconFadeIn(); // 0x0019227C IconFadeIn
    void State_IconFadeOut(); // 0x00192410 IconFadeOut
    void Trans_IconFadeOut(); // 0x00192594 IconFadeOut
    void State_Idle(); // 0x00191720 Idle
    void Trans_Idle(); // 0x00191724 Idle

    static const Info s_StateInfos[8]; // 0x00849528

public:
    const ItemNameRange* m_pRanges[BookIconBase::KIND_NUM]; // 0x004C the items of each kind
    ssys::ma::lyt::ArcResAccReader m_Reader;                // 0x0058 Layout/bookWin/m_book.arc
    ssys::ma::lyt::ArcResAccReader m_IconReader;            // 0x02A0 Layout/ItemWin/item_icon_tex.arc
    ::Layout m_BaseLayout;                                  // 0x04E8 m_book_base
    ssys::ma::lyt::Animation m_BaseInAnim;                  // 0x0634 m_book_base_in
    ssys::ma::lyt::Animation m_BaseOutAnim;                 // 0x065C m_book_base_out
    ssys::ma::lyt::Animation m_KindAnim;                    // 0x0684 m_book_base_kind (the frame of the kind)
    ssys::ma::lyt::Animation m_SelectOkAnim;                // 0x06AC m_book_base_select_ok (an icon was chosen)
    nw::lyt::Pane* m_pSelectPane;                           // 0x06D4 P_slct_00 (on the selected icon)
    nw::lyt::Pane* m_pPositions[ICON_NUM];                  // 0x06D8 N_pos_nn
    BookIconBase m_Icons[ICON_NUM];                         // 0x0744
    ExplainBookContent m_Content;                           // 0x6D5C the explanation in the upper screen
    ButtonActionNode m_Tabs[BookIconBase::KIND_NUM];        // 0x74F8
    ButtonActionControl m_TabControl;                       // 0x7798
    s8 m_Kind;                                              // 0x787C the shown kind (-1: none yet)
    s8 m_NewKind;                                           // 0x787D the chosen kind
    s32 m_InitStep;                                         // 0x7880 the step of Initialize
    s32 m_Unknown0x7884;                                    // 0x7884 (only cleared)
    s32 m_SelectedIcon;                                     // 0x7888 the icon being chosen (-1: none)
    s32 m_SelectedIndex;                                    // 0x788C the index of the shown item in its kind (-1: none)
    s32 m_ColumnNums[BookIconBase::KIND_NUM];               // 0x7890 the scroll steps of each kind
    f32 m_TabPans[BookIconBase::KIND_NUM];                  // 0x789C the sound pans of the tabs
    bool m_IsMixAdded;                                      // 0x78A8 the explanation mixes the music (TrackMixer 30)
    CommonScrollBarWidth m_ScrollBar;                       // 0x78AC
    ContentNode m_ContentNodes[ICON_NUM];                   // 0x8044 the icons move with the scroll
};
ASSERT_OFFSET(BsMenuBook, m_pRanges, 0x4C);
ASSERT_OFFSET(BsMenuBook, m_Reader, 0x58);
ASSERT_OFFSET(BsMenuBook, m_BaseLayout, 0x4E8);
ASSERT_OFFSET(BsMenuBook, m_SelectOkAnim, 0x6AC);
ASSERT_OFFSET(BsMenuBook, m_pSelectPane, 0x6D4);
ASSERT_OFFSET(BsMenuBook, m_Icons, 0x744);
ASSERT_OFFSET(BsMenuBook, m_Content, 0x6D5C);
ASSERT_OFFSET(BsMenuBook, m_Tabs, 0x74F8);
ASSERT_OFFSET(BsMenuBook, m_TabControl, 0x7798);
ASSERT_OFFSET(BsMenuBook, m_Kind, 0x787C);
ASSERT_OFFSET(BsMenuBook, m_InitStep, 0x7880);
ASSERT_OFFSET(BsMenuBook, m_ColumnNums, 0x7890);
ASSERT_OFFSET(BsMenuBook, m_TabPans, 0x789C);
ASSERT_OFFSET(BsMenuBook, m_IsMixAdded, 0x78A8);
ASSERT_OFFSET(BsMenuBook, m_ScrollBar, 0x78AC);
ASSERT_OFFSET(BsMenuBook, m_ContentNodes, 0x8044);
ASSERT_SIZE(BsMenuBook, 0x8338);
