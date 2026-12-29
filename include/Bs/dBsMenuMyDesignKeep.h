#pragma once

#include "decomp.h"
#include "Button/dButtonActionControlKeep.h"
#include "Button/dButtonActionNode.h"
#include "Change/dChangeStockMyDesign.h"
#include "Item/dItemSelectNameWindow.h"
#include "Other/dDragIconControl.h"
#include "Other/dDragIconGroup.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "Other/dMyDesignDragIconNode.h"
#include "script/dChoiceStandardItem.h"
#include "script/dITalkRecept.h"
#include "ssys/ma/dHeapAllocator.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

struct SvMyDesign;

// The design storage of the Able Sisters (the design menu m_design_scrn with the list of ChangeStockMyDesign): the ten
// designs of the player and the stored designs are dragged onto each other (swap, copy, move into an empty slot) and
// stored designs are erased. Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 18BsMenuMyDesignKeep @ 0x008CC7A0
// vtable 0x008F434C (vptr 0x008F4354), offset_to_top 0, 25 entries
// vtable 0x008F43B8 (vptr 0x008F43C0), offset_to_top -40, 63 entries
// vtable 0x008F44BC (vptr 0x008F44C4), offset_to_top -164, 3 entries
class BsMenuMyDesignKeep : public ::MenuBase, public ::script::ITalkRecept, public ::state::Mode<BsMenuMyDesignKeep>
{
public:
    static const s32 DESIGN_NUM = 10;
    typedef void (BsMenuMyDesignKeep::*ActionFunc)();

    BsMenuMyDesignKeep(); // 0x002DCD84 (name after the RTTI)
    // 0x002DCEC8 (deleting dtor)
    // 0x002DCEC8 (deleting dtor)
    // 0x00774CD0 (thunk 164)
    // 0x00777988 (thunk 40)
    // 0x00777974 (deleting thunk 40)
    // 0x00774CBC (deleting thunk 164)
    virtual ~BsMenuMyDesignKeep() // 0x002DCED8 slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x002DC520 slot 0x0C
    oml::framework::Result Finalize(); // 0x002DCB40 slot 0x18
    oml::framework::Result Calc(); // 0x002DC950 slot 0x24
    oml::framework::Result Draw(); // 0x002DC4CC slot 0x30
    void OnClose(); // 0x002DB2D8 slot 0x44

    // (inline copy) the design at a node index: a stored design, a design of the player or an empty design
    SvMyDesign* GetDesign(s32 index); // 0x00721100

private:
    // (inline) the node index is one of the designs of the player
    static bool IsPlayerIndex(s32 index) { return index >= 0 && index < DESIGN_NUM; }

    // DragIconControl::m_pCanDrop: true for a node that is no stored slot or a stored slot with a design
    static bool CanDrop(s32 src, s32 dst); // 0x002DB440
    // the icon of a node index
    void UpdateIcon(s32 index); // 0x002DB628
    // the choices of a design dropped onto another one / of a stored design
    void BuildDropChoices(); // 0x002DB6E4
    void BuildChoices(); // 0x002DB90C
    // the player icons
    void SetupIcons(); // 0x002DCBE4

    // the actions of the choices (s_ChoiceActions, s_DropActions)
    void Action_Erase(); // 0x002DC460
    void Action_Quit(); // 0x002DC4C8
    void Action_Swap(); // 0x002DC094
    void Action_Copy(); // 0x002DB578

    // the states (names from the table)
    void State_In(); // 0x002DB1AC 入場
    void Trans_In(); // 0x002DB280 入場
    void State_Out(); // 0x002DB2F4 退場
    void Trans_Out(); // 0x002DB3D4 退場
    void State_Wait(); // 0x002DB438 待機
    void Trans_Wait(); // 0x002DB43C 待機
    void State_Watch(); // 0x002DB484 基底監視
    void Trans_Watch(); // 0x002DB50C 基底監視
    void State_SelectWait(); // 0x002DB510 選択肢決定待ち
    void State_MenuWait(); // 0x002DB540 メニュー待ち
    void Trans_SelectWait(); // 0x002DB570 選択肢決定待ち
    void Trans_MenuWait(); // 0x002DB574 メニュー待ち
    void State_ChoiceEnd(); // 0x002DB880 選択肢終了待ち
    void Trans_ChoiceEnd(); // 0x002DB908 選択肢終了待ち
    void State_Main(); // 0x002DBA78 処理待ち
    void Trans_Main(); // 0x002DC030 処理待ち
    void State_Undress(); // 0x002DC278 マイデザイン脱衣
    void Trans_Undress(); // 0x002DC328 マイデザイン脱衣

    static const Info s_StateInfos[9]; // 0x008532A0
    static const ActionFunc s_ChoiceActions[2]; // 0x00853380
    static const ActionFunc s_DropActions[3]; // 0x00853390

public:
    static BsMenuMyDesignKeep* s_pInstance; // 0x00950FFC

    ssys::ma::lyt::ArcResAccReader m_Reader;     // 0x00C8 m_design.arc
    ::Layout m_Layout;                           // 0x0310 m_design_scrn
    ssys::ma::HeapAllocator m_Allocator;         // 0x045C the icon textures
    ssys::ma::lyt::Animation m_InAnim;           // 0x0464 m_design_scrn_in_set
    ssys::ma::lyt::Animation m_OutAnim;          // 0x048C m_design_scrn_out_set
    DragIconControl m_Control;                   // 0x04B4
    DragIconGroup m_Group;                       // 0x05CC
    MyDesignDragIconNode m_Nodes[DESIGN_NUM];    // 0x070C B_dsgn_NN
    ChangeStockMyDesign m_Stock;                 // 0x20AC
    ButtonActionControlKeep m_ButtonControl;     // 0x44E8 (only constructed)
    ButtonActionNode m_Buttons[6];               // 0x45CC (only constructed)
    u8 m_Unknown0x4B0C;                          // 0x4B0C (only cleared)
    bool m_IsBusy;                               // 0x4B0D the icons do not take input
    ItemSelectNameWindow m_NameWindow;           // 0x4B10
    script::ChoiceStandardItem m_Choice;         // 0x5000
    s32 m_NameIndex;                             // 0x5C64 the node whose name is shown
    s32 m_PendingNameIndex;                      // 0x5C68
    s32 m_Unknown0x5C6C;                         // 0x5C6C (only set to -1)
    bool m_IsChanged;                            // 0x5C70 the storage changed (the menu result)
};
ASSERT_OFFSET(BsMenuMyDesignKeep, m_Reader, 0xC8);
ASSERT_OFFSET(BsMenuMyDesignKeep, m_Allocator, 0x45C);
ASSERT_OFFSET(BsMenuMyDesignKeep, m_Control, 0x4B4);
ASSERT_OFFSET(BsMenuMyDesignKeep, m_Nodes, 0x70C);
ASSERT_OFFSET(BsMenuMyDesignKeep, m_Stock, 0x20AC);
ASSERT_OFFSET(BsMenuMyDesignKeep, m_ButtonControl, 0x44E8);
ASSERT_OFFSET(BsMenuMyDesignKeep, m_IsBusy, 0x4B0D);
ASSERT_OFFSET(BsMenuMyDesignKeep, m_NameWindow, 0x4B10);
ASSERT_OFFSET(BsMenuMyDesignKeep, m_Choice, 0x5000);
ASSERT_OFFSET(BsMenuMyDesignKeep, m_NameIndex, 0x5C64);
ASSERT_SIZE(BsMenuMyDesignKeep, 0x5C74);
