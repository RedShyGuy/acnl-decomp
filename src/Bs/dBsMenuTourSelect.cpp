#include "Bs/dBsMenuTourSelect.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "font/dMgr.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dControl2Button.h"
#include "Other/dFormatBuffer.h"
#include "Other/dHeapInit.h"
#include "Other/dPaneVisible.h"
#include "sead/seadExpHeap.h"
#include "script/dStrMgr.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordNumDigit.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

namespace {
// the command cache sizes of the layouts
const u32 CMD_CACHE_SIZE = 0x2000;
const u32 TOP_CMD_CACHE_SIZE = 0x4400;
// the pad bits of the buttons: B quits; A confirms unless the hand cursor is on
const u32 BUTTON_INPUT_QUIT = BsMenuMgr::INPUT_B;
const u32 BUTTON_INPUT_CONFIRM = BsMenuMgr::INPUT_A;
// the alpha of a shown star
const u8 STAR_ALPHA = 255;
} // namespace

// 0x00854AEC
const BsMenuTourSelect::Info BsMenuTourSelect::s_StateInfos[9] = {
    {"入場処理", &BsMenuTourSelect::Trans_In, &BsMenuTourSelect::State_In},
    {"ボタン入場処理", &BsMenuTourSelect::Trans_ButtonIn, &BsMenuTourSelect::State_ButtonIn},
    {"ボタン退場処理", &BsMenuTourSelect::Trans_ButtonOut, &BsMenuTourSelect::State_ButtonOut},
    {"退場処理", &BsMenuTourSelect::Trans_Out, &BsMenuTourSelect::State_Out},
    {"待機処理", &BsMenuTourSelect::Trans_Wait, &BsMenuTourSelect::State_Wait},
    {"ウィンドウ入場", &BsMenuTourSelect::Trans_WindowIn, &BsMenuTourSelect::State_WindowIn},
    {"説明文退場処理", &BsMenuTourSelect::Trans_DescriptionOut, &BsMenuTourSelect::State_DescriptionOut},
    {"説明文入場処理", &BsMenuTourSelect::Trans_DescriptionIn, &BsMenuTourSelect::State_DescriptionIn},
    {"無処理", &BsMenuTourSelect::Trans_None, &BsMenuTourSelect::State_None},
};

// 0x007F0364
template oml::framework::Process* oml::framework::Process::Create<BsMenuTourSelect>();

// 0x002B4FAC 入場処理
void BsMenuTourSelect::State_In()
{
    if (!m_List.m_IsAnimating && m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim);
        Change(&BsMenuTourSelect::State_ButtonIn);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x002B5014 入場処理
void BsMenuTourSelect::Trans_In()
{
    m_List.StartIn();
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
    SoundMgr::PlaySound(SE_SYS_TOUR_LIST_OPEN, 0.0f);
}

// 0x002B5074 退場処理
void BsMenuTourSelect::State_Out()
{
    if (!m_List.m_IsAnimating && m_OutAnim.IsDone() && m_TopOutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim);
        m_TopLayout.UnbindAnimation(&m_TopOutAnim);
        Change(&BsMenuTourSelect::State_None);
        Stop();
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_TopOutAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
    m_TopLayout.m_IsAnimationChanged = true;
}

// 0x002B5118 退場処理
void BsMenuTourSelect::Trans_Out()
{
    m_List.StartOut();
    m_Layout.BindAnimation(&m_OutAnim);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
    m_TopLayout.BindAnimation(&m_TopOutAnim);
    m_TopOutAnim.SetFrame(0.0f);
    m_TopLayout.m_IsAnimationChanged = true;
    ButtonActionControl::DisableHandCursor();
}

// 0x002B5190 (name is ours)
void BsMenuTourSelect::SetupDescription(bool isWindowIn)
{
    m_Title.SetText(m_List.GetSelectedWord());
    m_Title.CommitText();
    script::WordFix<350> message;
    script::StrMgr::s_pInstance->GetString(&message, "SYS_Tour_Promotion",
                                           lyt::Func76FD78(lyt::g_pUnknown95D734, m_SelectedTour));
    m_Message.SetText(&message);
    m_Message.CommitText();
    const u32 minutes = lyt::Func76FDD0(lyt::g_pUnknown95D734, m_SelectedTour);
    if (minutes != 0) {
        script::WordNumDigit number;
        number.Func5E3D08(minutes);
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->GetPhrase()->SetTag4_6(number, 0);
        script::UiMgr::s_pInstance->ReadWord(&m_TimeWord, "SYS_2D_UI", SYS_2D_UI_TOUR_MINUTES, 0);
        script::UiMgr::s_pInstance->End();
    } else {
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&m_TimeWord, "SYS_2D_UI", SYS_2D_UI_TOUR_DEFAULT_TIME, 0);
        script::UiMgr::s_pInstance->End();
    }
    m_Time.SetText(&m_TimeWord);
    m_Time.CommitText();
    // the stars of the difficulty
    const u32 difficulty = lyt::Func76FCEC(lyt::g_pUnknown95D734, m_SelectedTour);
    for (u32 i = 0; i < STAR_NUM; i++) {
        const bool isShown = i < difficulty;
        SetFlagVisible(m_pStars[i], isShown);
        if (isShown) {
            m_pStars[i]->m_Alpha = isWindowIn ? STAR_ALPHA : 0;
        }
    }
    m_Button.m_Control.SetButtonDisabled(Control2Button::BUTTON_RIGHT, m_SelectedTour == -1);
    m_TopLayout.m_IsAnimationChanged = true;
}

// 0x002B542C 無処理
void BsMenuTourSelect::State_None()
{
    // empty (in the original too)
}

// 0x002B5430 待機処理
void BsMenuTourSelect::State_Wait()
{
    Control2Button& buttons = m_Button.m_Control;
    if (BsMenuMgr::Get()->m_pBsHandCursor->m_IsEnabled == 1) {
        buttons.SetInput(BUTTON_INPUT_QUIT, 0);
    } else {
        buttons.SetInput(BUTTON_INPUT_QUIT, BUTTON_INPUT_CONFIRM);
    }
    m_Layout.m_IsAnimationChanged = true;
    const s32 selected = m_List.m_Selected;
    if (m_SelectedTour != selected) {
        // another tour: its description comes in
        const s32 previous = m_SelectedTour;
        m_SelectedTour = selected;
        if (previous == -1) {
            Change(&BsMenuTourSelect::State_WindowIn);
        } else {
            Change(&BsMenuTourSelect::State_DescriptionOut);
        }
        return;
    }
    if (buttons.IsSelectOkDone()) {
        Change(&BsMenuTourSelect::State_ButtonOut);
    }
}

// 0x002B550C 無処理
void BsMenuTourSelect::Trans_None()
{
    // empty (in the original too)
}

// 0x002B5510 待機処理
void BsMenuTourSelect::Trans_Wait()
{
    // empty (in the original too)
}

// 0x002B5514 (name is ours)
void BsMenuTourSelect::InitializeAnimations()
{
    g_FormatBuffer.format("%s_%s.bclan", "tour_list", "in");
    m_InAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "tour_list", "out");
    m_OutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "tour_list_T", "in");
    m_TopInAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "tour_list_T", "out");
    m_TopOutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "tour_list_T", "fade_in");
    m_TopFadeInAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "tour_list_T", "fade_out");
    m_TopFadeOutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
}

// 0x002B5680 ボタン入場処理
void BsMenuTourSelect::State_ButtonIn()
{
    if (!m_Button.m_Control.IsBusy()) {
        m_IsDecided = false;
        Change(&BsMenuTourSelect::State_Wait);
    }
}

// 0x002B56C4 ウィンドウ入場
void BsMenuTourSelect::State_WindowIn()
{
    if (m_TopInAnim.IsDone()) {
        m_TopLayout.UnbindAnimation(&m_TopInAnim);
        Change(&BsMenuTourSelect::State_Wait);
        return;
    }
    m_TopInAnim.IncreaseFrame();
    m_TopLayout.m_IsAnimationChanged = true;
}

// 0x002B571C ボタン入場処理
void BsMenuTourSelect::Trans_ButtonIn()
{
    ControlButtonBase& buttons = m_Button.m_Control;
    buttons.StartIn();
    buttons.SetButtonDisabled(Control2Button::BUTTON_RIGHT, true);
}

// 0x002B5744 ウィンドウ入場
void BsMenuTourSelect::Trans_WindowIn()
{
    SetFlagVisible(m_TopLayout.GetRootPane(), true);
    m_TopLayout.BindAnimation(&m_TopInAnim);
    m_TopInAnim.SetFrame(0.0f);
    m_TopLayout.m_IsAnimationChanged = true;
    SetupDescription(true);
}

// 0x002B579C ボタン退場処理
void BsMenuTourSelect::State_ButtonOut()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuTourSelect::State_Out);
    }
}

// 0x002B57D0 説明文入場処理
void BsMenuTourSelect::State_DescriptionIn()
{
    if (m_TopFadeInAnim.IsDone()) {
        m_TopLayout.UnbindAnimation(&m_TopFadeInAnim);
        Change(&BsMenuTourSelect::State_Wait);
        return;
    }
    m_TopFadeInAnim.IncreaseFrame();
    m_TopLayout.m_IsAnimationChanged = true;
}

// 0x002B5828 ボタン退場処理
void BsMenuTourSelect::Trans_ButtonOut()
{
    m_Button.m_Control.StartOut();
    m_IsDecided = true;
    ButtonActionControl::DisableHandCursor();
}

// 0x002B5854 説明文入場処理
void BsMenuTourSelect::Trans_DescriptionIn()
{
    m_TopLayout.BindAnimation(&m_TopFadeInAnim);
    m_TopFadeInAnim.SetFrame(0.0f);
    SetupDescription(false);
    m_TopLayout.m_IsAnimationChanged = true;
}

// 0x002B5898 説明文退場処理
void BsMenuTourSelect::State_DescriptionOut()
{
    if (m_TopFadeOutAnim.IsDone()) {
        m_TopLayout.UnbindAnimation(&m_TopFadeOutAnim);
        Change(&BsMenuTourSelect::State_DescriptionIn);
        return;
    }
    m_TopFadeOutAnim.IncreaseFrame();
    m_TopLayout.m_IsAnimationChanged = true;
}

// 0x002B58F0 説明文退場処理
void BsMenuTourSelect::Trans_DescriptionOut()
{
    m_TopLayout.BindAnimation(&m_TopFadeOutAnim);
    m_TopFadeOutAnim.SetFrame(0.0f);
    m_TopLayout.m_IsAnimationChanged = true;
}

// 0x002B5928 (name after the RTTI)
oml::framework::Result BsMenuTourSelect::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    m_List.Draw();
    m_Button.Draw();
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_TopLayout, false);
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B5970 (name after the RTTI)
oml::framework::Result BsMenuTourSelect::Initialize()
{
    bool isRead = m_Reader.ReadArc("Layout/TourList/tour_list.arc");
    if (!(m_Button.ReadArchive() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    switch (m_InitStep) {
    case 0: {
        font::Mgr* fonts = font::Mgr::s_pInstance;
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                       fonts->GetFont(font::GARDEN_MSG_16));
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_RUBY)->getCString(),
                                                       fonts->GetFont(font::GARDEN_RUBY));
        m_Layout.m_pArcReader = &m_Reader;
        g_FormatBuffer.format("%s.bclyt", "tour_list");
        m_Layout.Build(g_FormatBuffer.getCString(), NULL, CMD_CACHE_SIZE);
        m_TopLayout.m_pArcReader = &m_Reader;
        g_FormatBuffer.format("%s.bclyt", "tour_list_T");
        m_TopLayout.Build(g_FormatBuffer.getCString(), NULL, TOP_CMD_CACHE_SIZE);
        // the upper screen comes with the first tour
        SetFlagVisible(m_TopLayout.GetRootPane(), false);
        break;
    }
    case 1: {
        if (!m_List.Setup(&m_Reader, HeapInit::s_pStageHeap)) {
            return oml::framework::RESULT_RETRY;
        }
        m_List.m_ScrollBar.SetParent(m_Layout.FindPane("N_scrl_pos_00"));
        m_Button.Setup();
        Control2Button& buttons = m_Button.m_Control;
        buttons.m_pLayout = &m_Layout;
        buttons.SetText(SYS_2D_UI_BUTTON_QUIT, SYS_2D_UI_BUTTON_CONFIRM, "SYS_2D_UI");
        buttons.SetDecide(false, true);
        buttons.SetButtonDisabled(Control2Button::BUTTON_RIGHT, true);
        break;
    }
    case 2: {
        InitializeAnimations();
        m_Title.SetTextBoxes(m_TopLayout.FindTextBox("T_title_00"), m_TopLayout.FindTextBox("RT_title_00"), NULL,
                             NULL);
        m_TopLayout.FindTextBox("RT_title_00")->SetTextPositionH(nw::lyt::TextBox::POSITION_CENTER);
        m_Message.SetTextBoxes(m_TopLayout.FindTextBox("T_msg_00"), m_TopLayout.FindTextBox("RT_msg_00"), NULL, NULL);
        m_Level.SetTextBoxes(m_TopLayout.FindTextBox("T_lv_00"), NULL);
        m_Time.SetTextBoxes(m_TopLayout.FindTextBox("T_time_00"), NULL);
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&m_LevelWord, "SYS_2D_UI", SYS_2D_UI_TOUR_DIFFICULTY, 0);
        script::UiMgr::s_pInstance->End();
        m_Level.SetText(&m_LevelWord);
        m_Level.CommitText();
        for (u32 i = 0; i < STAR_NUM; i++) {
            g_FormatBuffer.format("%s_%02d", "P_star", i + 1);
            m_pStars[i] = m_TopLayout.FindPane(g_FormatBuffer.getCString());
        }
        ButtonActionControl::DisableHandCursor();
        Start("BsMenuTourSelect", s_StateInfos, 9);
        return oml::framework::RESULT_SUCCESS;
    }
    }
    m_InitStep++;
    return oml::framework::RESULT_RETRY;
}

// 0x002B5EA4 (name after the RTTI)
oml::framework::Result BsMenuTourSelect::Calc()
{
    // the menu tab closes the menu
    if ((BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) && !FUN_006ab450()) {
        Change(&BsMenuTourSelect::State_Out);
        FUN_006ab3f4(false);
    }
    ButtonActionControl* list = &m_List.m_Control;
    const bool isListBusy = m_IsDecided || list->IsSelectOkDone() || list->IsSelectOkOngoing();
    ControlButtonBase* buttons = &m_Button.m_Control;
    if (isListBusy) {
        buttons->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        buttons->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Button.Update();
    const bool isBusy = m_IsDecided || buttons->IsSelectOkDone() || buttons->IsSelectOkOngoing();
    m_List.m_IsScrollBarStopped = isBusy;
    m_List.SelectBase::Update();
    if (m_List.m_ScrollBar.m_IsPadModeEntered == true) {
        buttons->UnselectCurrent();
        m_List.m_ScrollBar.m_IsPadModeEntered = false;
    }
    Call();
    if (m_Layout.m_IsAnimationChanged) {
        m_Layout.Animate();
    }
    if (m_TopLayout.m_IsAnimationChanged) {
        m_TopLayout.Animate();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B60BC (name after the RTTI)
oml::framework::Result BsMenuTourSelect::Finalize()
{
    if (m_Button.m_Control.GetPressedIndex() == Control2Button::BUTTON_RIGHT) {
        BsMenuMgr::s_Unknown950D48 = m_SelectedTour;
        BsMenuMgr::s_Result = true;
    } else {
        BsMenuMgr::s_Unknown950D48 = 0xFFFFFFFF;
        BsMenuMgr::s_Result = false;
    }
    m_Layout.UnbindAllAnimation();
    m_TopLayout.UnbindAllAnimation();
    m_List.SelectBase::Finalize();
    m_Button.Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B6148 (name after the RTTI)
BsMenuTourSelect::BsMenuTourSelect()
    : m_Unknown0x624(0), m_Unknown0x628(0), m_Title(80, 5), m_Message(350, 10), m_Level(16), m_Time(11),
      m_SelectedTour(-1), m_InitStep(0), m_IsDecided(true)
{
}

// 0x002B6430 (name after the RTTI)
// 0x002B6420 (deleting dtor)
// 0x00777750 (thunk)
// 0x0077773C (deleting thunk)
BsMenuTourSelect::~BsMenuTourSelect()
{
    // (only the members are destroyed)
}
