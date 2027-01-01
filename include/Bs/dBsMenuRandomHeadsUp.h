#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Other/dLayout.h"
#include "script/dRenderRubySet.h"
#include "sead/seadRandom.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The tips while waiting for a random match (Layout/warning/warning.arc, warning_00): a title and a text of
// SYS_2D_Rndmatch(_Title) that change after a while to a random other one (the random numbers are seeded with the day of
// the game). Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 19BsMenuRandomHeadsUp @ 0x008CC98C
// vtable 0x008F4E90 (vptr 0x008F4E98), offset_to_top 0, 16 entries
// vtable 0x008F4ED8 (vptr 0x008F4EE0), offset_to_top -20, 3 entries
class BsMenuRandomHeadsUp : public ::Base, public ::state::Mode<BsMenuRandomHeadsUp>
{
public:
    // sead::Random with the constructor that takes the seed (inline in the original; ours, as long as the one of
    // sead/seadRandom.h has none)
    struct Random : public sead::Random
    {
        Random(u32 seed) { init(seed); }
    };

    // (inlined in Create<BsMenuRandomHeadsUp> 0x007F1884)
    BsMenuRandomHeadsUp() : m_Title(128, 64), m_Message(450, 120), m_Random(0), m_Timer(0), m_Index(0) {}
    ~BsMenuRandomHeadsUp(); // 0x002F3914 slot 0x00
    // 0x002F38C0 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize(); // 0x002F3518 slot 0x0C
    oml::framework::Result Finalize(); // 0x002F3878 slot 0x18
    oml::framework::Result Calc(); // 0x002F37DC slot 0x24
    oml::framework::Result Draw(); // 0x002F34F8 slot 0x30

private:
    // the title and the text of m_Index
    void UpdateTexts(); // 0x002F30F4

    // the states (names from the table)
    void State_FirstMessage(); // 0x002F34BC 最初のメッセージ
    void Trans_FirstMessage(); // 0x002F34EC 最初のメッセージ
    void State_TextOut(); // 0x002F3380 テキストアウト
    void Trans_TextOut(); // 0x002F3434 テキストアウト
    void State_TextIn(); // 0x002F32C8 テキストイン
    void Trans_TextIn(); // 0x002F3334 テキストイン
    void State_NextMessage(); // 0x002F3480 次のメッセージ
    void Trans_NextMessage(); // 0x002F34B0 次のメッセージ

    static const Info s_StateInfos[4]; // 0x00853A80

public:
    static BsMenuRandomHeadsUp* s_pInstance; // 0x0095101C

    ssys::ma::lyt::ArcResAccReader m_Reader;    // 0x038 Layout/warning/warning.arc
    ::Layout m_Layout;                          // 0x280 warning_00
    ssys::ma::lyt::Animation m_InAnim;          // 0x3CC warning_00_text_in
    ssys::ma::lyt::Animation m_OutAnim;         // 0x3F4 warning_00_text_out
    script::RenderRubySet m_Title;              // 0x41C T_header_00
    script::RenderRubySet m_Message;            // 0x51C T_msg_00_W
    Random m_Random;                            // 0x61C
    s32 m_Timer;                                // 0x62C frames until the next message
    s32 m_Index;                                // 0x630 the message (0..5)
};
ASSERT_OFFSET(BsMenuRandomHeadsUp, m_Reader, 0x38);
ASSERT_OFFSET(BsMenuRandomHeadsUp, m_Layout, 0x280);
ASSERT_OFFSET(BsMenuRandomHeadsUp, m_Title, 0x41C);
ASSERT_OFFSET(BsMenuRandomHeadsUp, m_Random, 0x61C);
ASSERT_SIZE(BsMenuRandomHeadsUp, 0x634);
