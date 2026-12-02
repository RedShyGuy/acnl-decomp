#pragma once

#include "decomp.h"
#include "Change/dChangeStockCooler.h"
#include "Item/dItemDragWindow.h"
#include "Item/dItemSelectNameWindow.h"
#include "Other/dDragIconControl.h"
#include "Other/dMenuBase.h"
#include "script/dChoiceStandardItem.h"
#include "state/dMode.h"

// The island box (the menus BsMenuMgr::MENU_COOLBOX_0 and MENU_COOLBOX_1): the items of the pockets (ItemDragWindow) and
// of the island box (ChangeStockCooler) are dragged onto each other (swapped or bundled: money bags, turnips, fruit,
// papers) or a stack is divided (choices "Grab 1" / "Grab 10"). Class name from the RTTI, the state names from the table,
// all other names are ours.
// RTTI 13BsMenuCoolbox @ 0x008CB8EC
// vtable 0x008EEDC4 (vptr 0x008EEDCC), offset_to_top 0, 25 entries
// vtable 0x008EEE30 (vptr 0x008EEE38), offset_to_top -40, 3 entries
class BsMenuCoolbox : public ::MenuBase, public ::state::Mode<BsMenuCoolbox>
{
public:
    typedef void (BsMenuCoolbox::*ActionFunc)();

    BsMenuCoolbox(); // 0x0021EB68 (name after the RTTI)
    // 0x0021EC10 (deleting dtor)
    virtual ~BsMenuCoolbox(); // 0x0021EC20 slot 0x00
    oml::framework::Result Initialize() override; // 0x0021E58C slot 0x0C
    oml::framework::Result Finalize() override; // 0x0021EA68 slot 0x18
    oml::framework::Result Calc() override; // 0x0021E878 slot 0x24
    oml::framework::Result Draw() override; // 0x0021E544 slot 0x30

    // the menu that is open (for OnDragStart)
    static BsMenuCoolbox* s_pInstance; // 0x00950858

private:
    // (inline copy) the item of a node index (the island box or the pockets; the empty item for the others)
    DECOMP_EMIT_COPY DECOMP_NOINLINE const SvFgName* GetItem(s32 index) // 0x00713FDC
    {
        if (m_Stock.IsIconIndex(index)) {
            return m_Stock.GetItem(index);
        }
        if (m_Window.IsPocketSlot(index)) {
            return m_Window.GetItem(index);
        }
        return &SvFgName::s_Empty;
    }
    // (inline) the node index of an empty slot on the side of a node index (-1: none)
    s32 FindEmptyIndex(s32 index);
    // (inline) the stock and the window rest
    bool IsIdle();
    // the item is put into the slot of a node index and its icon is drawn again
    void SetItem(s32 index, const SvFgName* item, u32 appearance); // 0x0021EADC
    // the choices of a stack that can be divided
    void BuildChoices(s32 index); // 0x0021D5BC
    // DragIconControl::m_pCanDrop: no item is dropped by the control
    static bool CanDrop(s32 src, s32 dst); // 0x0021E048
    // DragIconControl::m_pOnDragStart (ItemDragWindow::KIND_STORAGE_3): only the empty pockets and, for an item of the
    // island box, the fruit it can be bundled with accept the item
    static void OnDragStart(s32 index); // 0x0021E10C

    // the actions of the choices (s_Actions)
    void Action_Divide(); // 0x0021E350
    void Action_Cancel(); // 0x0021E0D4

    // the states (names from the table)
    void State_In(); // 0x0021D4CC 入場
    void Trans_In(); // 0x0021D588 入場
    void State_Out(); // 0x0021D7CC 退場
    void Trans_Out(); // 0x0021D890 退場
    void State_Main(); // 0x0021D8F0 監視処理
    void Trans_Main(); // 0x0021DFF4 監視処理
    void State_UpperWatch(); // 0x0021E050 上部基底監視
    void Trans_UpperWatch(); // 0x0021E0D0 上部基底監視
    void State_Choice(); // 0x0021E2BC 選択待ち (waiting for the choice)
    void Trans_Choice(); // 0x0021E34C 選択待ち
    void State_None(); // 0x0021D8EC 何もしない
    void Trans_None(); // 0x0021DFF0 何もしない

    static const Info s_StateInfos[6]; // 0x00849ED4
    static ActionFunc s_Actions[2]; // 0x0095085C

public:
    ChangeStockCooler m_Stock;                    // 0x004C
    ItemDragWindow m_Window;                      // 0x3CF4
    DragIconControl m_Control;                    // 0xC15C
    script::ChoiceStandardItem m_Choice;          // 0xC274
    ItemSelectNameWindow m_NameWindow;            // 0xCED8
    s32 m_NameIndex;                              // 0xD3C8
    s32 m_PendingNameIndex;                       // 0xD3CC
    bool m_IsBusy;                                // 0xD3D0 the icons do not take input
    u32 m_InitStep;                               // 0xD3D4
    u8 m_ItemKind;                                // 0xD3D8 the kind of the item window (ITEM_WINDOW_KIND_*)
};
ASSERT_OFFSET(BsMenuCoolbox, m_Stock, 0x4C);
ASSERT_OFFSET(BsMenuCoolbox, m_Window, 0x3CF4);
ASSERT_OFFSET(BsMenuCoolbox, m_Control, 0xC15C);
ASSERT_OFFSET(BsMenuCoolbox, m_Choice, 0xC274);
ASSERT_OFFSET(BsMenuCoolbox, m_NameWindow, 0xCED8);
ASSERT_OFFSET(BsMenuCoolbox, m_NameIndex, 0xD3C8);
ASSERT_OFFSET(BsMenuCoolbox, m_InitStep, 0xD3D4);
ASSERT_OFFSET(BsMenuCoolbox, m_ItemKind, 0xD3D8);
ASSERT_SIZE(BsMenuCoolbox, 0xD3DC);
