#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAcc.h"
#include "state/dMode.h"

class ComButton1Lyt;

// The darkened screen with one button (cmn_btn_mask.bclyt from the archive of the common buttons): the item menu
// shows it while an item is looked at (the button closes it). Class name from the RTTI, the state names from the
// table, all other names are ours.
// RTTI 10BlackToBtn @ 0x008CAF54
// vtable 0x008EBCD0 (vptr 0x008EBCD8), offset_to_top 0, 3 entries
class BlackToBtn : public ::state::Mode<BlackToBtn>
{
public:
    BlackToBtn(); // 0x0018F540
    // 0x0018F5AC (deleting dtor)
    virtual ~BlackToBtn(); // 0x0018F5E4 slot 0x00

    // builds the layout and the button with the text msgId of SYS_2D_UI (a Sys2DUiLabel)
    bool Setup(u32 msgId); // 0x0018F1C0
    // the mask and the button come in / go out
    void Open(); // 0x0018EF64
    void Close(); // 0x0018F068
    // the button is deleted
    void Finalize(); // 0x0018F4AC
    void Draw(); // 0x0018F18C
    // whether the button waits for its input
    bool IsChecking() const; // 0x0018F4F0
    // whether the archive of the button is read (true without a button)
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsReady(); // 0x0070B2A8
    // the button can be pressed (a nop at the end falls into ControlButtonBase::SetButtonInactive)
    DECOMP_EMIT_COPY DECOMP_NOINLINE void EnableButton(); // 0x002CD1A0
    // the button and the states (armlink placed it in front of ssys::ma::lyt::Layout::Animate, into which it falls)
    void Update(); // 0x0056964C

private:
    // the states (names from the table)
    void State_In(); // 0x0018EF84 インアニメ
    void Trans_In(); // 0x0018F000 インアニメ
    void State_Out(); // 0x0018F080 アウトアニメ
    void Trans_Out(); // 0x0018F0F0 アウトアニメ
    void State_Wait(); // 0x0018F144 待機
    void State_Check(); // 0x0018F148 ボタンチェック
    void Trans_Wait(); // 0x0018F184 待機
    void Trans_Check(); // 0x0018F188 ボタンチェック

    static const Info s_StateInfos[4]; // 0x00846F60

public:
    ::Layout m_Layout;                   // 0x024 cmn_btn_mask.bclyt
    ssys::ma::lyt::ArcResAcc m_ResAcc;   // 0x170
    ssys::ma::lyt::Animation m_InAnim;   // 0x2C8 cmn_btn_mask_in
    ssys::ma::lyt::Animation m_OutAnim;  // 0x2F0 cmn_btn_mask_out
    ComButton1Lyt* m_pButton;            // 0x318
    u8 m_IsShown;                        // 0x31C from Open until the out animation is done
    u8 m_IsDecided;                      // 0x31D the button was pressed
};
ASSERT_OFFSET(BlackToBtn, m_Layout, 0x24);
ASSERT_OFFSET(BlackToBtn, m_ResAcc, 0x170);
ASSERT_OFFSET(BlackToBtn, m_InAnim, 0x2C8);
ASSERT_OFFSET(BlackToBtn, m_pButton, 0x318);
ASSERT_SIZE(BlackToBtn, 0x320);
