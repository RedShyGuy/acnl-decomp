#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "lyt/dTextAreaMail.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "script/dWordFix.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

class BsSkb;

// The letter is written (a child of BsMenuLetterMgr): the software keyboard (BsSkb) edits the text of
// BsMenuLetterMgr::m_Text; a letter on melody paper has a button that opens the melody input. Class name from the RTTI,
// the state names from the table, all other names are ours.
// RTTI 18BsMenuLetterEditer @ 0x008CC780
// vtable 0x008F42CC (vptr 0x008F42D4), offset_to_top 0, 25 entries
// vtable 0x008F4338 (vptr 0x008F4340), offset_to_top -40, 3 entries
class BsMenuLetterEditer : public ::MenuBase, public ::state::Mode<BsMenuLetterEditer>
{
public:
    // (inline in the factory 0x007F10A8)
    BsMenuLetterEditer()
        : m_pSkb(NULL), m_IsDone(false), m_HasMelody(false), m_IsIdle(false), m_IsAnimating(false), m_IsIn(false),
          m_TextCheck(0)
    {
    }
    // 0x002DB0C0 (deleting dtor)
    virtual ~BsMenuLetterEditer(); // 0x002DB138 slot 0x00
    oml::framework::Result Initialize() override; // 0x002DAD44 slot 0x0C
    oml::framework::Result Finalize() override; // 0x002DB0A0 slot 0x18
    oml::framework::Result Calc() override; // 0x002DAFF8 slot 0x24
    oml::framework::Result Draw() override; // 0x002DAD18 slot 0x30

    // (called by BsSkb) the melody button comes in / goes out
    void StartMelodyButtonIn(); // 0x002DA908
    void StartMelodyButtonOut(); // 0x002DA978

private:
    // the keyboard parameters and the text of the letter
    void SetupKeyboard(); // 0x002DA718
    // the animation of the melody button
    void UpdateMelodyButton(); // 0x002DA9F0

    // the states (names from the table)
    void State_Edit(); // 0x002DA598 作成中
    void Trans_Edit(); // 0x002DA6A0 作成中
    void State_KeyboardOut(); // 0x002DAB10 キーボード Out
    void Trans_KeyboardOut(); // 0x002DAC58 キーボード Out
    void State_OpenMelody(); // 0x002DAAE0 メロディの生成
    void Trans_OpenMelody(); // 0x002DAB0C メロディの生成
    void State_Melody(); // 0x002DA8C8 メロディ
    void Trans_Melody(); // 0x002DA904 メロディ
    void State_End(); // 0x002DA8C4 終了
    void Trans_End(); // 0x002DA8F8 終了

    static const Info s_StateInfos[5]; // 0x0084BBCC

public:
    BsSkb* m_pSkb;                                  // 0x04C
    ::Layout m_Layout;                              // 0x050 ltr_mldy
    ssys::ma::lyt::ArcResAccReader m_Reader;        // 0x19C Layout/Letter/ltr.arc
    ssys::ma::lyt::Animation m_InAnim;              // 0x3E4 ltr_mldy_in
    ssys::ma::lyt::Animation m_OutAnim;             // 0x40C ltr_mldy_out
    lyt::TextCheck m_TextChecker;                   // 0x434 (only constructed)
    script::WordFix<193> m_Word;                    // 0x444 (only constructed)
    ButtonActionControl m_Control;                  // 0x5E0
    ButtonActionNode m_MelodyButton;                // 0x6C4 B_mld_btn
    bool m_IsDone;                                  // 0x7A4 BsMenuLetterMgr stops the editor
    bool m_HasMelody;                               // 0x7A5 the letter is on melody paper
    bool m_IsIdle;                                  // 0x7A6 the melody button is not animated
    bool m_IsAnimating;                             // 0x7A7
    bool m_IsIn;                                    // 0x7A8 the button comes in (else it goes out)
    u8 m_TextCheck;                                 // 0x7A9 BsMenuLetterMgr::m_TextCheck
};
ASSERT_OFFSET(BsMenuLetterEditer, m_Layout, 0x50);
ASSERT_OFFSET(BsMenuLetterEditer, m_Reader, 0x19C);
ASSERT_OFFSET(BsMenuLetterEditer, m_InAnim, 0x3E4);
ASSERT_OFFSET(BsMenuLetterEditer, m_TextChecker, 0x434);
ASSERT_OFFSET(BsMenuLetterEditer, m_Word, 0x444);
ASSERT_OFFSET(BsMenuLetterEditer, m_Control, 0x5E0);
ASSERT_OFFSET(BsMenuLetterEditer, m_MelodyButton, 0x6C4);
ASSERT_OFFSET(BsMenuLetterEditer, m_IsDone, 0x7A4);
ASSERT_SIZE(BsMenuLetterEditer, 0x7AC);
