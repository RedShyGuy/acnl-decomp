#pragma once

#include "decomp.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"
#include "Sv/dSvTown.h"

class BsSkb;
namespace script {
class RenderGarden;
} // namespace script

// A new message of the bulletin board is written (a child of BsMenuBbsMgr): the software keyboard (BsSkb) edits the text of
// BsMenuBbsMgr::m_Text over the board paper; an accepted message is posted. Class name from the RTTI, the state names from
// the table, all other names are ours.
// RTTI 15BsMenuBbsEditer @ 0x008CBF08
// vtable 0x008F1338 (vptr 0x008F1340), offset_to_top 0, 25 entries
// vtable 0x008F13A4 (vptr 0x008F13AC), offset_to_top -40, 3 entries
class BsMenuBbsEditer : public ::MenuBase, public ::state::Mode<BsMenuBbsEditer>
{
public:
    static const s32 TEXT_BOX_NUM = 10;

    // (inline in the factory 0x007EF6C0)
    BsMenuBbsEditer() : m_IsShown(false), m_Unknown0x14C1(false), m_Unknown0x14C2(false), m_IsDone(false) {}
    // 0x0028677C (deleting dtor)
    virtual ~BsMenuBbsEditer(); // 0x00286824 slot 0x00
    oml::framework::Result Initialize() override; // 0x002863B4 slot 0x0C
    oml::framework::Result Finalize() override; // 0x002866F8 slot 0x18
    oml::framework::Result Calc() override; // 0x0028665C slot 0x24
    oml::framework::Result Draw() override; // 0x0028637C slot 0x30

private:
    // the date, the text and the author of the message
    void SetupMessage(); // 0x00285EA8

    // the states (names from the table)
    void State_Edit(); // 0x00285C04 作成中
    void Trans_Edit(); // 0x00285D8C 作成中
    void State_KeyboardOut(); // 0x00286040 キーボード Out
    // (armlink put it with the code of BsSkb, it falls into BsSkb::Close)
    void Trans_KeyboardOut(); // 0x0057E018 キーボード Out
    void State_End(); // 0x00285E90 終了
    void Trans_End(); // 0x00285E94 終了

    static const Info s_StateInfos[3]; // 0x00848680
    static const u32 s_TextLengths[TEXT_BOX_NUM]; // 0x00848658
    static const char* s_TextBoxNames[TEXT_BOX_NUM];

public:
    static BsMenuBbsEditer* s_pInstance;

    ::Layout m_Layout;                                  // 0x004C
    ssys::ma::lyt::ArcResAccReader m_Reader;            // 0x0198
    nw::lyt::TextBox* m_pTextBoxes[TEXT_BOX_NUM];       // 0x03E0
    script::RenderGarden* m_pTexts[TEXT_BOX_NUM];       // 0x0408
    BsSkb* m_pSkb;                                      // 0x0430
    SvBulletinBoardMessage m_Message;                   // 0x0434 the new message
    ComButton2Lyt m_Buttons;                            // 0x05E0
    bool m_IsShown;                                     // 0x14C0 the paper is drawn
    bool m_Unknown0x14C1;                               // 0x14C1 (only cleared)
    bool m_Unknown0x14C2;                               // 0x14C2 (only cleared)
    bool m_IsDone;                                      // 0x14C3 BsMenuBbsMgr stops the editor
    u8 m_TextCheck;                                     // 0x14C4 BsSkb::TextCheckResult
};
ASSERT_OFFSET(BsMenuBbsEditer, m_Reader, 0x198);
ASSERT_OFFSET(BsMenuBbsEditer, m_pTextBoxes, 0x3E0);
ASSERT_OFFSET(BsMenuBbsEditer, m_pSkb, 0x430);
ASSERT_OFFSET(BsMenuBbsEditer, m_Message, 0x434);
ASSERT_OFFSET(BsMenuBbsEditer, m_Buttons, 0x5E0);
ASSERT_OFFSET(BsMenuBbsEditer, m_IsShown, 0x14C0);
ASSERT_SIZE(BsMenuBbsEditer, 0x14C8);
