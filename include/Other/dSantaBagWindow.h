#pragma once

#include "decomp.h"
#include "Bs/dBsMenuMgr.h"
#include "Item/dItemSelectNameWindow.h"
#include "nn/math/math_MTX34.h"
#include "Other/dLayout.h"
#include "Other/dSantaBagIcon.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

class SvFgName;
namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw

// The window of the bag of presents (Layout/santaBag/santa_bag.arc: the ten items of SvPlayer::santaBagInv as icons on
// the panes P_itm_NN; the menus BsMenuSantaBagView and BsMenuSantaBagSelect). An item can be chosen (circle and
// BsMenuMgr::s_SantaBagIndex); the name of the item under the cursor is shown. Class name from the RTTI, the state names
// from the table, all other names are ours.
// RTTI 14SantaBagWindow @ 0x008CBD88
// vtable 0x008F071C (vptr 0x008F0724), offset_to_top 0, 3 entries
class SantaBagWindow : public ::state::Mode<SantaBagWindow>
{
public:
    static const s32 ITEM_NUM = 10;
    // the kinds of the window (Setup)
    enum Kind : u8
    {
        KIND_VIEW = 0,   // with the fade of the background
        KIND_TITLE = 1,  // the animations with the title, no black background
    };

    SantaBagWindow(); // 0x00275DC4 (name after the RTTI)
    // 0x00275EA4 (deleting dtor)
    virtual ~SantaBagWindow(); // 0x00275F50 slot 0x00

    // the archives are read (the icons from the item window of BsMenuMgr::s_pIconReader when it is set; true: done)
    bool ReadArchive(); // 0x00274D10
    // the layouts and the icons
    void Setup(u8 kind); // 0x002758B4
    void Finalize(); // 0x00275D54
    // the icons do not take input (or take it again)
    void SetIconsDisabled(bool disabled); // 0x00274DC8
    // the icons follow the panes of the window
    void UpdatePositions(); // 0x002757EC
    // (inline copy) whether an item is being chosen
    DECOMP_EMIT_COPY DECOMP_NOINLINE s8 IsSelecting() const { return m_IsSelecting; } // 0x00719948
    // (inline copy) no item is chosen (BsMenuMgr::s_SantaBagIndex)
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsNoneChosen() const { return BsMenuMgr::s_SantaBagIndex == -1; } // 0x00719954
    // the window, the icons of the items and the name window are drawn / updated (defined with ItemSelectNameWindow:
    // in the original they fall into its Draw/Update)
    void Draw(); // 0x0031EE44
    void Update(); // 0x0031F140

    // (inline in the menus) the window comes in / goes out
    void StartIn() { ChangeInline(&SantaBagWindow::State_In); }
    void StartOut() { ChangeInline(&SantaBagWindow::State_Out); }

    // the states (names from the table)
    void State_Idle(); // 0x00274DC0 Idle
    void Trans_Idle(); // 0x00274DC4 Idle
    void State_In(); // 0x002751E8 In
    void Trans_In(); // 0x002753A0 In
    void State_Neutral(); // 0x00274E00 Neutral
    void Trans_Neutral(); // 0x002751B8 Neutral
    void State_Out(); // 0x00275564 Out
    void Trans_Out(); // 0x0027571C Out

    static const Info s_StateInfos[4]; // 0x0088852C

    ::Layout m_Layout;                            // 0x0024 snt_bag
    ssys::ma::lyt::ArcResAccReader m_Reader;      // 0x0170 santa_bag.arc
    ssys::ma::lyt::Animation m_InAnim;            // 0x03B8
    ssys::ma::lyt::Animation m_OutAnim;           // 0x03E0
    SvFgName* m_pItems;                           // 0x0408 SvPlayer::santaBagInv of the current player
    ssys::ma::lyt::ArcResAccReader m_IconReader;  // 0x040C item_icon.arc
    ssys::ma::lyt::ArcResAccReader* m_pIconReader;  // 0x0654 BsMenuMgr::s_pIconReader (m_IsExternalReader)
    ssys::ma::lyt::Animation m_Anim;              // 0x0658 (only built and destroyed)
    SantaBagIcon m_Icons[ITEM_NUM];               // 0x0680
    nn::math::MTX34 m_InvViewMtx;                 // 0x2750 the inverse view of the window (UpdatePositions)
    s32 m_SelectedIndex;                          // 0x2780 the chosen item (-1: none)
    s32 m_CursorIndex;                            // 0x2784 the item under the cursor (-1: none)
    ItemSelectNameWindow m_NameWindow;            // 0x2788
    u8 m_Kind;                                    // 0x2C78 Kind
    u8 _padding2C79[3];                           // 0x2C79
    nw::lyt::Pane* m_pItemPanes[ITEM_NUM];        // 0x2C7C P_itm_NN
    s8 m_IsSelecting;                             // 0x2CA4 the ok animation of an icon runs
    bool m_IsExternalReader;                      // 0x2CA5 the icons use m_pIconReader
};
ASSERT_OFFSET(SantaBagWindow, m_Layout, 0x24);
ASSERT_OFFSET(SantaBagWindow, m_Reader, 0x170);
ASSERT_OFFSET(SantaBagWindow, m_pItems, 0x408);
ASSERT_OFFSET(SantaBagWindow, m_IconReader, 0x40C);
ASSERT_OFFSET(SantaBagWindow, m_pIconReader, 0x654);
ASSERT_OFFSET(SantaBagWindow, m_Icons, 0x680);
ASSERT_OFFSET(SantaBagWindow, m_InvViewMtx, 0x2750);
ASSERT_OFFSET(SantaBagWindow, m_SelectedIndex, 0x2780);
ASSERT_OFFSET(SantaBagWindow, m_NameWindow, 0x2788);
ASSERT_OFFSET(SantaBagWindow, m_Kind, 0x2C78);
ASSERT_OFFSET(SantaBagWindow, m_pItemPanes, 0x2C7C);
ASSERT_OFFSET(SantaBagWindow, m_IsExternalReader, 0x2CA5);
ASSERT_SIZE(SantaBagWindow, 0x2CA8);
