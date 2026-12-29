#pragma once

#include "decomp.h"
#include "Letter/dLetterDragWindowBase.h"
#include "Other/dDragIconGroup.h"
#include "Other/dPartsDragIconNode.h"
#include "state/dMode.h"

// The letters of the item window (item_scrn_ltr: the letters 20..29 of the mailbox of the player, opened and closed by
// the letterbox button B_btn of index 19). Class name from the RTTI, the state names from the table, all other names are
// ours.
// RTTI 20LetterDragItemWindow @ 0x008CCB94
// vtable 0x008F585C (vptr 0x008F5864), offset_to_top 0, 7 entries
// vtable 0x008F5880 (vptr 0x008F5888), offset_to_top -8508, 3 entries
class LetterDragItemWindow : public ::LetterDragWindowBase, public ::state::Mode<LetterDragItemWindow>
{
public:
    // the slot of the letterbox button
    static const s32 BUTTON_SLOT = 19;

    LetterDragItemWindow(); // 0x0031FA6C
    bool Setup(ssys::ma::lyt::ArcResAccReader* reader); // 0x0031F590 slot 0x04
    void Update(); // 0x0031F7B0 slot 0x08
    // (armlink removed the tail call: falls into LetterDragWindowBase::Finalize)
    void Finalize(); // 0x00320A18 slot 0x10
    // 0x0031FB38 (deleting dtor)
    // 0x0031FB38 (deleting dtor)
    // 0x00778C68 (thunk)
    // 0x00778C50 (deleting thunk)
    virtual ~LetterDragItemWindow() // 0x0031FB48 slot 0x14
    {
        // (only the members are destroyed)
    }

    // the letters come in / go out
    void RequestOpen(); // 0x0031F790
    void RequestClose(); // 0x0031F8A8
    // whether the window is busy (not waiting)
    bool IsBusy(); // 0x0031F84C
    // the letters are shown at once (the item window comes in with them)
    void ShowOpen(); // 0x0031F9D4

private:
    // the letterbox button
    void SetupButton(ssys::ma::lyt::ArcResAccReader* reader); // 0x0031F8C8

    // the states (names from the table)
    void State_Open(); // 0x0031F3B8 手紙選択IN
    void Trans_Open(); // 0x0031F430 手紙選択IN
    void State_Close(); // 0x0031F4A4 手紙選択OUT
    void Trans_Close(); // 0x0031F4F8 手紙選択OUT
    void State_Wait(); // 0x0031F588 待機処理
    void Trans_Wait(); // 0x0031F58C 待機処理

    static const Info s_StateInfos[3]; // 0x0087A580

public:
    ssys::ma::lyt::Animation m_InAnim;     // 0x2160 item_scrn_ltr_in
    ssys::ma::lyt::Animation m_OutAnim;    // 0x2188 item_scrn_ltr_out
    ssys::ma::lyt::Animation m_KindAnim;   // 0x21B0 item_scrn_ltr_kind (frame 1: open)
    PartsDragIconNode m_Button;            // 0x21D8 B_btn (the letterbox)
    DragIconGroup m_ButtonGroup;           // 0x2308
    bool m_IsOpen;                         // 0x2448 the letters are shown
};
ASSERT_OFFSET(LetterDragItemWindow, m_InAnim, 0x2160);
ASSERT_OFFSET(LetterDragItemWindow, m_Button, 0x21D8);
ASSERT_OFFSET(LetterDragItemWindow, m_ButtonGroup, 0x2308);
ASSERT_OFFSET(LetterDragItemWindow, m_IsOpen, 0x2448);
ASSERT_SIZE(LetterDragItemWindow, 0x244C);
