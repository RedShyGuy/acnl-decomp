#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

struct SvPlayerInventory;

// (game code; names after the addresses)
// the bells are given to the public works project (the object of Func30CEDC)
void Func6A5CC4(void* project, u32 bells); // 0x006A5CC4
// an entry of a table of 16 bytes (0x0087A674; its word at +12 is a count of an initiative)
const u32* Func29BE48(s32 index); // 0x0029BE48
// the bells the wallet can still take (the second argument is 0 here)
u32 Func71E7F0(const SvPlayerInventory* inventory, u32 arg); // 0x0071E7F0

// The window of the ATM (Layout/atm/atm_win.arc): three lines of a text with a number of bells (the bells on hand, the
// input and the result), for the kinds of the ATM menu: deposit, withdrawal, the loan, the donation to the public works
// and the coupons; Apply makes the transaction. Class name from the RTTI, the state names from the table, all other
// names are ours.
// RTTI 9AtmWindow @ 0x008CD5C0
// vtable 0x008F9F8C (vptr 0x008F9F94), offset_to_top 0, 3 entries
class AtmWindow : public ::state::Mode<AtmWindow>
{
public:
    // the kinds (the argument of the ATM menu)
    enum Kind
    {
        KIND_DEPOSIT = 55,
        KIND_WITHDRAWAL = 56,
        KIND_LOAN = 57,
        KIND_DONATION = 58,
        KIND_COUPONS = 59,
        KIND_60 = 60, // (the texts are empty in English)
    };
    static const s32 KIND_NUM = 6;
    static const s32 LINE_NUM = 3;

    // (inline in the owner)
    AtmWindow()
        : m_Messages{21, 21, 21}, m_Numbers{12, 12, 12}, m_Units{16, 16, 16}, m_Kind(0), m_IsSetup(false), m_Wallet(0),
          m_Input(0), m_Max(0), m_Value(0)
    {
    }
    // 0x006CEE90 (deleting dtor)
    virtual ~AtmWindow(); // 0x006CEF18 slot 0x00

    // the transaction of the kind with m_Input
    void Apply(); // 0x006CDBA8
    // the input changed (the numbers follow)
    void SetInput(u32 input); // 0x006CDE94
    void Draw(); // 0x006CE2EC
    // the layout and the texts of the kind (once)
    bool Setup(u8 kind); // 0x006CE308
    bool Finalize(); // 0x006CE4C0
    void Update(); // 0x006CE4E0
    bool ReadArchive(); // 0x006CE568
    // the window comes in / goes out (while it waits)
    void StartIn(); // 0x006CEDE8
    void StartOut(); // 0x006CEE3C
    // the window is coming in or going out (copy in the common area)
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsBusy() const // 0x0077004C
    {
        return (GetState() == &AtmWindow::State_Out) | (GetState() == &AtmWindow::State_In);
    }

private:
    // the numbers of the three lines
    void UpdateNumbers(); // 0x006CDEC4
    // the texts, the color and the values of the kind
    void SetupTexts(); // 0x006CE58C

    // the states (names from the table)
    void State_Wait(); // 0x006CDE8C 待機 (waiting)
    void Trans_Wait(); // 0x006CDE90 待機
    void State_In(); // 0x006CE15C In
    void Trans_In(); // 0x006CE1D0 In
    void State_Out(); // 0x006CE224 Out
    void Trans_Out(); // 0x006CE298 Out

    static const Info s_StateInfos[3]; // 0x00846298

public:
    // the animations of the color of each kind
    static const char* s_ColorAnimNames[KIND_NUM]; // 0x0094F41C
    // the texts of the three lines of each kind (SYS_2D_UI)
    static const u16 s_LineLabels[LINE_NUM][KIND_NUM]; // 0x008462D4

    ssys::ma::lyt::ArcResAccReader m_Reader;        // 0x024 Layout/atm/atm_win.arc
    ::Layout m_Layout;                              // 0x26C atm_win
    ssys::ma::lyt::Animation m_InAnim;              // 0x3B8 atm_win_in
    ssys::ma::lyt::Animation m_OutAnim;             // 0x3E0 atm_win_out
    ssys::ma::lyt::Animation m_ColorAnim;           // 0x408 atm_win_Clr_* (B00_txt_color)
    script::RenderGarden m_Messages[LINE_NUM];      // 0x430 T_msg_nn / S_msg_nn
    script::RenderGarden m_Numbers[LINE_NUM];       // 0x67C T_9keta_nn
    script::RenderGarden m_Units[LINE_NUM];         // 0x8C8 T_bel_nn
    u8 m_Kind;                                      // 0xB14 Kind
    bool m_IsSetup;                                 // 0xB15
    u8 _paddingB16[2];                              // 0xB16
    u32 m_Wallet;                                   // 0xB18 the bells on hand
    u32 m_Input;                                    // 0xB1C
    u32 m_Max;                                      // 0xB20 the largest input
    u32 m_Value;                                    // 0xB24 the balance, the loan, the goal or the coupons
};
ASSERT_OFFSET(AtmWindow, m_Reader, 0x24);
ASSERT_OFFSET(AtmWindow, m_ColorAnim, 0x408);
ASSERT_OFFSET(AtmWindow, m_Messages, 0x430);
ASSERT_OFFSET(AtmWindow, m_Numbers, 0x67C);
ASSERT_OFFSET(AtmWindow, m_Units, 0x8C8);
ASSERT_OFFSET(AtmWindow, m_Kind, 0xB14);
ASSERT_OFFSET(AtmWindow, m_Value, 0xB24);
ASSERT_SIZE(AtmWindow, 0xB28);
