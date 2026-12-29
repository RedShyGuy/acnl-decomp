#pragma once

#include "decomp.h"
#include "Button/dButtonActionCstmNode.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dLayout.h"
#include "Other/dMelodyIcon.h"
#include "Other/dMenuBase.h"
#include "script/dWordFix.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMelodyPlayerBase.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The editor of the town tune (Layout/melody/melody.arc; BsMenuMgr::MENU_MELODY_0) and of the melody of a letter
// (MENU_MELODY_1, the melody of BsMenuLetterMgr::m_Mail): 16 icons (MelodyIcon) on mld_scrn that are dragged up and down,
// the play button of mld_ply and the buttons quit (back for a letter) / confirm. Confirm keeps a changed melody
// (BsMenuMgr::s_IsMelodyChanged). Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 12BsMenuMelody @ 0x008CB58C
// vtable 0x008EE200 (vptr 0x008EE208), offset_to_top 0, 25 entries
// vtable 0x008EE26C (vptr 0x008EE274), offset_to_top -40, 3 entries
class BsMenuMelody : public ::MenuBase, public ::state::Mode<BsMenuMelody>
{
public:
    static const u32 ICON_NUM = SoundMelodyPlayerBase::NOTE_NUM;
    // the index of the play button in the button control
    static const u8 BUTTON_PLAY = 100;

    BsMenuMelody(); // 0x001FE0BC (name after the RTTI)
    // 0x001FE240 slot 0x00 (name after the RTTI)
    // 0x001FE230 (deleting dtor)
    // 0x00777168 (thunk)
    // 0x00777154 (deleting thunk)
    ~BsMenuMelody()
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x001FD6FC slot 0x0C
    oml::framework::Result Finalize(); // 0x001FDE88 slot 0x18
    oml::framework::Result Calc(); // 0x001FDD90 slot 0x24
    oml::framework::Result Draw(); // 0x001FD6D0 slot 0x30

    // the labels (SYS_2D_UI) of the names of the positions (-1: none)
    static const s32 s_PositionLabels[MelodyIcon::POSITION_NUM]; // 0x0084C440
    // the note of the town tune of a position of an icon (SoundMelody) and the other way round
    static const u8 s_PositionToNote[MelodyIcon::POSITION_NUM]; // 0x0084C480
    static const u8 s_NoteToPosition[SoundMelodyPlayerBase::NOTE_NUM]; // 0x0084C490

private:
    // the icons follow the touch: a touched icon is picked up, moved by its drag and put down on the release
    void UpdateTouch(); // 0x001FCCA4
    // the animations of both layouts and the transforms of the icons
    void InitializeAnimations(); // 0x001FD028

    // the states (names from the table)
    void State_WindowIn(); // 0x001FD4C8 村メロ編集ウィンドウの入場
    void Trans_WindowIn(); // 0x001FD55C 村メロ編集ウィンドウの入場
    void State_ButtonIn(); // 0x001FD44C 汎用ボタンの入場
    void Trans_ButtonIn(); // 0x001FD518 汎用ボタンの入場
    void State_ButtonOut(); // 0x001FD59C 汎用ボタンの退場
    void Trans_ButtonOut(); // 0x001FD660 汎用ボタンの退場
    void State_WindowOut(); // 0x001FD608 村メロ編集ウィンドウの退場
    void Trans_WindowOut(); // 0x001FD6A4 村メロ編集ウィンドウの退場
    void State_Play(); // 0x001FD1B8 再生
    void Trans_Play(); // 0x001FD3E0 再生
    void State_Wait(); // 0x001FD35C アクション待機処理
    void Trans_Wait(); // 0x001FD448 アクション待機処理

    static const Info s_StateInfos[6]; // 0x0084C4A0

public:
    ssys::ma::lyt::ArcResAccReader m_Reader;            // 0x004C Layout/melody/melody.arc
    ::Layout m_Layout;                                  // 0x0294 mld_scrn (lower screen)
    ::Layout m_PlayLayout;                              // 0x03E0 mld_ply on N_btn_pos_00
    MelodyIcon m_Icons[ICON_NUM];                       // 0x052C
    s32 m_TouchedIcon;                                  // 0x42EC the dragged icon / the icon that sings (-1: none)
    ssys::ma::lyt::Animation m_KindAnim;                // 0x42F0 the transforms of the icons: mld_icn_kind
    ssys::ma::lyt::Animation m_ColorAnim;               // 0x4318 mld_icn_color
    ssys::ma::lyt::Animation m_TouchAnim;               // 0x4340 mld_icn_touch
    ssys::ma::lyt::Animation m_SelectAnim;              // 0x4368 mld_icn_select
    ssys::ma::lyt::Animation m_InAnim;                  // 0x4390 mld_scrn_in
    ssys::ma::lyt::Animation m_OutAnim;                 // 0x43B8 mld_scrn_out
    ssys::ma::lyt::Animation m_PlayInAnim;              // 0x43E0 mld_ply_in
    ssys::ma::lyt::Animation m_PlayOutAnim;             // 0x4408 mld_ply_out
    ButtonActionCstmNode m_PlayButton;                  // 0x4430 B_btn_00 of mld_ply
    ComButton2Lyt m_Button;                             // 0x4510 quit (back) / confirm
    u8 m_IsPlayStarted;                                 // 0x53F0 the first note of the tune sounded
    u8 m_IsLetter;                                      // 0x53F1 the melody of a letter (MENU_MELODY_1)
    u8 _padding53F2[2];                                 // 0x53F2
    u32 m_InitStep;                                     // 0x53F4
    u32 m_Unknown0x53F8;                                // 0x53F8 (never used)
    SeID m_PlaySound;                                   // 0x53FC
    script::WordFix<4> m_PositionNames[MelodyIcon::POSITION_NUM]; // 0x5400
    SoundMelody m_Melody;                               // 0x5600
    SoundMelody m_OriginalMelody;                       // 0x5610 to find out whether the melody changed
};
ASSERT_OFFSET(BsMenuMelody, m_Layout, 0x294);
ASSERT_OFFSET(BsMenuMelody, m_PlayLayout, 0x3E0);
ASSERT_OFFSET(BsMenuMelody, m_Icons, 0x52C);
ASSERT_OFFSET(BsMenuMelody, m_TouchedIcon, 0x42EC);
ASSERT_OFFSET(BsMenuMelody, m_KindAnim, 0x42F0);
ASSERT_OFFSET(BsMenuMelody, m_PlayOutAnim, 0x4408);
ASSERT_OFFSET(BsMenuMelody, m_PlayButton, 0x4430);
ASSERT_OFFSET(BsMenuMelody, m_Button, 0x4510);
ASSERT_OFFSET(BsMenuMelody, m_IsPlayStarted, 0x53F0);
ASSERT_OFFSET(BsMenuMelody, m_InitStep, 0x53F4);
ASSERT_OFFSET(BsMenuMelody, m_PlaySound, 0x53FC);
ASSERT_OFFSET(BsMenuMelody, m_PositionNames, 0x5400);
ASSERT_OFFSET(BsMenuMelody, m_Melody, 0x5600);
ASSERT_SIZE(BsMenuMelody, 0x5620);
