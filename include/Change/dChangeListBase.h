#pragma once

#include "decomp.h"
#include "Change/dChangeRentalBase.h"
#include "Other/dDragIconGroup.h"
#include "Other/dLayout.h"
#include "Other/dPartsDragIconNode.h"
#include "script/dRenderGarden.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw

// The base of the storages that are shown as pages of a list (the sub layout m_pSubLayoutName in the pane m_pPaneName of
// the window): up to four holders (B_btn_NN, the groups m_ppGroupNames; the derived class has the contents), the page
// buttons B_allo_T/B_allo_B and the page numbers T_page_T/T_page_B. Class name from the RTTI, the state names from the
// table, all other names are ours.
// RTTI 14ChangeListBase @ 0x008CBC74
// vtable 0x008F0208 (vptr 0x008F0210), offset_to_top 0, 9 entries
// vtable 0x008F0234 (vptr 0x008F023C), offset_to_top -2624, 3 entries
class ChangeListBase : public ::ChangeRentalBase, public ::state::Mode<ChangeListBase>
{
public:
    static const s32 HOLDER_NUM = 4;
    // the nodes: the holders, then the page buttons
    static const s32 NODE_PREV_PAGE = 4;
    static const s32 NODE_NEXT_PAGE = 5;
    static const s32 NODE_NUM = 6;

    ChangeListBase(); // 0x00268868 (name after the RTTI)
    ~ChangeListBase(); // 0x00268A7C slot 0x00
    void Finalize(); // 0x00267D88 slot 0x0C
    void Update(); // 0x0026879C slot 0x10
    // (inline: the copy lies with the other inline copies)
    bool IsIdle() const // 0x00719520 slot 0x14
    {
        return IsMainState() && ChangeRentalBase::IsIdle();
    }
    // (inline, name is ours) the list waits for input (no holder or page change)
    bool IsMainState() const { return state::Mode<ChangeListBase>::IsState(&ChangeListBase::State_Main); }
    bool Initialize(); // 0x00267DC4 slot 0x18
    // both layouts are animated, the window is registered
    virtual void Draw(); // 0x00267D14 slot 0x1C
    // the contents of the current page of the current holder are shown (here: only the holder buttons)
    virtual void UpdateList(); // 0x0026882C slot 0x20

    // the page numbers and the pitch of the page buttons
    void UpdatePageTexts(); // 0x00267744
    // a page button / a holder button was chosen (index: the index of the node); false: not one of them
    bool ChangePage(s32 index); // 0x00267B34
    bool ChangeHolder(s32 index); // 0x00267C38

    // the states (names from the table)
    void State_Page(); // 0x0026786C ページ切り替え
    void Trans_Page(); // 0x00267908 ページ切り替え
    void State_Main(); // 0x0026795C 基底実行
    void Trans_Main(); // 0x002679F0 基底実行
    void State_Holder(); // 0x002679F4 ホルダー切り替え
    void Trans_Holder(); // 0x00267ADC ホルダー切り替え

    static const ::state::Mode<ChangeListBase>::Info s_StateInfos[3]; // 0x0087B1B8
    // the sounds of the nodes {active, chosen}
    static const SeID s_NodeSounds[NODE_NUM][2]; // 0x0087B14C
    // the holder groups of the storages with three / four holders (m_ppGroupNames)
    static const char* s_HolderGroups3[HOLDER_NUM]; // 0x009543E0
    static const char* s_HolderGroups4[HOLDER_NUM]; // 0x009543F0

    const char* m_pSubLayoutName;                 // 0x0A64 set by the derived classes
    const char* const* m_ppGroupNames;            // 0x0A68 the groups of the holders (NULL: no holder)
    const char* m_pPaneName;                      // 0x0A6C the pane of the window that gets the sub layout
    ::Layout m_SubLayout;                         // 0x0A70
    ssys::ma::lyt::Animation m_ChangeAnim;        // 0x0BBC <name>_change (m_Layout; with holders)
    ssys::ma::lyt::Animation m_KindAnim;          // 0x0BE4 <name>_kind (m_Layout; with holders)
    ssys::ma::lyt::Animation m_TouchAnim;         // 0x0C0C <name>_touch
    ssys::ma::lyt::Animation m_SelectAnim;        // 0x0C34 <name>_select
    ssys::ma::lyt::Animation m_TouchOkAnim;       // 0x0C5C <name>_touch_ok
    ssys::ma::lyt::Animation m_SelectOkAnim;      // 0x0C84 <name>_select_ok
    ssys::ma::lyt::Animation m_SubKindAnim;       // 0x0CAC <sub>_kind (with holders)
    ssys::ma::lyt::Animation m_ScrollDownAnim;    // 0x0CD4 <sub>_scrl_dwn_in (the previous page)
    ssys::ma::lyt::Animation m_ScrollUpAnim;      // 0x0CFC <sub>_scrl_up_in (the next page)
    ssys::ma::lyt::Animation* m_pPageAnim;        // 0x0D24 the scroll animation of ChangePage
    u32 m_Unknown0xD28;                           // 0x0D28 (only cleared)
    u32 m_Unknown0xD2C;                           // 0x0D2C (only cleared)
    nw::lyt::Pane* m_pParentPane;                 // 0x0D30 m_pPaneName
    PartsDragIconNode m_Nodes[NODE_NUM];          // 0x0D34
    DragIconGroup m_HolderGroup;                  // 0x1454 (with holders)
    DragIconGroup m_PageGroup;                    // 0x1594
    script::RenderGarden m_PageCountRender;       // 0x16D4 T_page_B
    script::RenderGarden m_PageRender;            // 0x1798 T_page_T
    s32 m_Holder;                                 // 0x185C
    u32 m_Pages[HOLDER_NUM];                      // 0x1860 the page of each holder (from 1)
    u32 m_PageNum;                                // 0x1870
    s32 m_FirstIndex;                             // 0x1874 the index of the first node in the control
    SeID m_HolderSe;                              // 0x1878
    s32 m_ChosenNode;                             // 0x187C
    bool m_HasHolders;                            // 0x1880
    u32 m_Unknown0x1884;                          // 0x1884 (only cleared)
};
ASSERT_OFFSET(ChangeListBase, m_pSubLayoutName, 0xA64);
ASSERT_OFFSET(ChangeListBase, m_SubLayout, 0xA70);
ASSERT_OFFSET(ChangeListBase, m_ChangeAnim, 0xBBC);
ASSERT_OFFSET(ChangeListBase, m_pPageAnim, 0xD24);
ASSERT_OFFSET(ChangeListBase, m_Nodes, 0xD34);
ASSERT_OFFSET(ChangeListBase, m_HolderGroup, 0x1454);
ASSERT_OFFSET(ChangeListBase, m_PageCountRender, 0x16D4);
ASSERT_OFFSET(ChangeListBase, m_Holder, 0x185C);
ASSERT_OFFSET(ChangeListBase, m_HasHolders, 0x1880);
ASSERT_SIZE(ChangeListBase, 0x1888);
