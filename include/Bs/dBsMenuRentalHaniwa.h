#pragma once

#include "decomp.h"
#include "Change/dChangeStockRental.h"
#include "Item/dItemDragWindow.h"
#include "Item/dItemSelectNameWindow.h"
#include "Other/dDragIconControl.h"
#include "Other/dMenuBase.h"
#include "state/dMode.h"

// The box of the rental tools (the class name says "rental gyroid"): the items of the pockets (ItemDragWindow) and of the
// box (ChangeStockRental) are swapped by dragging; only rental tools (IsRentalItem) and empty slots accept them. At the end
// BsMenuMgr::s_Result says whether a tool that was in the box has been taken. Class name from the RTTI, the state names
// from the table, all other names are ours.
// RTTI 18BsMenuRentalHaniwa @ 0x008CC7C8
// vtable 0x008F44D0 (vptr 0x008F44D8), offset_to_top 0, 25 entries
// vtable 0x008F453C (vptr 0x008F4544), offset_to_top -40, 3 entries
class BsMenuRentalHaniwa : public ::MenuBase, public ::state::Mode<BsMenuRentalHaniwa>
{
public:
    // the tools of m_ToolsInBox
    enum Tool : u16
    {
        TOOL_WET_SUIT = 1 << 0,  // SvFgName::NAME_RENTAL_WET_SUIT
        TOOL_AXE = 1 << 1,       // SvFgName::NAME_RENTAL_AXE
        TOOL_NET = 1 << 2,       // SvFgName::NAME_RENTAL_NET
        TOOL_ROD = 1 << 3,       // SvFgName::NAME_RENTAL_ROD
        TOOL_SHOVEL = 1 << 4,    // SvFgName::NAME_RENTAL_SHOVEL
        TOOL_CAN = 1 << 5,       // SvFgName::NAME_RENTAL_CAN
        TOOL_SLINGSHOT = 1 << 6, // SvFgName::NAME_RENTAL_SLINGSHOT
    };

    BsMenuRentalHaniwa(); // 0x002DE0C8 (name after the RTTI)
    // 0x002DE168 (deleting dtor)
    virtual ~BsMenuRentalHaniwa(); // 0x002DE178 slot 0x00
    oml::framework::Result Initialize() override; // 0x002DDA4C slot 0x0C
    oml::framework::Result Finalize() override; // 0x002DDF1C slot 0x18
    oml::framework::Result Calc() override; // 0x002DDD94 slot 0x24
    oml::framework::Result Draw() override; // 0x002DDA10 slot 0x30

    // the menu that is open (for OnDragStart)
    static BsMenuRentalHaniwa* s_pInstance; // 0x0095102C

private:
    // (inline copy) the item of a node index (the box or the pockets; the empty item for the others)
    DECOMP_EMIT_COPY DECOMP_NOINLINE const SvFgName* GetItem(s32 index) // 0x007211CC
    {
        if (m_Stock.IsIconIndex(index)) {
            return m_Stock.GetItem(index);
        }
        if (m_Window.IsPocketSlot(index)) {
            return m_Window.GetItem(index);
        }
        return &SvFgName::s_Empty;
    }
    // (inline) the box and the window rest
    bool IsIdle();
    // (inline) the item is put into the slot of a node index and its icon is drawn again
    void SetItem(s32 index, const SvFgName* item);
    // DragIconControl::m_pCanDrop: no item is dropped by the control
    static bool CanDrop(s32 src, s32 dst); // 0x002DD900
    // DragIconControl::m_pOnDragStart: the box accepts only rental tools; for an item of the box, only the pockets that are
    // empty or hold a rental tool accept it
    static void OnDragStart(s32 index); // 0x002DD908

    // the states (names from the table)
    void State_In(); // 0x002DD0C8 入場
    void Trans_In(); // 0x002DD244 入場
    void State_Out(); // 0x002DD294 退場
    void Trans_Out(); // 0x002DD414 退場
    void State_Main(); // 0x002DD474 監視処理
    void Trans_Main(); // 0x002DD8AC 監視処理
    void State_None(); // 0x002DD470 何もしない
    void Trans_None(); // 0x002DD8A8 何もしない

    static const Info s_StateInfos[4]; // 0x00853CD8

public:
    ChangeStockRental m_Stock;                    // 0x004C
    ItemDragWindow m_Window;                      // 0x27D4
    DragIconControl m_Control;                    // 0xAC3C
    ItemSelectNameWindow m_NameWindow;            // 0xAD54
    s32 m_NameIndex;                              // 0xB244
    s32 m_PendingNameIndex;                       // 0xB248
    u16 m_ToolsInBox;                             // 0xB24C Tool: in the box at the start and not taken
    u8 _paddingB24E[2];                           // 0xB24E
    u32 m_InitStep;                               // 0xB250
    bool m_IsBusy;                                // 0xB254 the icons do not take input
};
ASSERT_OFFSET(BsMenuRentalHaniwa, m_Stock, 0x4C);
ASSERT_OFFSET(BsMenuRentalHaniwa, m_Window, 0x27D4);
ASSERT_OFFSET(BsMenuRentalHaniwa, m_Control, 0xAC3C);
ASSERT_OFFSET(BsMenuRentalHaniwa, m_NameWindow, 0xAD54);
ASSERT_OFFSET(BsMenuRentalHaniwa, m_NameIndex, 0xB244);
ASSERT_OFFSET(BsMenuRentalHaniwa, m_ToolsInBox, 0xB24C);
ASSERT_OFFSET(BsMenuRentalHaniwa, m_InitStep, 0xB250);
ASSERT_OFFSET(BsMenuRentalHaniwa, m_IsBusy, 0xB254);
ASSERT_SIZE(BsMenuRentalHaniwa, 0xB258);
