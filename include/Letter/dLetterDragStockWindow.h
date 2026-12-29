#pragma once

#include "decomp.h"
#include "Letter/dLetterDragWindowBase.h"
#include "state/dMode.h"

// The letters of the letter stock menu BsMenuLetterStock (ltr_win; its constructor and states are embedded in the code of
// that menu). Class name from the RTTI, all other names are ours.
// RTTI 21LetterDragStockWindow @ 0x008CCCF8
// vtable 0x008F6358 (vptr 0x008F6360), offset_to_top 0, 7 entries
// vtable 0x008F637C (vptr 0x008F6384), offset_to_top -8508, 3 entries
class LetterDragStockWindow : public ::LetterDragWindowBase, public ::state::Mode<LetterDragStockWindow>
{
public:
    // (inline in the constructor of BsMenuLetterStock)
    LetterDragStockWindow()
    {
        m_pLayoutName = "ltr_win";
        m_pButtonName = "B_ltr";
        m_FirstSlot = 0;
    }
    // (all letters accept drops)
    bool Setup(ssys::ma::lyt::ArcResAccReader* reader); // 0x00328C7C slot 0x04
    void Update(); // 0x00328DE4 slot 0x08
    void Draw(); // 0x00328C5C slot 0x0C
    // 0x00328E80 (deleting dtor)
    // 0x00328E80 (deleting dtor)
    // 0x00778CC0 (thunk)
    // 0x00778CA8 (deleting thunk)
    virtual ~LetterDragStockWindow() // 0x00328E90 slot 0x14
    {
        // (only the members are destroyed)
    }

    // the window comes in / goes out (called by BsMenuLetterStock)
    void StartIn() { Change(&LetterDragStockWindow::State_In); }
    void StartOut() { Change(&LetterDragStockWindow::State_Out); }

    // the states (names from the table)
    void State_None(); // 0x00328C54 何もしない
    void Trans_None(); // 0x00328C58 何もしない
    void State_In(); // 0x00328B2C 入場
    void Trans_In(); // 0x00328B88 入場
    void State_Out(); // 0x00328BC0 退場
    void Trans_Out(); // 0x00328C1C 退場

    static const Info s_StateInfos[3]; // 0x0084BD48

    ssys::ma::lyt::Animation m_InAnim;    // 0x2160 ltr_win_in
    ssys::ma::lyt::Animation m_OutAnim;   // 0x2188 ltr_win_out
};
ASSERT_OFFSET(LetterDragStockWindow, m_InAnim, 0x2160);
ASSERT_SIZE(LetterDragStockWindow, 0x21B0);
