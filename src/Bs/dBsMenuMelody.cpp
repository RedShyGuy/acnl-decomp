#include "Bs/dBsMenuMelody.h"

#include "Audio/bgm/dBgmTrackMixer.h"
#include "Bs/dBsMenuLetterMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "font/dMgr.h"
#include "nw/lyt/lyt_Api.h"
#include "nw/lyt/lyt_Bounding.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dControl2Button.h"
#include "Other/dFormatBuffer.h"
#include "Other/dTouchState.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "Sound/dSoundMgr.h"
#include "Sound/sound_Extern.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvTownTune.h"

namespace {
// the command cache sizes of the layouts
const u32 CMD_CACHE_SIZE = 0xB000;
const u32 ICON_CMD_CACHE_SIZE = 4;
// the distance of two positions of an icon and the height of the highest position above the rest
const f32 POSITION_STEP = 3.0f;
const f32 POSITION_RANGE = 45.0f;

// (inline) the melody of the letter that is written (NULL: no letter menu)
DECOMP_ALWAYS_INLINE SvMail* GetLetterMail()
{
    BsMenuLetterMgr* mgr = BsMenuLetterMgr::s_pInstance;
    return mgr != NULL ? &mgr->m_Mail : NULL;
}
} // namespace

// 0x0084C4A0
const BsMenuMelody::Info BsMenuMelody::s_StateInfos[6] = {
    {"村メロ編集ウィンドウの入場", &BsMenuMelody::Trans_WindowIn, &BsMenuMelody::State_WindowIn},
    {"汎用ボタンの入場", &BsMenuMelody::Trans_ButtonIn, &BsMenuMelody::State_ButtonIn},
    {"汎用ボタンの退場", &BsMenuMelody::Trans_ButtonOut, &BsMenuMelody::State_ButtonOut},
    {"村メロ編集ウィンドウの退場", &BsMenuMelody::Trans_WindowOut, &BsMenuMelody::State_WindowOut},
    {"再生", &BsMenuMelody::Trans_Play, &BsMenuMelody::State_Play},
    {"アクション待機処理", &BsMenuMelody::Trans_Wait, &BsMenuMelody::State_Wait},
};

// 0x0084C440
const s32 BsMenuMelody::s_PositionLabels[MelodyIcon::POSITION_NUM] = {
    -1,
    SYS_2D_UI_MELODY_HOLD,
    SYS_2D_UI_MELODY_G,
    SYS_2D_UI_MELODY_A,
    SYS_2D_UI_MELODY_B,
    SYS_2D_UI_MELODY_C,
    SYS_2D_UI_MELODY_D,
    SYS_2D_UI_MELODY_E,
    SYS_2D_UI_MELODY_F,
    SYS_2D_UI_MELODY_G,
    SYS_2D_UI_MELODY_A,
    SYS_2D_UI_MELODY_B,
    SYS_2D_UI_MELODY_C,
    SYS_2D_UI_MELODY_D,
    SYS_2D_UI_MELODY_E,
    SYS_2D_UI_MELODY_RANDOM,
};

// 0x0084C480
const u8 BsMenuMelody::s_PositionToNote[MelodyIcon::POSITION_NUM] = {
    SoundMelodyPlayerBase::NOTE_REST, SoundMelodyPlayerBase::NOTE_HOLD, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
    SoundMelodyPlayerBase::NOTE_RANDOM,
};

// 0x0084C490
const u8 BsMenuMelody::s_NoteToPosition[SoundMelodyPlayerBase::NOTE_NUM] = {
    2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, MelodyIcon::POSITION_RANDOM, MelodyIcon::POSITION_HOLD,
    MelodyIcon::POSITION_REST,
};

// 0x007ED9F4
template oml::framework::Process* oml::framework::Process::Create<BsMenuMelody>();

// 0x001FCCA4 (name is ours)
void BsMenuMelody::UpdateTouch()
{
    const nn::math::VEC2 screen(g_TouchState.lastX, g_TouchState.lastY);
    nn::math::VEC2 pos;
    m_Layout.ScreenToLayout(screen, &pos);
    if (g_TouchState.isTouch && !g_TouchState.prevIsTouch) {
        // a new touch picks up the icon under it
        for (s32 i = 0; i < static_cast<s32>(ICON_NUM); i++) {
            if (!nw::lyt::IsContain(m_Icons[i].m_pButton, pos)) {
                continue;
            }
            m_TouchedIcon = i;
            MelodyIcon& icon = m_Icons[i];
            icon.m_Layout.BindAnimation(&icon.m_TouchAnim);
            icon.m_Layout.BindAnimation(&icon.m_SelectAnim);
            icon.m_TouchAnim.SetLastFrame();
            icon.m_SelectAnim.SetLastFrame();
            if (icon.m_Position > MelodyIcon::POSITION_HOLD) {
                SoundMgr::SPlayEditorNote(MelodyIcon::s_NoteSound, s_PositionToNote[icon.m_Position]);
            }
            icon.m_Layout.Animate();
            icon.m_Layout.UnbindAnimation(&icon.m_TouchAnim);
            icon.m_Layout.UnbindAnimation(&icon.m_SelectAnim);
            MelodyIcon& touched = m_Icons[m_TouchedIcon];
            touched.m_DragOffset = touched.m_BottomY - pos.y + (touched.m_Position + 0.5f) * POSITION_STEP;
            break;
        }
        if (m_TouchedIcon == -1) {
            return;
        }
    }
    if (m_TouchedIcon != -1) {
        MelodyIcon& icon = m_Icons[m_TouchedIcon];
        if (g_TouchState.isTouch) {
            // the icon follows the drag
            if (icon.m_MoveDelay > icon.m_MoveWait) {
                icon.m_MoveWait++;
            }
            const f32 y = icon.m_DragOffset + pos.y;
            u32 position;
            if (icon.m_BottomY > y) {
                position = MelodyIcon::POSITION_REST;
            } else if (icon.m_TopY < y) {
                position = MelodyIcon::POSITION_RANDOM;
            } else {
                position = static_cast<s32>((y - icon.m_BottomY) * (1.0f / POSITION_STEP));
            }
            if (icon.m_Position != position && icon.m_MoveDelay <= icon.m_MoveWait) {
                icon.m_MoveWait = 0;
                icon.m_MoveDelay = 0;
                icon.SetPosition(position, true, true);
            }
        } else {
            // the icon is put down
            m_Melody.At(m_TouchedIcon) = s_PositionToNote[icon.m_Position];
            MelodyIcon& released = m_Icons[m_TouchedIcon];
            released.m_Layout.BindAnimation(&released.m_TouchAnim);
            released.m_Layout.BindAnimation(&released.m_SelectAnim);
            released.m_TouchAnim.SetFrame(0.0f);
            released.m_SelectAnim.SetFrame(0.0f);
            released.m_Layout.BindAnimation(&released.m_TouchOkAnim);
            released.m_TouchOkAnim.SetFrame(0.0f);
            released.m_Layout.Animate();
            released.m_Layout.UnbindAnimation(&released.m_TouchAnim);
            released.m_Layout.UnbindAnimation(&released.m_SelectAnim);
            m_TouchedIcon = -1;
        }
    }
    for (s32 i = 0; i < static_cast<s32>(ICON_NUM); i++) {
        MelodyIcon& icon = m_Icons[i];
        if (!icon.m_TouchOkAnim.m_IsBound) {
            continue;
        }
        if (icon.m_TouchOkAnim.IsDone()) {
            icon.m_Layout.UnbindAnimation(&icon.m_TouchOkAnim);
        } else {
            icon.m_TouchOkAnim.IncreaseFrame();
            icon.m_Layout.Animate();
        }
    }
}

// 0x001FD028 (name is ours)
void BsMenuMelody::InitializeAnimations()
{
    g_FormatBuffer.format("%s_%s.bclan", "mld_scrn", "in");
    m_InAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "mld_scrn", "out");
    m_OutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "mld_ply", "in");
    m_PlayInAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "mld_ply", "out");
    m_PlayOutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    // the play button starts outside
    m_PlayLayout.BindAnimation(&m_PlayInAnim);
    m_PlayInAnim.SetFrame(0.0f);
    m_PlayLayout.Animate();
    m_PlayLayout.UnbindAnimation(&m_PlayInAnim);
    m_KindAnim.Initialize("mld_icn_kind.bclan", &m_Reader);
    m_ColorAnim.Initialize("mld_icn_color.bclan", &m_Reader);
    m_TouchAnim.Initialize("mld_icn_touch.bclan", &m_Reader);
    m_SelectAnim.Initialize("mld_icn_select.bclan", &m_Reader);
}

// 0x001FD1B8 再生
void BsMenuMelody::State_Play()
{
    const s32 index = SoundMgr::SGetMelodyNoteIndex();
    if (m_IsPlayStarted && !SoundMgr::SIsMelodyBusy()) {
        MelodyIcon& last = m_Icons[ICON_NUM - 1];
        if (!last.m_pSingAnims[last.m_Position]->m_IsBound) {
            // the tune has ended
            m_TouchedIcon = -1;
            ButtonActionControl* control = &m_Button.m_Control;
            control->Reset();
            control->UnselectActive();
            control->m_Flags &= ~ButtonActionControl::DISABLED;
            m_Button.m_Control.SetButtonDisabled(Control2Button::BUTTON_LEFT, false);
            m_Button.m_Control.SetButtonDisabled(Control2Button::BUTTON_RIGHT, false);
            Change(&BsMenuMelody::State_Wait);
            return;
        }
    }
    if (m_TouchedIcon != index) {
        m_TouchedIcon = index;
        if (index != -1) {
            // the icon of the note sings
            m_IsPlayStarted = true;
            MelodyIcon& icon = m_Icons[index];
            icon.m_Layout.BindAnimation(icon.m_pSingAnims[icon.m_Position]);
            icon.m_pSingAnims[icon.m_Position]->SetFrame(0.0f);
        }
    }
    for (s32 i = 0; i < static_cast<s32>(ICON_NUM); i++) {
        MelodyIcon& icon = m_Icons[i];
        if (icon.m_pSingAnims[icon.m_Position]->IsDone()) {
            if (icon.m_pSingAnims[icon.m_Position]->m_IsBound) {
                icon.m_Layout.UnbindAnimation(icon.m_pSingAnims[icon.m_Position]);
            }
        } else {
            icon.m_pSingAnims[icon.m_Position]->IncreaseFrame();
            icon.m_Layout.Animate();
        }
    }
}

// 0x001FD35C アクション待機処理
void BsMenuMelody::State_Wait()
{
    ButtonActionControl* control = &m_Button.m_Control;
    if (control->IsSelectOkDone()) {
        if (m_Button.m_Control.GetDecidedIndex() == BUTTON_PLAY) {
            Change(&BsMenuMelody::State_Play);
        } else {
            Change(&BsMenuMelody::State_ButtonOut);
        }
        return;
    }
    if (control->IsSelectOkDone() || control->IsSelectOkOngoing()) {
        return;
    }
    UpdateTouch();
}

// 0x001FD3E0 再生
void BsMenuMelody::Trans_Play()
{
    ButtonActionControl* control = &m_Button.m_Control;
    control->m_Flags |= ButtonActionControl::DISABLED;
    m_Button.m_Control.SetButtonDisabled(Control2Button::BUTTON_LEFT, true);
    m_Button.m_Control.SetButtonDisabled(Control2Button::BUTTON_RIGHT, true);
    SoundMgr::SPlayMelody(m_PlaySound, m_Melody.notes);
    m_TouchedIcon = -1;
    m_IsPlayStarted = false;
}

// 0x001FD448 アクション待機処理
void BsMenuMelody::Trans_Wait()
{
    // empty (in the original too)
}

// 0x001FD44C 汎用ボタンの入場
void BsMenuMelody::State_ButtonIn()
{
    if (!m_Button.m_Control.IsBusy() && m_PlayInAnim.IsDone()) {
        m_PlayLayout.UnbindAnimation(&m_PlayInAnim);
        m_Button.m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
        Change(&BsMenuMelody::State_Wait);
        return;
    }
    m_PlayInAnim.IncreaseFrame();
    m_PlayLayout.Animate();
}

// 0x001FD4C8 村メロ編集ウィンドウの入場
void BsMenuMelody::State_WindowIn()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim);
        Change(&BsMenuMelody::State_ButtonIn);
        return;
    }
    m_InAnim.IncreaseFrame();
}

// 0x001FD518 汎用ボタンの入場
void BsMenuMelody::Trans_ButtonIn()
{
    m_Button.m_Control.StartIn();
    m_PlayLayout.BindAnimation(&m_PlayInAnim);
    m_PlayInAnim.SetFrame(0.0f);
    m_PlayLayout.Animate();
}

// 0x001FD55C 村メロ編集ウィンドウの入場
void BsMenuMelody::Trans_WindowIn()
{
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
}

// 0x001FD59C 汎用ボタンの退場
void BsMenuMelody::State_ButtonOut()
{
    if (!m_Button.m_Control.IsBusy() && m_PlayOutAnim.IsDone()) {
        // (the original unbinds it from the editor, not from the play button)
        m_Layout.UnbindAnimation(&m_PlayOutAnim);
        Change(&BsMenuMelody::State_WindowOut);
        return;
    }
    m_PlayOutAnim.IncreaseFrame();
    m_PlayLayout.Animate();
}

// 0x001FD608 村メロ編集ウィンドウの退場
void BsMenuMelody::State_WindowOut()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim);
        BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        Stop();
        return;
    }
    m_OutAnim.IncreaseFrame();
}

// 0x001FD660 汎用ボタンの退場
void BsMenuMelody::Trans_ButtonOut()
{
    m_Button.m_Control.StartOut();
    m_PlayLayout.BindAnimation(&m_PlayOutAnim);
    m_PlayOutAnim.SetFrame(0.0f);
    m_PlayLayout.Animate();
}

// 0x001FD6A4 村メロ編集ウィンドウの退場
void BsMenuMelody::Trans_WindowOut()
{
    m_Layout.BindAnimation(&m_OutAnim);
    m_OutAnim.SetFrame(0.0f);
}

// 0x001FD6D0 (name after the RTTI)
oml::framework::Result BsMenuMelody::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    m_Button.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FD6FC (name after the RTTI)
oml::framework::Result BsMenuMelody::Initialize()
{
    if (!m_Reader.ReadArc("Layout/melody/melody.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    if (!m_Button.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    switch (m_InitStep) {
    case 0: {
        font::Mgr* fonts = font::Mgr::s_pInstance;
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                       fonts->GetFont(font::GARDEN_MSG_16));
        m_Layout.m_pArcReader = &m_Reader;
        m_Layout.Build("mld_scrn.bclyt", NULL, CMD_CACHE_SIZE);
        m_PlayLayout.m_pArcReader = &m_Reader;
        g_FormatBuffer.format("%s.bclyt", "mld_ply");
        m_PlayLayout.Build(g_FormatBuffer.getCString(), NULL, ICON_CMD_CACHE_SIZE);
        m_Layout.FindPane("N_btn_pos_00")->AppendChild(m_PlayLayout.GetRootPane());
        m_Button.Setup();
        break;
    }
    case 1:
        InitializeAnimations();
        break;
    case 2: {
        script::UiMgr::s_pInstance->Begin(NULL);
        for (s32 i = 0; i < static_cast<s32>(MelodyIcon::POSITION_NUM); i++) {
            if (s_PositionLabels[i] != -1) {
                script::UiMgr::s_pInstance->ReadWord(&m_PositionNames[i], "SYS_2D_UI", s_PositionLabels[i], 0);
            }
        }
        script::UiMgr::s_pInstance->End();
        m_IsLetter = m_Kind == BsMenuMgr::MENU_MELODY_1;
        if (m_IsLetter) {
            SvMail* mail = GetLetterMail();
            if (mail != NULL) {
                UnpackMelody(reinterpret_cast<const u8*>(&mail->unk_0x278), &m_Melody);
                UnpackMelody(reinterpret_cast<const u8*>(&GetLetterMail()->unk_0x278), &m_OriginalMelody);
            }
        } else {
            UnpackMelody(GetGardenPlus()->data.townData.townTune, &m_Melody);
            UnpackMelody(GetGardenPlus()->data.townData.townTune, &m_OriginalMelody);
        }
        MelodyIcon::s_NoteSound = SE_SYS_MELODY_PREVIEW_NOTE;
        m_PlaySound = SE_MELODY_BOARD_EDIT;
        for (u32 i = 0; i < ICON_NUM; i++) {
            MelodyIcon& icon = m_Icons[i];
            icon.m_pNames = m_PositionNames;
            g_FormatBuffer.format("%s_%02d", "N_pos", i);
            icon.m_pPositionPane = m_Layout.FindPane(g_FormatBuffer.getCString());
            icon.m_KindAnim.SetAnimTransform(m_KindAnim.GetAnimTransform());
            icon.m_ColorAnim.SetAnimTransform(m_ColorAnim.GetAnimTransform());
            icon.m_TouchAnim.SetAnimTransform(m_TouchAnim.GetAnimTransform());
            icon.m_SelectAnim.SetAnimTransform(m_SelectAnim.GetAnimTransform());
            icon.m_Layout.Build("mld_icn.bclyt", &m_Reader, ICON_CMD_CACHE_SIZE);
            icon.m_TouchOkAnim.Initialize("mld_icn_touch_ok.bclan", &m_Reader);
            icon.m_SingAnims[0].Initialize("mld_icn_sing_00.bclan", &m_Reader);
            icon.m_SingAnims[1].Initialize("mld_icn_sing_01.bclan", &m_Reader);
            icon.m_SingAnims[2].Initialize("mld_icn_sing_02.bclan", &m_Reader);
            icon.m_SingAnims[3].Initialize("mld_icn_sing_03.bclan", &m_Reader);
            const f32 y = icon.m_pPositionPane->m_Translate.y;
            icon.m_BottomY = y;
            icon.m_TopY = y + POSITION_RANGE;
            icon.m_pPositionPane->AppendChild(icon.m_Layout.GetRootPane());
            icon.m_pButton = icon.m_Layout.FindBounding("B_flog_00");
            icon.m_Name.SetTextBoxes(icon.m_Layout.FindTextBox("T_flog_00"), NULL);
            icon.m_MoveWait = 0;
            icon.m_MoveDelay = 0;
            icon.SetPosition(MelodyIcon::POSITION_REST, false, true);
            icon.SetPosition(s_NoteToPosition[m_Melody.At(i)], false, true);
        }
        break;
    }
    case 3: {
        Control2Button& buttons = m_Button.m_Control;
        buttons.m_pLayout = &m_Layout;
        buttons.SetText(m_IsLetter ? SYS_2D_UI_BUTTON_BACK : SYS_2D_UI_BUTTON_QUIT, SYS_2D_UI_BUTTON_CONFIRM,
                        "SYS_2D_UI");
        buttons.SetDecide(false, true);
        const ButtonActionCstmNode::Description description = {
            &m_Reader,
            &m_PlayLayout,
            "mld_ply_touch.bclan",
            "mld_ply_select.bclan",
            "mld_ply_touch_ok.bclan",
            "mld_ply_select_ok.bclan",
            {m_PlayLayout.FindBounding("B_btn_00"), NULL, VEC2_ZERO, 0, BUTTON_PLAY, NULL},
        };
        m_PlayButton.Initialize(description);
        m_PlayButton.m_SeOk = SE_SYS_MELODY_BTN_SELECTED;
        m_PlayButton.m_OkSoundEnabled = true;
        m_PlayButton.m_Se = SE_SYS_MELODY_BTN_ACTIVE;
        m_PlayButton.m_SoundEnabled = true;
        m_PlayButton.m_SoundMode = true;
        buttons.InsertNode(buttons.m_pLast, &m_PlayButton, false);
        buttons.SetSeOk(SE_SYS_DECIDE_L, SE_SYS_CANCEL);
        buttons.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_NODE_SHORTCUT;
        Start("BsMenuMelody", s_StateInfos, 6);
        audio::bgm::GetTrackMixer()->AddMix(audio::bgm::TrackMixer::MIX_MELODY);
        return oml::framework::RESULT_SUCCESS;
    }
    default:
        return oml::framework::RESULT_RETRY;
    }
    m_InitStep++;
    return oml::framework::RESULT_RETRY;
}

// 0x001FDD90 (name after the RTTI)
oml::framework::Result BsMenuMelody::Calc()
{
    // the menu tab closes the menu
    if ((BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) && !FUN_006ab450()) {
        Change(&BsMenuMelody::State_ButtonOut);
        FUN_006ab3f4(true);
    }
    m_Button.Update();
    Call();
    m_Layout.Animate();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FDE88 (name after the RTTI)
oml::framework::Result BsMenuMelody::Finalize()
{
    m_Layout.FindPane("N_btn_pos_00")->RemoveChild(m_PlayLayout.GetRootPane());
    m_Layout.UnbindAllAnimation();
    m_PlayLayout.UnbindAllAnimation();
    for (s32 i = 0; i < static_cast<s32>(ICON_NUM); i++) {
        MelodyIcon& icon = m_Icons[i];
        icon.m_KindAnim.SetAnimTransform(NULL);
        icon.m_ColorAnim.SetAnimTransform(NULL);
        icon.m_TouchAnim.SetAnimTransform(NULL);
        icon.m_SelectAnim.SetAnimTransform(NULL);
        nw::lyt::Pane* root = icon.m_Layout.GetRootPane();
        if (root->m_pParent != NULL) {
            root->m_pParent->RemoveChild(root);
        }
        icon.m_Name.Clear();
        icon.m_Layout.UnbindAllAnimation();
    }
    m_Reader.Clear();
    m_Button.Finalize();
    ControlButtonBase* buttons = &m_Button.m_Control;
    if (buttons->GetDecidedIndex() != 2 && buttons->GetPressedIndex() < 6) {
        BsMenuMgr::s_Result = buttons->GetPressedIndex();
        if (buttons->GetDecidedIndex() == Control2Button::BUTTON_RIGHT) {
            BsMenuMgr::s_IsMelodyChanged = false;
            for (u32 i = 0; i < SoundMelodyPlayerBase::NOTE_NUM; i++) {
                if (m_Melody.At(i) != m_OriginalMelody.At(i)) {
                    BsMenuMgr::s_IsMelodyChanged = true;
                    break;
                }
            }
            if (BsMenuMgr::s_IsMelodyChanged) {
                if (m_IsLetter) {
                    SvMail* mail = GetLetterMail();
                    if (mail != NULL) {
                        PackMelody(reinterpret_cast<u8*>(&mail->unk_0x278), &m_Melody);
                    }
                } else {
                    PackMelody(GetGardenData()->townData.townTune, &m_Melody);
                    SoundMgr::SUpdateTownMelody();
                }
            }
        }
    } else {
        BsMenuMgr::s_Result = 0;
    }
    audio::bgm::GetTrackMixer()->RemoveMix(audio::bgm::TrackMixer::MIX_MELODY);
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FE0BC (name after the RTTI)
BsMenuMelody::BsMenuMelody() : m_TouchedIcon(-1), m_InitStep(0)
{
}

// 0x001FE240 slot 0x00 (name after the RTTI)
// 0x001FE230 (deleting dtor)
// 0x00777168 (thunk)
// 0x00777154 (deleting thunk)
BsMenuMelody::~BsMenuMelody()
{
    // (only the members are destroyed)
}
