#pragma once

#include "decomp.h"
#include "Item/dItemSelectNameWindow.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dComTitle.h"
#include "Other/dDragIconControl.h"
#include "Other/dDragIconGroup.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "Other/dMyDesignDragIconNode.h"
#include "Other/dPartsDragIconNode.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/dHeapAllocator.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

struct SvFgName;
struct SvMyDesign;

// A design of a dream town is taken as a present (the menu of ModuleDream): first the slot of the own designs is
// chosen (m_design_scrn, "Save where?"), then the design of the dream town (m_design_change, "Take which design?",
// pages of eight). ModuleDream gathers the designs of the town with CollectDesigns before; the chosen design is copied
// into the slot in Finalize. Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 26BsMenuMyDesignDreamPresent @ 0x008CD084
// vtable 0x008F7D90 (vptr 0x008F7D98), offset_to_top 0, 25 entries
// vtable 0x008F7DFC (vptr 0x008F7E04), offset_to_top -40, 3 entries
class BsMenuMyDesignDreamPresent : public ::MenuBase, public ::state::Mode<BsMenuMyDesignDreamPresent>
{
public:
    static const s32 SLOT_NUM = 10;
    // the designs of the dream town per page
    static const s32 PAGE_SIZE = 8;
    static const s32 DESIGN_MAX = 70;

    BsMenuMyDesignDreamPresent(); // 0x003424B4 (name after the RTTI)
    // 0x00342784 (deleting dtor)
    // 0x00342784 (deleting dtor)
    // 0x00778008 (thunk)
    // 0x00777FF4 (deleting thunk)
    virtual ~BsMenuMyDesignDreamPresent() // 0x00342794 slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x00341744 slot 0x0C
    oml::framework::Result Finalize(); // 0x003420F4 slot 0x18
    oml::framework::Result Calc(); // 0x00341F5C slot 0x24
    oml::framework::Result Draw(); // 0x003416B4 slot 0x30

    // the designs of the town that can be taken (called by ModuleDream): the town flag, the designs the players wear,
    // the design stands, the displays of the Able Sisters, the designs in the houses, on the field and the shirts of
    // the villagers (only designs that a player of the town created, each once)
    static void CollectDesigns(); // 0x00341488

private:
    // the designs in the rooms of the player houses (wallpaper, flooring, the items of both layers)
    static void CollectHouseDesigns(); // 0x00340564
    // a design of a player of the town is added once
    static void AddDesign(const SvMyDesign* design); // 0x00340A7C
    // the design of an item in a room: a design item, or an item with the design of a player of the town (inline in
    // CollectHouseDesigns)
    static void AddItemDesign(const SvFgName* item);

    // the animations of both layouts
    void InitializeAnimations(); // 0x00342210
    // the designs of the current page; the chosen one is shown pressed
    void UpdatePage(); // 0x00342378
    // the texts of the page and of the number of pages
    void UpdatePageTexts();

    // the states (names from the table)
    void State_SlotIn(); // 0x0034024C 入場
    void Trans_SlotIn(); // 0x00340314 入場
    void State_SlotOut(); // 0x003407EC 退場
    void Trans_SlotOut(); // 0x00340934 退場
    void State_SlotMain(); // 0x00340BE8 監視処理
    void Trans_SlotMain(); // 0x00341264 監視処理
    void State_PresentIn(); // 0x003402B0 入場
    void Trans_PresentIn(); // 0x00340408 入場
    void State_PresentOut(); // 0x0034088C 退場
    void Trans_PresentOut(); // 0x003409B4 退場
    void State_PresentMain(); // 0x00340E5C 監視処理
    void Trans_PresentMain(); // 0x00341278 監視処理
    void State_ChangePage(); // 0x00340B58 ページ切り替え
    void Trans_ChangePage(); // 0x003410F4 ページ切り替え
    void State_ButtonIn(); // 0x003412E0 ボタン入場
    void Trans_ButtonIn(); // 0x00341354 ボタン入場
    void State_ButtonOut(); // 0x0034141C ボタン退場
    void Trans_ButtonOut(); // 0x0034147C ボタン退場
    void State_None(); // 0x00340B54 何もしない
    void Trans_None(); // 0x003410F0 何もしない

    static const Info s_StateInfos[10]; // 0x008530F8

public:
    // the designs of the town (CollectDesigns)
    static u32 s_DesignNum;
    static const SvMyDesign* s_Designs[DESIGN_MAX];
    // the page arrows B_allo_T/B_allo_B with their groups and the pad bits that choose them
    static const char* s_ArrowPaneNames[2];
    static const char* s_ArrowGroupNames[2];
    static const u32 s_ArrowInputs[2];

    ssys::ma::lyt::ArcResAccReader m_Reader;              // 0x004C m_design.arc
    ssys::ma::HeapAllocator m_Allocator;                  // 0x0294 the icon textures
    ::Layout m_ChangeLayout;                              // 0x029C m_design_change (the designs of the town)
    ::Layout m_ScrnLayout;                                // 0x03E8 m_design_scrn (the own designs)
    ssys::ma::lyt::Animation m_ChangeInAnim;              // 0x0534 m_design_change_in
    ssys::ma::lyt::Animation m_ChangeOutAnim;             // 0x055C m_design_change_out
    ssys::ma::lyt::Animation m_ScrollUpAnim;              // 0x0584 m_design_change_scrl_up_in
    ssys::ma::lyt::Animation m_ScrollDownAnim;            // 0x05AC m_design_change_scrl_dwn_in
    ssys::ma::lyt::Animation* m_pScrollAnim;              // 0x05D4 the animation of the page change
    ssys::ma::lyt::Animation m_ScrnInAnim;                // 0x05D8 m_design_scrn_in_title
    ssys::ma::lyt::Animation m_ScrnOutAnim;               // 0x0600 m_design_scrn_out_title
    DragIconControl m_PresentControl;                     // 0x0628
    DragIconControl m_SlotControl;                        // 0x0740
    DragIconGroup m_PresentGroup;                         // 0x0858
    DragIconGroup m_SlotGroup;                            // 0x0998
    DragIconGroup m_ArrowGroup;                           // 0x0AD8
    MyDesignDragIconNode m_PresentNodes[PAGE_SIZE];       // 0x0C18 B_dsgn_NN of m_design_change
    MyDesignDragIconNode m_SlotNodes[SLOT_NUM];           // 0x2098 B_dsgn_NN of m_design_scrn
    PartsDragIconNode m_Arrows[2];                        // 0x3A38
    ComTitle m_Title;                                     // 0x3C98
    ComButton2Lyt m_Buttons;                              // 0x45E8 Back / Next, Back / Confirm
    ItemSelectNameWindow m_NameWindow;                    // 0x54C8
    script::RenderGarden m_PageNumText;                   // 0x59B8 T_page_B
    script::RenderGarden m_PageText;                      // 0x5A7C T_page_T
    s32 m_Page;                                           // 0x5B40 1..m_PageNum
    s32 m_PageNum;                                        // 0x5B44
    s32 m_NameIndex;                                      // 0x5B48
    s32 m_PendingNameIndex;                               // 0x5B4C
    s32 m_SelectedSlot;                                   // 0x5B50 the slot of the own designs (-1: none)
    s32 m_SelectedNode;                                   // 0x5B54 the node of the chosen design on the page (-1: none)
    s32 m_SelectedDesign;                                 // 0x5B58 the index of the chosen design in s_Designs
    s32 m_InitStep;                                       // 0x5B5C
    bool m_IsSlotScreen;                                  // 0x5B60 the own designs are shown
    bool m_IsBusy;                                        // 0x5B61 the icons do not take input
};
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_Reader, 0x4C);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_ChangeLayout, 0x29C);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_pScrollAnim, 0x5D4);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_PresentControl, 0x628);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_PresentGroup, 0x858);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_PresentNodes, 0xC18);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_SlotNodes, 0x2098);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_Arrows, 0x3A38);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_Title, 0x3C98);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_Buttons, 0x45E8);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_NameWindow, 0x54C8);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_PageNumText, 0x59B8);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_Page, 0x5B40);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_InitStep, 0x5B5C);
ASSERT_OFFSET(BsMenuMyDesignDreamPresent, m_IsBusy, 0x5B61);
ASSERT_SIZE(BsMenuMyDesignDreamPresent, 0x5B68);
