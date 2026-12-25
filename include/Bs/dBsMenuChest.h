#pragma once

#include "decomp.h"
#include "Item/dItemDragWindow.h"
#include "Item/dItemSelectNameWindow.h"
#include "Other/dCabinet.h"
#include "Other/dDragIconControl.h"
#include "Bs/dBsMenuTab.h"
#include "Other/dMenuBase.h"
#include "script/dChoiceStandardItem.h"
#include "state/dMode.h"

// The storages of the house (the menus BsMenuMgr::MENU_CHEST: the dressers, ChangeStockItem, and MENU_CHEST_1: the
// secret storage, ChangeStockWarehouse, with the sounds of the shutter): the items of the pockets (ItemDragWindow) and of
// the storage are dragged onto each other (swapped or bundled) or a stack is divided, like in BsMenuCoolbox. Class name
// from the RTTI, the state names from the table, all other names are ours.
// RTTI 11BsMenuChest @ 0x008CB264
// vtable 0x008EC8CC (vptr 0x008EC8D4), offset_to_top 0, 25 entries
// vtable 0x008EC938 (vptr 0x008EC940), offset_to_top -40, 3 entries
class BsMenuChest : public ::MenuBase, public ::state::Mode<BsMenuChest>
{
public:
    typedef void (BsMenuChest::*ActionFunc)();

    BsMenuChest(); // 0x001C4378 (name after the RTTI)
    // 0x001C4424 (deleting dtor)
    virtual ~BsMenuChest(); // 0x001C44AC slot 0x00
    oml::framework::Result Initialize(); // 0x001C3C70 slot 0x0C
    oml::framework::Result Finalize(); // 0x001C424C slot 0x18
    oml::framework::Result Calc(); // 0x001C3FF8 slot 0x24
    // (inline, name is ours) the menu goes out with the tab menu
    void CheckTabMenuOut()
    {
        if ((BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) && !FUN_006ab450()) {
            Change(&BsMenuChest::State_Out);
            FUN_006ab3f4(true);
        }
    }
    oml::framework::Result Draw(); // 0x001C3C24 slot 0x30

private:
    // (inline copy) the item of a node index (the storage or the pockets; the empty item for the others)
    const SvFgName* GetItem(s32 index) // 0x0070E3E4
    {
        if (m_pStock->IsIconIndex(index)) {
            return m_pStock->GetItem(index);
        }
        if (m_Window.IsPocketSlot(index)) {
            return m_Window.GetItem(index);
        }
        return &SvFgName::s_Empty;
    }
    // (inline) the node index of an empty slot on the side of a node index (-1: none)
    s32 FindEmptyIndex(s32 index);
    // (inline) the storage and the window rest
    bool IsIdle();
    // the item is put into the slot of a node index and its icon is drawn again
    void SetItem(s32 index, const SvFgName* item); // 0x001C42DC
    // the choices of a stack that can be divided
    void BuildChoices(s32 index); // 0x001C309C
    // DragIconControl::m_pCanDrop: no item is dropped by the control
    static bool CanDrop(s32 src, s32 dst); // 0x001C393C

    // the actions of the choices (s_Actions)
    void Action_Divide(); // 0x001C3A98
    void Action_Cancel(); // 0x001C39CC

    // the states (names from the table)
    void State_In(); // 0x001C2FEC 入場
    void Trans_In(); // 0x001C3044 入場
    void State_Out(); // 0x001C32B8 退場
    void Trans_Out(); // 0x001C3318 退場
    void State_Main(); // 0x001C3398 監視処理
    void Trans_Main(); // 0x001C38E4 監視処理
    void State_UpperWatch(); // 0x001C3944 上部基底監視
    void Trans_UpperWatch(); // 0x001C39C8 上部基底監視
    void State_Choice(); // 0x001C3A04 選択肢
    void Trans_Choice(); // 0x001C3A94 選択肢
    void State_None(); // 0x001C3394 何もしない
    void Trans_None(); // 0x001C38E0 何もしない

    static const Info s_StateInfos[6]; // 0x00849E00
    static ActionFunc s_Actions[2]; // 0x00950848

public:
    Cabinet* m_pStock;                            // 0x004C the dressers or the secret storage
    ItemDragWindow m_Window;                      // 0x0050
    DragIconControl m_Control;                    // 0x84B8
    script::ChoiceStandardItem m_Choice;          // 0x85D0
    ItemSelectNameWindow m_NameWindow;            // 0x9234
    s32 m_NameIndex;                              // 0x9724
    s32 m_PendingNameIndex;                       // 0x9728
    bool m_IsBusy;                                // 0x972C the icons do not take input
    u32 m_InitStep;                               // 0x9730
};
ASSERT_OFFSET(BsMenuChest, m_pStock, 0x4C);
ASSERT_OFFSET(BsMenuChest, m_Window, 0x50);
ASSERT_OFFSET(BsMenuChest, m_Control, 0x84B8);
ASSERT_OFFSET(BsMenuChest, m_Choice, 0x85D0);
ASSERT_OFFSET(BsMenuChest, m_NameWindow, 0x9234);
ASSERT_OFFSET(BsMenuChest, m_NameIndex, 0x9724);
ASSERT_OFFSET(BsMenuChest, m_InitStep, 0x9730);
ASSERT_SIZE(BsMenuChest, 0x9734);
