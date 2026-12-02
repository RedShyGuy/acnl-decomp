#pragma once

#include "decomp.h"
#include "Other/dMenuBase.h"
#include "script/dRenderGarden.h"
#include "sead/seadWFixedSafeString.h"
#include "state/dMode.h"
#include "Sv/dSvMail.h"

class BsMenuLetter;
class BsMenuLetterEditer;

// The manager of the letters: a letter is either read (BsMenuLetter with BsMenuMgr::m_pMail) or written (BsMenuLetterEditer
// with a new letter in m_Mail: the paper of the pocket slot and the receiver of the address window, or a copy of the letter
// of BsMenuMgr). Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 15BsMenuLetterMgr @ 0x008CBF48
// vtable 0x008F1438 (vptr 0x008F1440), offset_to_top 0, 25 entries
// vtable 0x008F14A4 (vptr 0x008F14AC), offset_to_top -40, 3 entries
class BsMenuLetterMgr : public ::MenuBase, public ::state::Mode<BsMenuLetterMgr>
{
public:
    // (inline in the factory 0x007EF7E8)
    BsMenuLetterMgr()
        : m_pLetter(NULL), m_pEditer(NULL), m_Name(32), m_Unknown0x398(false), m_IsEditDone(false),
          m_IsLetterClosed(false), m_IsEditing(false), m_TextCheck(0)
    {
    }
    // 0x002888A0 (deleting dtor)
    virtual ~BsMenuLetterMgr(); // 0x002888D4 slot 0x00
    oml::framework::Result Initialize() override; // 0x00288634 slot 0x0C
    oml::framework::Result Finalize() override; // 0x00288838 slot 0x18
    oml::framework::Result Calc() override; // 0x00288738 slot 0x24
    oml::framework::Result Draw() override; // 0x0028862C slot 0x30

    // (called by BsMenuLetterEditer) the written letter goes into the letters of the player (the paper of the pocket
    // slot is used up) and becomes the last letter / the text is emptied
    void StoreLetter(); // 0x002887C8
    void ClearText(); // 0x00288870
    // the menu is open
    static bool IsOpen(); // 0x00288888

private:
    // the states (names from the table)
    void State_Wait(); // 0x0028830C 待ち
    void Trans_Wait(); // 0x00288310 待ち
    void State_InitEdit(); // 0x0028847C 手紙作成の初期化
    void Trans_InitEdit(); // 0x002884D8 手紙作成の初期化
    void State_Edit(); // 0x00288360 手紙作成
    void Trans_Edit(); // 0x00288458 手紙作成
    void State_InitLetter(); // 0x00288410 手紙の初期化
    void Trans_InitLetter(); // 0x00288470 手紙の初期化
    void State_Letter(); // 0x00288314 手紙
    void Trans_Letter(); // 0x0028835C 手紙
    void State_End(); // 0x00288304 終了
    void Trans_End(); // 0x00288308 終了

    static const Info s_StateInfos[6]; // 0x0084BC60

public:
    static BsMenuLetterMgr* s_pInstance;

    oml::framework::Process* m_pLetter;     // 0x04C BsMenuLetter
    BsMenuLetterEditer* m_pEditer;          // 0x050
    script::RenderGarden m_Name;            // 0x054
    SvMail m_Mail;                          // 0x118 the written letter
    bool m_Unknown0x398;                    // 0x398 (only cleared)
    s8 m_IsEditDone;                        // 0x399 the editor has ended
    bool m_IsLetterClosed;                  // 0x39A BsMenuLetter has gone out
    bool m_IsEditing;                       // 0x39B
    sead::WFixedSafeString<197> m_Text;     // 0x39C
    u8 m_TextCheck;                         // 0x534 BsSkb::TextCheckResult
};
ASSERT_OFFSET(BsMenuLetterMgr, m_pLetter, 0x4C);
ASSERT_OFFSET(BsMenuLetterMgr, m_Name, 0x54);
ASSERT_OFFSET(BsMenuLetterMgr, m_Mail, 0x118);
ASSERT_OFFSET(BsMenuLetterMgr, m_IsLetterClosed, 0x39A);
ASSERT_OFFSET(BsMenuLetterMgr, m_Text, 0x39C);
ASSERT_OFFSET(BsMenuLetterMgr, m_TextCheck, 0x534);
ASSERT_SIZE(BsMenuLetterMgr, 0x538);
