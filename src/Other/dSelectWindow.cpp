#include "Other/dSelectWindow.h"

#include <math.h>
#include <stdio.h>

#include "Bs/dBsMenuMgr.h"
#include "font/dMgr.h"
#include "nw/lyt/lyt_Api.h"
#include "nw/lyt/lyt_Bounding.h"
#include "nw/lyt/lyt_Material.h"
#include "nw/lyt/lyt_Picture.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dController.h"
#include "Other/dTouchState.h"
#include "sead/seadFixedSafeString.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"

namespace {
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x9000;
// the layer of the window
const u8 LAYOUT_LAYER = 144;
// the cursor ids of the buttons of the choices and of the button of the slider
const s32 CURSOR_TIMER = 11;
const s32 CURSOR_TIMER_SLIDER = 9;
// the text of the button of the slider (label SYS_2D_UI)
const s32 TEXT_BUTTON = 79;
// the slider: the ends of its way and its marks
const f32 SLIDER_TOP = -36.0f;
const f32 SLIDER_BOTTOM = -130.0f;
const f32 SLIDER_LENGTH = SLIDER_TOP - SLIDER_BOTTOM;
const s32 SLIDER_MARK_NUM = 20;
// its speed with the pad
const f32 SLIDER_PAD_SPEED = 3.0f;

// (inline) the position of a mark of the slider (the interval by reference: the original multiplies in this order)
inline f32 GetSliderMark(f32 top, const f32& interval, f32 index)
{
    return top - interval * index;
}

// whether the in and out animations are skipped (name is ours). The original calls a function of another file that only
// returns false: armlink put its "mov r0, #0" in the place of the calls and removed it. (noinline: we have it here)
__declspec(noinline) bool IsAnimSkip()
{
    return false;
}
} // namespace

// 0x008887B4
const char* const SelectWindow::s_WindowGroups[KIND_NUM] = {"G_slct_win", "G_inout"};
// 0x008887BC
const char* const SelectWindow::s_LayoutNames[KIND_NUM] = {"slct_win", "cmn_slct_win"};
// 0x008887C4
const char* const SelectWindow::s_SelectAnims[KIND_NUM] = {"slct_win_select.bclan", "cmn_slct_win_select.bclan"};
// 0x008887CC
const char* const SelectWindow::s_TouchAnims[KIND_NUM] = {"slct_win_touch.bclan", "cmn_slct_win_touch.bclan"};
// 0x008887D4
const char* const SelectWindow::s_SelectOkAnims[KIND_NUM] = {"slct_win_select_ok.bclan", "cmn_slct_win_select_ok.bclan"};
// 0x008887DC
const char* const SelectWindow::s_TouchOkAnims[KIND_NUM] = {"slct_win_touch_ok.bclan", "cmn_slct_win_touch_ok.bclan"};
// 0x008887E4
const char* const SelectWindow::s_Windows[KIND_NUM] = {"N_slct_win", "N_slct_win_00"};
// 0x008887F4
const char* const SelectWindow::s_Buttons[KIND_NUM][CHOICE_NUM] = {
    {"B_cntnts_00", "B_cntnts_01", "B_cntnts_02", "B_cntnts_03", "B_cntnts_04", "B_cntnts_05"},
    {"B_cntnts_00", "B_cntnts_01", "B_cntnts_02", "B_cntnts_03", "B_cntnts_04", NULL},
};
// 0x00888824
const char* const SelectWindow::s_Texts[KIND_NUM][CHOICE_NUM] = {
    {"T_meg_00", "T_meg_01", "T_meg_02", "T_meg_03", "T_meg_04", "T_meg_05"},
    {"T_meg_00", "T_meg_01", "T_meg_02", "T_meg_03", "T_meg_04", NULL},
};
// 0x00888854
const char* const SelectWindow::s_Rubies[KIND_NUM][CHOICE_NUM] = {
    {"RT_meg_00", "RT_meg_01", "RT_meg_02", "RT_meg_03", "RT_meg_04", "RT_meg_05"},
    {"", "", "", "", "", ""},
};
// 0x00888884
const char* const SelectWindow::s_Shadows[KIND_NUM][CHOICE_NUM] = {
    {"S_meg_00", "S_meg_01", "S_meg_02", "S_meg_03", "S_meg_04", "S_meg_05"},
    {"", "", "", "", "", ""},
};
// 0x008888B4
const char* const SelectWindow::s_ShadowRubies[KIND_NUM][CHOICE_NUM] = {
    {"RS_meg_00", "RS_meg_01", "RS_meg_02", "RS_meg_03", "RS_meg_04", "RS_meg_05"},
    {"", "", "", "", "", ""},
};
// 0x008888E4
const char* const SelectWindow::s_Lines[KIND_NUM][CHOICE_NUM] = {
    {"P_undrLine_00", "P_undrLine_01", "P_undrLine_02", "P_undrLine_03", "P_undrLine_04", "P_undrLine_05"},
    {"P_undrLine_00", "P_undrLine_01", "P_undrLine_02", "P_undrLine_03", "P_undrLine_04", NULL},
};
// 0x00888914
const char* const SelectWindow::s_Groups[KIND_NUM][CHOICE_NUM] = {
    {"G_meg_00", "G_meg_01", "G_meg_02", "G_meg_03", "G_meg_04", "G_meg_05"},
    {"G_msg_00", "G_msg_01", "G_msg_02", "G_msg_03", "G_msg_04", ""},
};
// 0x00888944
const char* const SelectWindow::s_Rows[CHOICE_NUM] = {
    "N_meg_00", "N_meg_01", "N_meg_02", "N_meg_03", "N_meg_04", "N_meg_05",
};
// 0x0088895C
const char* const SelectWindow::s_InOutAnims[KIND_NUM][2] = {
    {"slct_win_in.bclan", "slct_win_out.bclan"},
    {"cmn_slct_win_in.bclan", "cmn_slct_win_out.bclan"},
};
// 0x0088896C
const SelectWindow::Info SelectWindow::s_StateInfos[7] = {
    {"待機", &SelectWindow::Enter_Wait, &SelectWindow::State_Wait},
    {"選択肢ウインドウＩＮ", &SelectWindow::Enter_Open, &SelectWindow::State_Open},
    {"選択肢ウインドウＯＵＴ", &SelectWindow::Enter_Close, &SelectWindow::State_Close},
    {"選択待ち", &SelectWindow::Enter_Choose, &SelectWindow::State_Choose},
    {"選択終了", &SelectWindow::Enter_Select, &SelectWindow::State_Select},
    {"analog選択肢ウインドウＩＮ", &SelectWindow::Enter_OpenSlider, &SelectWindow::State_OpenSlider},
    {"選択待ち", &SelectWindow::Enter_Slider, &SelectWindow::State_Slider},
};

// 0x00958334
s32 SelectWindow::s_Cursor = 0;
// 0x00ABF0B8
ssys::ma::LoadSplit SelectWindow::s_Archive;

// 0x00208314 (name is ours)
void SelectWindow::UpdateChoices()
{
    m_Num = 0;
    f32 maxWidth = 0.0f;
    const SeID sound = m_IsNoCancelSound == 1 ? SE_SYS_WIN_ATM_MENU_SELECT_CURSOR : SE_SYS_WIN_SELECT_CURSOR;
    for (s32 i = 0; i < CHOICE_NUM; i++) {
        ChoiceText* text = &m_Texts[i];
        if (text->pText == NULL) {
            continue;
        }
        ChoiceText2* text2 = &m_Texts2[i];
        if (text->pText->m_TextLen != 0) {
            SetFlagVisible(text->pPane, true);
            SetFlagVisible(text->pText, true);
            if (text->pRuby != NULL) {
                SetFlagVisible(text->pRuby, true);
            }
            if (text2->pText != NULL) {
                SetFlagVisible(text2->pText, true);
            }
            if (text2->pRuby != NULL) {
                SetFlagVisible(text2->pRuby, true);
            }
            m_Nodes[i].m_IsActive = true;
            m_Nodes[i].m_Input = 0;
            m_Nodes[i].m_IsOkRequested = 0;
            const f32 width = text->pText->m_Size.width;
            m_Nodes[i].m_SeOk = static_cast<SeID>(text->sound);
            m_Nodes[i].m_OkSoundEnabled = true;
            m_Nodes[i].m_Se = sound;
            m_Nodes[i].m_SoundEnabled = true;
            m_Nodes[i].m_SoundMode = false;
            m_Num++;
            if (width > maxWidth) {
                maxWidth = width;
            }
        } else {
            SetFlagVisible(text->pPane, false);
            SetFlagVisible(text->pText, false);
            if (text->pRuby != NULL) {
                SetFlagVisible(text->pRuby, false);
            }
            if (text2->pText != NULL) {
                SetFlagVisible(text2->pText, false);
            }
            if (text2->pRuby != NULL) {
                SetFlagVisible(text2->pRuby, false);
            }
            m_Nodes[i].m_IsActive = false;
            text->sound = SE_SYS_DECIDE;
        }
    }
    m_Control.ResetSelectAll();
    if (m_CancelIndex != -1 && m_Num > m_CancelIndex) {
        m_Nodes[m_CancelIndex].m_Input = BsMenuMgr::INPUT_B;
    }
    m_Control.SetFlags2(ButtonActionControl::CAN_RELEASE, m_CancelIndex >= m_Num);
    m_Control.SetFlags2(ButtonActionControl::NODE_OK_IMMEDIATE, false);

    const f32 rowHeight = m_Layout.FindPane("B_cntnts_01")->m_Size.height;
    nw::lyt::Size windowSize;
    nw::lyt::Size patternSize;
    if (m_Kind == KIND_NORMAL) {
        SetFlagVisible(m_Layout.FindPane("N_anlg_slct"), false);
        windowSize.width = maxWidth + 30.0f + 60.0f;
        patternSize.width = maxWidth + 30.0f + 40.0f;
        patternSize.height = m_PatternSize.height - 13.0f + (rowHeight + 2.0f) * static_cast<f32>(m_Num - 1);
        m_Layout.FindPicture("P_pattern_00")->m_Size = patternSize;
        UpdatePattern(windowSize, patternSize);
        windowSize.height = m_WindowSize.height + (rowHeight + 2.0f) * static_cast<f32>(m_Num - 1);
    } else {
        windowSize.width = maxWidth + 30.0f + 60.0f;
        windowSize.height = m_WindowSize.height + (rowHeight + 3.0f) * static_cast<f32>(m_Num - 1);
    }
    m_Layout.FindPane("W_slct_00")->m_Size = windowSize;
    const f32 windowX = m_Layout.FindPane("W_slct_00")->m_Translate.x;
    if (m_Kind == KIND_NORMAL) {
        m_Layout.FindPane("W_slct_sh_00")->m_Size = windowSize;
    }
    for (s32 i = 0; i < m_Num; i++) {
        const f32 width = maxWidth + 30.0f;
        nw::lyt::Pane* button = m_Layout.FindPane(s_Buttons[m_Kind][i]);
        button->m_Size = nw::lyt::Size(width, button->m_Size.height);
        const nn::math::VEC3 translate = m_Layout.FindPane(s_Rows[i])->m_Translate;
        const f32 x = std::ceil(windowX - width * 0.5f + 20.0f);
        m_Layout.FindPane(s_Rows[i])->SetTranslate(nn::math::VEC3(x, translate.y, translate.z));
    }
    if (m_Kind == KIND_COMMON) {
        nw::lyt::Pane* window = m_Layout.FindPane("N_slct_win_00");
        window->SetTranslate(
            nn::math::VEC3(window->m_Translate.x, windowSize.height * 0.5f - 13.0f - 6.0f, window->m_Translate.z));
    }
    m_RequestCursor = -1;
    s_Cursor = 0;
    m_CurrentRow = 0;
    BsMenuMgr::s_pInstance->m_CurrentActionNodeIndex = 0;
    SetFlagVisible(m_pCursorPane, true);
    MoveCursor(m_CurrentRow);
    m_Layout.Animate();
    m_Cursor = -1;
    m_IsCanceled = false;
}

// 0x00208870 (name is ours)
void SelectWindow::MoveSlider(f32 offset)
{
    nw::lyt::Pane* pane = m_pSlider;
    nn::math::VEC3 translate(pane->m_Translate.x, pane->m_Translate.y, pane->m_Translate.z);
    f32 old = translate.y;
    translate.y += offset;
    if (translate.y > SLIDER_TOP) {
        translate.y = SLIDER_TOP;
    }
    if (translate.y < SLIDER_BOTTOM) {
        translate.y = SLIDER_BOTTOM;
    }
    m_pSlider->SetTranslate(translate);
    m_pSliderTouch->SetTranslate(translate);
    m_Layout.Animate();
    m_SliderValue = (SLIDER_TOP - translate.y) * (1.0f / SLIDER_LENGTH);
    const f32 interval = SLIDER_LENGTH / SLIDER_MARK_NUM;
    f32 min = old;
    f32 max = translate.y;
    if (old > max) {
        max = old;
        min = translate.y;
    }
    const f32 lower = min;
    const f32 upper = max;
    for (s32 i = 0; i < SLIDER_MARK_NUM; i++) {
        const f32 mark = GetSliderMark(SLIDER_TOP, interval, static_cast<f32>(i));
        if (mark > lower && mark < upper) {
            SoundMgr::SPlaySystemSound(SE_SYS_SCROLL_BAR_DRAG, 0.0f);
            return;
        }
    }
}

// 0x0020899C 待機
void SelectWindow::State_Wait()
{
    // empty (in the original too)
}

// 0x002089A0 待機
void SelectWindow::Enter_Wait()
{
    // empty (in the original too)
}

// 0x002089A4 選択肢ウインドウＩＮ
void SelectWindow::State_Open()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup(s_WindowGroups[m_Kind]), false);
        m_IsTextChanged = 0;
        Change(&SelectWindow::State_Choose);
    } else {
        m_InAnim.IncreaseFrame();
    }
}

// 0x00208A20 選択肢ウインドウＩＮ
void SelectWindow::Enter_Open()
{
    BsMenuMgr::Get()->m_HandMode = 0;
    UpdateChoices();
    s_Cursor = 0;
    m_CurrentRow = 0;
    m_Control.SelectByIndex(m_CurrentRow);
    SetFlagVisible(m_Layout.FindPane(s_Windows[m_Kind]), true);
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup(s_WindowGroups[m_Kind]), false);
    m_InAnim.SetFrame(0.0f);
    if (IsAnimSkip()) {
        m_InAnim.SetLastFrame();
    }
    SelectWindow* volatile self = this;
    SoundMgr::PlaySound(self->m_IsNoCancelSound == 1 ? SE_SYS_WIN_ATM_MENU_OPEN : SE_SYS_WIN_SELECT_OPEN);
    self->m_IsTextChanged = 1;
}

// 0x00208CD0 選択肢ウインドウＯＵＴ
void SelectWindow::State_Close()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup(s_WindowGroups[m_Kind]), false);
        SetFlagVisible(m_Layout.FindPane(s_Windows[m_Kind]), false);
        m_IsSlider = false;
        m_IsNoCancelSound = 0;
        m_Control.Reset();
        Change(&SelectWindow::State_Wait);
    } else {
        m_OutAnim.IncreaseFrame();
    }
}

// 0x00208B24 選択待ち
void SelectWindow::State_Choose()
{
    if (m_RequestCursor >= 0) {
        m_IsTextChanged = 0;
        m_Cursor = m_RequestCursor;
        m_Control.RequestOk(m_RequestCursor, 1);
        m_Control.SetFlags2(ButtonActionControl::NODE_OK_IMMEDIATE);
        Change(&SelectWindow::State_Select);
        return;
    }
    m_IsTextChanged = 0;
    if (m_Control.IsSelectingOk()) {
        m_Cursor = m_Control.GetSelectedIndex();
    } else if (m_Control.IsSelectOkDone()) {
        if (m_Cursor == m_CancelIndex) {
            m_IsCanceled = true;
        }
        Change(&SelectWindow::State_Select);
    } else {
        if (m_Cursor != -1) {
            const ButtonActionNode* node = &m_Nodes[m_Cursor];
            if (node->IsOkOngoing()) {
                m_IsTextChanged = 1;
            }
        }
        const s32 selected = m_Control.GetSelectedIndex();
        if (selected >= 0) {
            s_Cursor = selected;
        } else {
            m_Control.SelectNode(m_CurrentRow, true);
            BsMenuMgr::Get()->m_HandMode = 1;
        }
    }
    if (m_pCursorPane->IsVisible() && m_CurrentRow != s_Cursor) {
        m_CurrentRow = s_Cursor;
        MoveCursor(m_CurrentRow);
        m_IsTextChanged = 1;
    }
    if (Controller::IsTrig(Controller::TOUCH)) {
        BsMenuMgr::Get()->m_HandMode = 0;
    }
}

// the hand cursor on the row of the cursor (inline, name is ours)
inline void SetHandCursor(u8 timer, bool isHand)
{
    BsMenuMgr*& mgr = BsMenuMgr::s_pInstance;
    mgr->m_HandGrabTimer = timer;
    BsMenuMgr::Get()->m_HandMode = isHand;
    mgr->m_CurrentActionNodeIndex = SelectWindow::s_Cursor;
}

// 0x00208D88 選択待ち
void SelectWindow::Enter_Choose()
{
    m_Control.SetFlags(ButtonActionControl::DISABLED, false);
    SetHandCursor(CURSOR_TIMER, true);
}

// 0x00208DD0 選択肢ウインドウＯＵＴ
void SelectWindow::Enter_Close()
{
    m_Control.SetFlags(ButtonActionControl::DISABLED);
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup(s_WindowGroups[m_Kind]), false);
    m_OutAnim.SetFrame(0.0f);
    if (IsAnimSkip()) {
        m_OutAnim.SetLastFrame();
    }
    if (m_IsSlider == 1) {
        if (IsAnimSkip()) {
            m_Button.SetOut();
        } else {
            m_Button.StartOut();
        }
    }
}

// 0x00208EC4 (name is ours)
void SelectWindow::UpdatePattern(const nw::lyt::Size&, const nw::lyt::Size& patternSize)
{
    nw::lyt::Material* material = m_Layout.FindPicture("P_pattern_00")->GetMaterial(0);
    nw::lyt::Material* mat = material;
    const nw::lyt::TexSRT* current = static_cast<const nw::lyt::Material*>(mat)->GetTexSRTAry();
    nw::lyt::TexSRT srt;
    srt.translate = current->translate;
    srt.rotate = current->rotate;
    srt.scale.x = patternSize.height * 0.125f;
    srt.scale.y = patternSize.width * 0.125f;
    mat->GetTexSRTAry()[0] = srt;
    mat->SetCacheDirty();
}

// 0x00208F44 (name is ours)
void SelectWindow::UpdateSlider()
{
    m_Num = 5;
    f32 maxWidth = 0.0f;
    for (s32 i = 0; i < CHOICE_NUM; i++) {
        m_Layout.BindAnimation(&m_TouchAnim, m_Layout.FindGroup(s_Groups[m_Kind][i]), false);
        m_TouchAnim.SetFrame(0.0f);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_TouchAnim, m_Layout.FindGroup(s_Groups[m_Kind][i]), false);
        ChoiceText* text = &m_Texts[i];
        ChoiceText2* text2 = &m_Texts2[i];
        const bool visible = i == SLIDER_TEXT_TOP || i == SLIDER_TEXT_BOTTOM;
        SetFlagVisible(text->pText, visible);
        if (text->pRuby != NULL) {
            SetFlagVisible(text->pRuby, visible);
        }
        if (text2->pText != NULL) {
            SetFlagVisible(text2->pText, visible);
        }
        if (text2->pRuby != NULL) {
            SetFlagVisible(text2->pRuby, visible);
        }
        SetFlagVisible(text->pPane, false);
        if (visible) {
            const f32 width = text->pText->m_Size.width;
            if (width > maxWidth) {
                maxWidth = width;
            }
        }
    }
    if (maxWidth < 48.0f) {
        maxWidth = 48.0f;
    }
    m_pSlider = m_Layout.FindPane("P_anlg_crsl_00");
    m_pSliderTouch = m_Layout.FindPane("B_anlg_crsl_00");
    SetFlagVisible(m_Layout.FindPane("N_anlg_slct"), true);
    nn::math::VEC3 translate = m_pSlider->m_Translate;
    translate.y = SLIDER_TOP - SLIDER_LENGTH * 0.5f;
    m_SliderValue = 0.5f;
    m_pSlider->SetTranslate(translate);
    m_pSliderTouch->SetTranslate(translate);

    const f32 rowHeight = m_Layout.FindPane("B_cntnts_01")->m_Size.height;
    const f32 height = rowHeight + 2.0f;
    nw::lyt::Size windowSize;
    nw::lyt::Size patternSize;
    windowSize.width = maxWidth + 50.0f + 60.0f;
    patternSize.width = maxWidth + 50.0f + 40.0f;
    windowSize.height = m_WindowSize.height + height * static_cast<f32>(m_Num - 1);
    patternSize.height = m_PatternSize.height - 13.0f + height * static_cast<f32>(m_Num - 1);
    m_Layout.FindPicture("P_pattern_00")->m_Size = patternSize;
    UpdatePattern(windowSize, patternSize);
    m_Layout.FindPane("W_slct_00")->m_Size = windowSize;
    const f32 windowX = m_Layout.FindPane("W_slct_00")->m_Translate.x;
    m_Layout.FindPane("W_slct_sh_00")->m_Size = windowSize;
    for (s32 i = 0; i < CHOICE_NUM; i++) {
        if (i == SLIDER_TEXT_TOP || i == SLIDER_TEXT_BOTTOM) {
            const f32 width = maxWidth + 40.0f;
            nw::lyt::Pane* button = m_Layout.FindPane(s_Buttons[0][i]);
            button->m_Size = nw::lyt::Size(width, button->m_Size.height);
            const nn::math::VEC3 row = m_Layout.FindPane(s_Rows[i])->m_Translate;
            const f32 x = std::ceil(windowX - width * 0.5f + 30.0f);
            m_Layout.FindPane(s_Rows[i])->SetTranslate(nn::math::VEC3(x, row.y, row.z));
        }
    }

    // the slider in front of the texts
    const f32 x = m_Layout.FindPane(s_Rows[0])->m_Translate.x;
    const f32 sliderWidth = m_pSlider->m_Size.width;
    translate = m_pSlider->m_Translate;
    translate.x = x - 5.0f;
    m_pSlider->SetTranslate(translate);
    m_pSliderTouch->SetTranslate(translate);
    nn::math::VEC3 line = m_Layout.FindPane("im_scrol_Line_01")->m_Translate;
    line.x = x - 5.0f - sliderWidth * 0.5f;
    m_Layout.FindPane("im_scrol_Line_01")->SetTranslate(line);
    m_CurrentRow = 0;
    m_Unknown0x50C = -1;
    SetFlagVisible(m_pCursorPane, false);
    m_Cursor = -1;
    m_IsCanceled = false;
    m_Button.SetFlags(ButtonActionControl::DISABLED, false);
    BsMenuMgr::s_pInstance->m_Controller.setPadRepeat(BsMenuMgr::INPUT_DPAD_UP | BsMenuMgr::INPUT_DPAD_DOWN, 0, 0);
}

// 0x00209464 選択終了
void SelectWindow::State_Select()
{
    // empty (in the original too)
}

// the cursor pane and the repeat of the cross pad (inline, name is ours)
inline void SelectWindow::SetCursorVisible(bool visible, u8 repeatDelay, u8 repeatPulse)
{
    SetFlagVisible(m_pCursorPane, visible);
    BsMenuMgr::s_pInstance->m_Controller.setPadRepeat(BsMenuMgr::INPUT_DPAD_UP | BsMenuMgr::INPUT_DPAD_DOWN,
                                                      repeatDelay, repeatPulse);
}

// 0x00209468 選択終了
void SelectWindow::Enter_Select()
{
    m_Control.SetFlags(ButtonActionControl::DISABLED);
    SetCursorVisible(false, 20, 5);
}

// 0x002094A4 analog選択肢ウインドウＩＮ
void SelectWindow::State_OpenSlider()
{
    if (m_InAnim.IsDone() && !m_Button.IsBusy()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup(s_WindowGroups[m_Kind]), false);
        Change(&SelectWindow::State_Slider);
    } else {
        m_InAnim.IncreaseFrame();
    }
}

// 0x00209520 analog選択肢ウインドウＩＮ
void SelectWindow::Enter_OpenSlider()
{
    UpdateSlider();
    SetFlagVisible(m_Layout.FindPane(s_Windows[0]), true);
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup(s_WindowGroups[m_Kind]), false);
    m_InAnim.SetFrame(0.0f);
    BsMenuMgr::s_pInstance->m_HandGrabTimer = CURSOR_TIMER_SLIDER;
    BsMenuMgr::s_pInstance->m_CurrentActionNodeIndex = 0;
    if (IsAnimSkip()) {
        m_InAnim.SetLastFrame();
        m_Button.SetIn();
    } else {
        m_Button.StartIn();
    }
}

// (inline, name is ours)
inline void SelectWindow::SetSliderTouched(bool touched)
{
    m_Layout.BindAnimation(&m_TouchAnim, m_Layout.FindGroup("G_anlg_crsl"), false);
    f32 frame;
    if (touched) {
        m_IsSliderTouched = true;
        frame = 1.0f;
    } else {
        m_IsSliderTouched = false;
        frame = 0.0f;
    }
    m_TouchAnim.SetFrame(frame);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_TouchAnim, m_Layout.FindGroup("G_anlg_crsl"), false);
}

// 0x002095D8 選択待ち
void SelectWindow::State_Slider()
{
    nn::math::VEC2 screen;
    nn::math::VEC2 pos;
    if (g_TouchState.isTouch) {
        nn::math::VEC2& touch = m_TouchPosition;
        if (!g_TouchState.prevIsTouch) {
            const sead::Vector2<f32>& pointer = Controller::GetPointer();
            touch.x = pointer.x;
            touch.y = pointer.y;
            m_Layout.ScreenToLayout(touch, &pos);
            if (nw::lyt::IsContain(m_pSliderTouch, pos)) {
                SoundMgr::PlaySound(SE_SYS_SCROLL_BAR_ACTIVE);
                SetSliderTouched(true);
            } else {
                SetSliderTouched(false);
            }
        } else if (g_TouchState.IsHeld() && m_IsSliderTouched == 1) {
            screen.x = g_TouchState.lastX;
            screen.y = g_TouchState.lastY;
            m_Layout.ScreenToLayout(screen, &pos);
            const f32 offset = touch.y - screen.y;
            touch.x = screen.x;
            touch.y = screen.y;
            MoveSlider(offset);
        }
    } else if (g_TouchState.prevIsTouch) {
        SetSliderTouched(false);
    } else if (m_Button.IsSelectOkDone()) {
        BsMenuMgr::s_Result = 1;
        Change(&SelectWindow::State_Select);
    } else if (BsMenuMgr::s_pInstance->IsHold(BsMenuMgr::INPUT_DPAD_UP) ||
               BsMenuMgr::s_pInstance->IsHold(BsMenuMgr::INPUT_CPAD_UP)) {
        MoveSlider(SLIDER_PAD_SPEED);
    } else if (BsMenuMgr::s_pInstance->IsHold(BsMenuMgr::INPUT_DPAD_DOWN) ||
               BsMenuMgr::s_pInstance->IsHold(BsMenuMgr::INPUT_CPAD_DOWN)) {
        MoveSlider(-SLIDER_PAD_SPEED);
    }
}

// 0x002098EC 選択待ち
void SelectWindow::Enter_Slider()
{
    // empty (in the original too)
}

// 0x002098F8 (name is ours)
void SelectWindow::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x00209914 (name is ours)
bool SelectWindow::Setup(u32 kind)
{
    return SetupLayout(kind, font::Mgr::s_pInstance->GetFontName(font::GARDEN_MSG_16)->getCString(),
                       font::Mgr::s_pInstance->GetFont(font::GARDEN_MSG_16),
                       font::Mgr::s_pInstance->GetFontName(font::GARDEN_RUBY)->getCString(),
                       font::Mgr::s_pInstance->GetFont(font::GARDEN_RUBY));
}

// 0x002099BC (name is ours)
bool SelectWindow::SetupLayout(u32 kind, const char* fontName, const nw::font::Font* font, const char* fontName2,
                               const nw::font::Font* font2)
{
    if (m_IsSetup == 1) {
        return true;
    }
    char path[64];
    m_Kind = kind;
    if (kind == KIND_COMMON) {
        sprintf(path, "Layout/selWin/%s.arc", s_LayoutNames[KIND_COMMON]);
        if (!m_Reader.ReadArc(path)) {
            return false;
        }
    } else {
        m_Reader.SetData(s_Archive.m_pData, ".");
    }
    m_Layout.SetArcResAccReader(&m_Reader);
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fontName, font);
    if (fontName2 != NULL) {
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fontName2, font2);
    }
    sprintf(path, "%s.bclyt", s_LayoutNames[m_Kind]);
    m_Layout.Build(path, NULL, CMD_CACHE_SIZE);
    m_Layout.m_Layer = LAYOUT_LAYER;
    m_InAnim.Initialize(s_InOutAnims[m_Kind][0], &m_Reader);
    m_OutAnim.Initialize(s_InOutAnims[m_Kind][1], &m_Reader);
    m_TouchAnim.Initialize(s_SelectAnims[m_Kind], &m_Reader);
    SetupPanes();
    Start("SelectWindow", s_StateInfos, 7);
    m_IsSetup = true;
    return true;
}

// 0x00209C48 (name is ours)
bool SelectWindow::Release()
{
    if (m_Kind == KIND_COMMON) {
        m_Reader.Clear();
    }
    m_Layout.UnbindAllAnimation();
    if (m_Kind == KIND_NORMAL) {
        m_Button.Finalize();
    }
    return true;
}

// 0x00209C80 (name is ours)
void SelectWindow::Update()
{
    Call();
    m_Control.Update();
    if (m_Kind == KIND_NORMAL) {
        m_Button.Update();
    }
    m_Layout.Animate();
}

// 0x00209D2C (name is ours)
bool SelectWindow::LoadArchive()
{
    ssys::ma::Allocator* allocator = ssys::ma::lyt::GetDeviceAllocator();
    return s_Archive.Read("Layout/selWin/slct_win.arc", allocator->m_pHeap, 0x80);
}

// 0x00209D88 (name is ours)
void SelectWindow::SetupPanes()
{
    ButtonActionControl::Description desc = {
        &m_Reader,
        &m_Layout,
        static_cast<nw::lyt::Bounding*>(m_Layout.FindPane("W_slct_00")),
        s_TouchAnims[m_Kind],
        s_SelectAnims[m_Kind],
        s_TouchOkAnims[m_Kind],
        s_SelectOkAnims[m_Kind],
        CURSOR_TIMER,
        NULL,
    };
    m_Control.Initialize(desc, NULL);
    for (s32 i = 0; i < CHOICE_NUM; i++) {
        if (s_Buttons[m_Kind][i] != NULL) {
            ButtonActionNode::Info info = {
                m_Layout.FindPane(s_Buttons[m_Kind][i]), m_Layout.FindGroup(s_Groups[m_Kind][i]),
                nn::math::VEC2(0.0f, 0.0f), 0, i, NULL,
            };
            m_Nodes[i].Initialize(info);
            m_Control.AddNode(&m_Nodes[i], true);
        }
    }
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR_PERMANENT |
                         ButtonActionControl::ENABLE_NODE_SHORTCUT;
    m_Control.InitializeCursor(true);
    m_Control.SetCursor(true);
    m_Control.SetFlags(ButtonActionControl::FLAG_100);
    if (m_Kind == KIND_NORMAL) {
        m_PatternSize = m_Layout.FindPicture("P_pattern_00")->m_Size;
        m_Button.Initialize();
        m_Button.m_pLayout = &m_Layout;
        m_Button.SetText(TEXT_BUTTON, "SYS_2D_UI");
        m_Button.SetDecide(true);
        m_Button.SetPane(m_Layout.FindPane("N_cmnbtn_pos"));
        m_Button.SetInput(BsMenuMgr::INPUT_A);
        m_Button.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_NODE_SHORTCUT;
        m_Button.SetFlags(ButtonActionControl::ENABLE_BUTTON_SHORTCUT);
    } else {
        nn::math::VEC3 translate = m_Layout.FindPane("N_slct_00")->m_Translate;
        translate.y += 5.0f;
        m_Layout.FindPane("N_slct_00")->SetTranslate(translate);
    }
    for (s32 i = 0; i < CHOICE_NUM; i++) {
        if (s_Texts[m_Kind][i] != NULL) {
            m_Texts[i].pText = m_Layout.FindTextBox(s_Texts[m_Kind][i]);
            m_Texts[i].pRuby = m_Layout.FindTextBox(s_Rubies[m_Kind][i]);
            m_Texts[i].pPane = m_Layout.FindPane(s_Lines[m_Kind][i]);
            m_Texts2[i].pText = m_Layout.FindTextBox(s_Shadows[m_Kind][i]);
            m_Texts2[i].pRuby = m_Layout.FindTextBox(s_ShadowRubies[m_Kind][i]);
            m_Texts2[i].pPane = NULL;
        } else {
            m_Texts[i].pText = NULL;
            m_Texts[i].pRuby = NULL;
            m_Texts[i].pPane = NULL;
            m_Texts2[i].pText = NULL;
            m_Texts2[i].pRuby = NULL;
            m_Texts2[i].pPane = NULL;
        }
    }
    m_pCursorPane = m_Layout.FindPane("N_slct_00");
    m_Num = -1;
    m_Cursor = -1;
    m_WindowSize = m_Layout.FindPane("W_slct_00")->m_Size;
    m_IsSlider = false;
    m_Layout.Animate();
    SetFlagVisible(m_Layout.FindPane(s_Windows[m_Kind]), false);
}

// 0x0020A18C (name is ours)
void SelectWindow::OpenWithCancel(s32 cancel)
{
    if (IsState(&SelectWindow::State_Wait)) {
        m_CancelIndex = cancel;
        Change(&SelectWindow::State_Open);
    }
}

// 0x00208E64 (name is ours)
void SelectWindow::Open(s32 cancel)
{
    if (IsState(&SelectWindow::State_Wait)) {
        m_CancelIndex = cancel;
        m_IsSlider = true;
        Change(&SelectWindow::State_OpenSlider);
    }
}

// 0x002082FC (name is ours)
void SelectWindow::Close()
{
    Change(&SelectWindow::State_Close);
}

// 0x0020A254 (name after the RTTI)
SelectWindow::SelectWindow()
    : m_pCursorPane(NULL), m_pSlider(NULL), m_pSliderTouch(NULL), m_Kind(KIND_NORMAL), m_Num(-1), m_Cursor(-1),
      m_CurrentRow(0), m_Unknown0x50C(-1), m_CancelIndex(-1), m_IsCanceled(false), m_WindowSize(0.0f, 0.0f),
      m_PatternSize(0.0f, 0.0f), m_IsSlider(false), m_SliderValue(0.0f), m_IsSliderTouched(false), m_IsSetup(false),
      m_IsNoCancelSound(0), m_IsTextChanged(0)
{
    m_RequestCursor = -1;
}

// 0x0082AD88 slot 0x08
const char* SelectWindow::GetName(Func func) const
{
    return FindName(func);
}

// 0x007131DC (name is ours)
bool SelectWindow::IsClosed()
{
    return IsState(&SelectWindow::State_Select);
}

// 0x0071322C (name is ours)
bool SelectWindow::IsBusy()
{
    return IsState(&SelectWindow::State_Close) | IsState(&SelectWindow::State_Open);
}

// 0x00818154 (name is ours)
template void state::Mode<SelectWindow>::Change(Func func);
