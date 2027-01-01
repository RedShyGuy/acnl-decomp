#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Item/dResLoader.h"
#include "Item/item_Api.h"
#include "lyt/dTextAreaMail.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "Other/dComButton1Lyt.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "script/dRenderGarden.h"
#include "Sound/dSoundMelodyPlayerBase.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

struct SvMail;

// The type of BsMenuLetter::m_Text: lyt::LetterText behind four empty classes (names are ours). Nothing is known about such
// classes: they add no code, but the factory 0x007ED830 only gets the registers of the original (the order of the two
// vtable pointers of Control1Button) with four more inline constructors in front of m_Buttons.
template <s32 N>
class BsMenuLetterText : public BsMenuLetterText<N - 1>
{
public:
    BsMenuLetterText() {}
};
template <>
class BsMenuLetterText<0> : public lyt::LetterText
{
public:
    BsMenuLetterText() {}
};

// The letter that is read (BsMenuMgr::m_pMail): the paper as a texture of its own, the lines of the text and the button
// that closes it. A letter with a melody (the paper of item::KIND_MELODY_PAPER) has a second layout with a button that
// plays its melody. Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 12BsMenuLetter @ 0x008CB56C
// vtable 0x008EE180 (vptr 0x008EE188), offset_to_top 0, 25 entries
// vtable 0x008EE1EC (vptr 0x008EE1F4), offset_to_top -40, 3 entries
class BsMenuLetter : public ::MenuBase, public ::state::Mode<BsMenuLetter>
{
public:
    // the text boxes of the letter: the header, the six lines of the body and the footer
    static const s32 TEXT_BOX_NUM = 8;

    // (inline in the factory 0x007ED830)
    BsMenuLetter()
        : m_PaperTexture(NULL),
          m_HeaderText(33), m_LineText0(53), m_LineText1(53), m_LineText2(53), m_LineText3(53), m_LineText4(53),
          m_LineText5(53), m_FooterText(33),
          m_PaperKind(item::KIND_PAPER), m_IsMelodyStarted(false), m_IsPlayerBusy(false), m_IsMelodyRequested(false)
    {
    }
    // 0x001FCB54 (deleting dtor)
    // 0x001FCB54 (deleting dtor)
    // 0x00777144 (thunk)
    // 0x00777130 (deleting thunk)
    virtual ~BsMenuLetter() // 0x001FCB64 slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x001FBDAC slot 0x0C
    oml::framework::Result Finalize(); // 0x001FC400 slot 0x18
    oml::framework::Result Calc(); // 0x001FC33C slot 0x24
    oml::framework::Result Draw(); // 0x001FBD80 slot 0x30
    void OnClose(); // 0x001FB344 slot 0x44

private:
    // the text boxes and the texts of the letter
    void SetupTexts(); // 0x001FC484
    void SetPlayerBusy(bool isBusy)
    {
        m_IsPlayerBusy = isBusy;
        m_PlayerControl.SetFlags(ButtonActionControl::DISABLED, isBusy);
    }
    // the paper of the letter as a texture of its own, the lines of the letter and the color of the lines
    void SetupPaper(SvMail* mail); // 0x001FC600

    // the states (names from the table)
    void State_WindowIn(); // 0x001FB5EC window in
    void Trans_WindowIn(); // 0x001FB71C window in
    void State_ButtonIn(); // 0x001FB57C button in
    // (armlink put it with the code of ControlButtonBase)
    void Trans_ButtonIn(); // 0x002CD8F8 button in
    void State_WindowOut(); // 0x001FB840 window out
    void Trans_WindowOut(); // 0x001FB9A4 window out
    void State_ButtonOut(); // 0x001FB80C button out
    // (armlink put it with the code of ControlButtonBase, it falls into ControlButtonBase::StartOut)
    void Trans_ButtonOut(); // 0x002CD8CC button out
    void State_Main(); // 0x001FBA84 処理待ち
    void Trans_Main(); // 0x001FBB70 処理待ち
    void State_Wait(); // 0x001FB360 待機
    void Trans_Wait(); // 0x001FB414 待機
    void State_MelodyPrepare(); // 0x001FBCDC メロディ準備
    void Trans_MelodyPrepare(); // 0x001FBD7C メロディ準備
    void State_Melody(); // 0x001FB418 メロディ
    void Trans_Melody(); // 0x001FB4B0 メロディ
    void State_PlayerOut(); // 0x001FBC5C メロディ再生ボタンout
    void Trans_PlayerOut(); // 0x001FBD08 メロディ再生ボタンout

    static const Info s_StateInfos[9]; // 0x0084BAF0
    static const char* s_TextBoxNames[TEXT_BOX_NUM];

public:
    ::Layout m_Layout;                              // 0x004C ltr_base
    ::Layout m_PlayerLayout;                        // 0x0198 mld_ply (the melody button)
    ssys::ma::lyt::ArcResAccReader m_Reader;        // 0x02E4 Layout/Letter/ltr.arc
    ssys::ma::lyt::Animation m_BaseInAnim;          // 0x052C ltr_base_in
    ssys::ma::lyt::Animation m_BaseOutAnim;         // 0x0554 ltr_base_out
    ssys::ma::lyt::Animation m_ColorAnim;           // 0x057C ltr_base_color (the color of the lines)
    ssys::ma::lyt::Animation m_PlayerInAnim;        // 0x05A4 mld_ply_in
    ssys::ma::lyt::Animation m_PlayerOutAnim;       // 0x05CC mld_ply_out
    ssys::ma::lyt::Animation m_PlayerNgAnim;        // 0x05F4 mld_ply_ng (frame 0: the button cannot be chosen)
    nw::lyt::TextBox* m_pTextBoxes[TEXT_BOX_NUM];   // 0x061C
    BsMenuLetterText<3> m_Text;                     // 0x063C
    nw::gfx::res::ResImageTexture m_PaperTexture;   // 0x0A0C
    ButtonActionControl m_PlayerControl;            // 0x0A10
    ButtonActionNode m_PlayerButton;                // 0x0AF4 B_btn_00 of mld_ply
    // the texts of the text boxes (single members: the original constructs and destroys each one by itself)
    script::RenderGarden m_HeaderText;                // 0x0BD4 T_Hedder_00
    script::RenderGarden m_LineText0;                 // 0x0C98 T_Hnbn_00
    script::RenderGarden m_LineText1;                 // 0x0D5C T_Hnbn_01
    script::RenderGarden m_LineText2;                 // 0x0E20 T_Hnbn_02
    script::RenderGarden m_LineText3;                 // 0x0EE4 T_Hnbn_03
    script::RenderGarden m_LineText4;                 // 0x0FA8 T_Hnbn_04
    script::RenderGarden m_LineText5;                 // 0x106C T_Hnbn_05
    script::RenderGarden m_FooterText;                // 0x1130 T_Footer_00
    ComButton1Lyt m_Buttons;                        // 0x11F4
    item::ResLoader m_PaperLoader;                  // 0x1BBC
    u8 m_PaperKind;                                 // 0x1CD0 item::KIND_PAPER or item::KIND_MELODY_PAPER
    SoundMelody m_Melody;                           // 0x1CD1
    bool m_IsMelodyStarted;                         // 0x1CE1
    bool m_IsPlayerBusy;                            // 0x1CE2 the melody button does not take input
    bool m_IsMelodyRequested;                       // 0x1CE3
};
ASSERT_OFFSET(BsMenuLetter, m_Layout, 0x4C);
ASSERT_OFFSET(BsMenuLetter, m_Reader, 0x2E4);
ASSERT_OFFSET(BsMenuLetter, m_PlayerNgAnim, 0x5F4);
ASSERT_OFFSET(BsMenuLetter, m_pTextBoxes, 0x61C);
ASSERT_OFFSET(BsMenuLetter, m_Text, 0x63C);
ASSERT_OFFSET(BsMenuLetter, m_PaperTexture, 0xA0C);
ASSERT_OFFSET(BsMenuLetter, m_PlayerControl, 0xA10);
ASSERT_OFFSET(BsMenuLetter, m_PlayerButton, 0xAF4);
ASSERT_OFFSET(BsMenuLetter, m_HeaderText, 0xBD4);
ASSERT_OFFSET(BsMenuLetter, m_FooterText, 0x1130);
ASSERT_OFFSET(BsMenuLetter, m_Buttons, 0x11F4);
ASSERT_OFFSET(BsMenuLetter, m_PaperLoader, 0x1BBC);
ASSERT_OFFSET(BsMenuLetter, m_PaperKind, 0x1CD0);
ASSERT_OFFSET(BsMenuLetter, m_IsMelodyRequested, 0x1CE3);
ASSERT_SIZE(BsMenuLetter, 0x1CE4);
