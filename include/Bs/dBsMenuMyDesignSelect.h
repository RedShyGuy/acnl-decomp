#pragma once

#include "decomp.h"
#include "cfl/MiiIcon.h"
#include "field/dFieldRect.h"
#include "Item/dItemSelectNameWindow.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dComTitle.h"
#include "Other/dDragIconControl.h"
#include "Other/dDragIconGroup.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "Other/dMyDesignDragIconNode.h"
#include "script/dITalkRecept.h"
#include "ssys/ma/dHeapAllocator.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The choice of one of the designs of the player for another menu (the kind of the menu, 78..92, gives the title and which
// designs can be chosen; "Choose a design!", "Take which design?", "Save where?"). The chosen design goes to
// BsMenuMgr::s_Unknown950DB0. Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 20BsMenuMyDesignSelect @ 0x008CCAEC
// vtable 0x008F54F4 (vptr 0x008F54FC), offset_to_top 0, 25 entries
// vtable 0x008F5560 (vptr 0x008F5568), offset_to_top -40, 63 entries
// vtable 0x008F5664 (vptr 0x008F566C), offset_to_top -164, 3 entries
class BsMenuMyDesignSelect : public ::MenuBase, public ::script::ITalkRecept, public ::state::Mode<BsMenuMyDesignSelect>
{
public:
    static const s32 DESIGN_NUM = 10;

    BsMenuMyDesignSelect(); // 0x0031B2FC (name after the RTTI)
    // 0x0031B8D4 (deleting dtor)
    // 0x0031B8D4 (deleting dtor)
    // 0x00774CF4 (thunk 164)
    // 0x00777A74 (thunk 40)
    // 0x00777A60 (deleting thunk 40)
    // 0x00774CE0 (deleting thunk 164)
    virtual ~BsMenuMyDesignSelect() // 0x0031B8EC slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x00319E10 slot 0x0C
    oml::framework::Result Finalize(); // 0x0031AD0C slot 0x18
    oml::framework::Result Calc(); // 0x0031AB58 slot 0x24
    oml::framework::Result Draw(); // 0x00319DB8 slot 0x30
    void OnClose(); // 0x00319158 slot 0x44

private:
    // the designs that cannot be chosen get the disabled look (over several frames for the designs shown on the field)
    void UpdateDisabled(); // 0x0031917C
    // the icons of the designs
    void SetupIcons(); // 0x0031ADB4
    // the title and the button sounds of the kind of the menu
    void SetupTitle(); // 0x0031AF40

    // the states (names from the table)
    void State_Wait(); // 0x00319174 待機
    void Trans_Wait(); // 0x00319178 待機
    void State_In(); // 0x003197C8 window in
    void Trans_In(); // 0x00319844 window in
    void State_Out(); // 0x003198CC window out
    void Trans_Out(); // 0x00319940 window out
    void State_Main(); // 0x003199E0 処理待ち
    void Trans_Main(); // 0x00319C30 処理待ち
    void State_Undress(); // 0x00319C50 マイデザインを脱ぐ
    void Trans_Undress(); // 0x00319C7C マイデザインを脱ぐ

    static const Info s_StateInfos[5]; // 0x0085344C

public:
    ssys::ma::lyt::ArcResAccReader m_Reader;      // 0x00C8 m_design.arc
    ::Layout m_Layout;                            // 0x0310 m_design_scrn
    ssys::ma::HeapAllocator m_Allocator;          // 0x045C the icon textures
    DragIconControl m_Control;                    // 0x0464
    DragIconGroup m_Group;                        // 0x057C
    MyDesignDragIconNode m_Nodes[DESIGN_NUM];     // 0x06BC B_dsgn_NN
    u32 m_Unknown0x205C;                          // 0x205C (only cleared)
    cfl::MiiIcon m_MiiIcon;                       // 0x2060 (only constructed)
    u32 m_Unknown0x2084;                          // 0x2084 (only cleared)
    ssys::ma::lyt::Animation m_InAnim;            // 0x2088 m_design_scrn_in
    ssys::ma::lyt::Animation m_OutAnim;           // 0x20B0 m_design_scrn_out
    s32 m_Selected;                               // 0x20D8 the chosen design (-1: none)
    ItemSelectNameWindow m_NameWindow;            // 0x20DC
    ComTitle m_Title;                             // 0x25D0
    ComButton2Lyt m_Buttons;                      // 0x2F20 Quit / Confirm
    FieldRect::iterator m_FieldUnit;              // 0x3E00 the unit of the field UpdateDisabled is at
    s32 m_NameIndex;                              // 0x3E10
    s32 m_PendingNameIndex;                       // 0x3E14
    s32 m_MenuKind;                               // 0x3E18 MenuBase::m_Kind
    u16 m_DisabledMask;                           // 0x3E1C (UpdateDisabled on the field)
    bool m_AllowsOthers;                          // 0x3E1E designs that other players created can be chosen
    bool m_AllowsSpecial;                         // 0x3E1F special designs can be chosen
    bool m_IsBusy;                                // 0x3E20 the icons do not take input
    s32 m_DisabledStep;                           // 0x3E24 (-1: UpdateDisabled is done)
};
ASSERT_OFFSET(BsMenuMyDesignSelect, m_Nodes, 0x6BC);
ASSERT_OFFSET(BsMenuMyDesignSelect, m_MiiIcon, 0x2060);
ASSERT_OFFSET(BsMenuMyDesignSelect, m_InAnim, 0x2088);
ASSERT_OFFSET(BsMenuMyDesignSelect, m_Selected, 0x20D8);
ASSERT_OFFSET(BsMenuMyDesignSelect, m_NameWindow, 0x20DC);
ASSERT_OFFSET(BsMenuMyDesignSelect, m_Title, 0x25D0);
ASSERT_OFFSET(BsMenuMyDesignSelect, m_Buttons, 0x2F20);
ASSERT_OFFSET(BsMenuMyDesignSelect, m_FieldUnit, 0x3E00);
ASSERT_OFFSET(BsMenuMyDesignSelect, m_NameIndex, 0x3E10);
ASSERT_OFFSET(BsMenuMyDesignSelect, m_DisabledStep, 0x3E24);
ASSERT_SIZE(BsMenuMyDesignSelect, 0x3E28);
