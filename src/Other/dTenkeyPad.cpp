#include "Other/dTenkeyPad.h"

#include "Bs/dBsMenuAtm.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "font/dMgr.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dPaneVisible.h"
#include "script/dTalkSystem.h"
#include "script/dWordCPtr.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

namespace {
// the command cache size and the layer of the layout
const u32 CMD_CACHE_SIZE = 0x5400;
const u8 LAYOUT_LAYER = 137;
// the frames of the hand cursor of the buttons
const s32 CURSOR_TIMER = 7;
// the speech sound of the secret digits (the PIN)
const u32 SPEECH_SECRET = 158;
// the pan of a button: its x on the screen of 320 dots
const f32 PAN_SCALE = 1.0f / 320.0f;

// the base position of a pane (the bits of nw::lyt::Pane::m_BasePosition)
inline f32 GetCenterX(const nw::lyt::Pane* pane)
{
    f32 x = pane->m_GlbMtx.m[0][3];
    const u8 horizontal = pane->GetBasePositionH();
    if (horizontal == 0) {
        x += pane->m_Size.width * 0.5f;
    } else if (horizontal == 2) {
        x -= pane->m_Size.width * 0.5f;
    }
    return x;
}
} // namespace

// 0x0095D434
const char* TenkeyPad::s_ButtonNames[BUTTON_NUM] = {
    "B_nmBtn_00", "B_nmBtn_001", "B_nmBtn_02", "B_nmBtn_03", "B_nmBtn_04", "B_nmBtn_05",
    "B_nmBtn_06", "B_nmBtn_07", "B_nmBtn_08", "B_nmBtn_09", "B_nmBtn_C",  "B_nmBtn_B",
};
// 0x0095D464
const char* TenkeyPad::s_TextNames[TEXT_NUM] = {
    "T_btn_00", "T_btn_01", "T_btn_02", "T_btn_03", "T_btn_04", "T_btn_05",
    "T_btn_06", "T_btn_07", "T_btn_08", "T_btn_09", "T_btn_C",
};
// 0x0095D490
const char* TenkeyPad::s_GroupNames[BUTTON_NUM] = {
    "G_nmBtn_00", "G_nmBtn_01", "G_nmBtn_02", "G_nmBtn_03", "G_nmBtn_04", "G_nmBtn_05",
    "G_nmBtn_06", "G_nmBtn_07", "G_nmBtn_08", "G_nmBtn_09", "G_nmBtn_C",  "G_nmBtn_B",
};
// 0x0095D4C0
const char16* TenkeyPad::s_DigitTexts[TEXT_NUM] = {
    L"0", L"1", L"2", L"3", L"4", L"5", L"6", L"7", L"8", L"9", L"C",
};

// 0x00891228
const TenkeyPad::Info TenkeyPad::s_StateInfos[4] = {
    {"待機", &TenkeyPad::Trans_Wait, &TenkeyPad::State_Wait},
    {"In", &TenkeyPad::Trans_In, &TenkeyPad::State_In},
    {"Out", &TenkeyPad::Trans_Out, &TenkeyPad::State_Out},
    {"Select", &TenkeyPad::Trans_Select, &TenkeyPad::State_Select},
};

// 0x006F5EBC (name is ours)
s8 TenkeyPad::GetNextDigitNum()
{
    s8 num = m_DigitNum;
    if (m_Control.IsSelectOkDone() || m_Control.IsSelectOkOngoing()) {
        const s32 index = m_Control.GetPressedIndex();
        if (index == BUTTON_CLEAR) {
            num = 0;
        } else if (index == BUTTON_BACK) {
            num = num - 1;
        }
    }
    return num;
}

// 0x006F5F2C (name is ours)
void TenkeyPad::OnPress(s32 index)
{
    if (index < 0) {
        return;
    }
    const f32 pan = GetCenterX(m_Layout.FindPane(s_ButtonNames[index])) * PAN_SCALE * 2.0f;
    // the sounds of the software keyboard (the ATM set for m_Mode 1)
    SeID ngSe = SE_SYS_SWK_ERROR;
    SeID backSe = SE_SYS_SWK_BACKSPACE;
    SeID clearSe = SE_SYS_SWK_VALUE_CLEAR;
    if (m_Mode == MODE_ATM) {
        ngSe = SE_SYS_SWK_ATM_ERROR;
        backSe = SE_SYS_SWK_ATM_BACKSPACE;
        clearSe = SE_SYS_SWK_ATM_VALUE_CLEAR;
    }
    if (index == BUTTON_CLEAR) {
        SoundMgr::PlaySound(m_Value == 0 ? ngSe : clearSe, pan);
        m_Value = 0;
        m_DigitNum = 0;
        m_Buttons[BUTTON_BACK].m_IsActive = false;
        SetFlagVisible(m_pBackPane, false);
    } else if (index == BUTTON_BACK) {
        SoundMgr::PlaySound(backSe, pan);
        m_Value /= 10;
        m_DigitNum = m_DigitNum - 1;
        if (m_DigitNum == 0) {
            m_Buttons[BUTTON_BACK].m_IsActive = false;
            SetFlagVisible(m_pBackPane, false);
        }
    } else {
        if (m_IsFirstInput == true) {
            m_IsFirstInput = false;
            m_Value = index;
        } else {
            m_Value = m_Value * 10 + index;
        }
        if (m_IsDigitMode == true) {
            if (m_DigitMax > m_DigitNum) {
                m_DigitNum = m_DigitNum + 1;
                SoundMgr::SPlaySpeechChar(script::CharToSpeechSound(m_IsSecret == true ? SPEECH_SECRET : s_DigitTexts[index][0]), pan);
            } else {
                m_Value /= 10;
                SoundMgr::PlaySound(ngSe, pan);
            }
            m_Buttons[BUTTON_BACK].m_IsActive = true;
            SetFlagVisible(m_pBackPane, true);
        } else if (m_Value <= m_Max) {
            SoundMgr::SPlaySpeechChar(script::CharToSpeechSound(m_IsSecret == true ? SPEECH_SECRET : s_DigitTexts[index][0]), pan);
        } else {
            m_Value = m_Max;
            SoundMgr::PlaySound(ngSe, pan);
        }
    }
    m_Control.UnselectCurrent();
    m_Control.Reset();
}

// 0x006F6204 待機
void TenkeyPad::State_Wait()
{
    // empty (in the original too)
}

// 0x006F6208 待機
void TenkeyPad::Trans_Wait()
{
    // empty (in the original too)
}

// 0x006F620C (name is ours)
void TenkeyPad::SetDigitMode(s8 maxDigits)
{
    m_IsDigitMode = true;
    m_DigitMax = maxDigits;
    m_DigitNum = 0;
}

// 0x006F6224 (name is ours)
void TenkeyPad::Disable()
{
    m_Control.m_Flags |= ButtonActionControl::DISABLED;
    m_IsDisabled = true;
}

// 0x006F623C In
void TenkeyPad::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
        m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
        Change(&TenkeyPad::State_Select);
        return;
    }
    m_InAnim.IncreaseFrame();
}

// 0x006F62B0 In
void TenkeyPad::Trans_In()
{
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    m_InAnim.SetFrame(0.0f);
    if (m_Value != 0) {
        m_IsFirstInput = true;
    }
}

// 0x006F630C Out
void TenkeyPad::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
        Change(&TenkeyPad::State_Wait);
        return;
    }
    m_OutAnim.IncreaseFrame();
}

// 0x006F6374 Out
void TenkeyPad::Trans_Out()
{
    if (BsMenuMgr::Get()->m_HandMode == 1) {
        BsMenuMgr::Get()->m_pBsHandCursor->Disable();
        BsMenuMgr::Get()->m_HandMode = 0;
    }
    m_Control.m_Flags |= ButtonActionControl::DISABLED;
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
    m_OutAnim.SetFrame(0.0f);
}

// 0x006F63F0 Select
void TenkeyPad::State_Select()
{
    if (m_Control.IsSelectOkDone()) {
        OnPress(m_Control.GetPressedIndex());
    }
}

// 0x006F642C Select
void TenkeyPad::Trans_Select()
{
    // empty (in the original too)
}

// 0x006F6430 (name is ours)
void TenkeyPad::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x006F644C (name is ours)
bool TenkeyPad::Setup()
{
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                    fonts->GetFont(font::GARDEN_MSG_16));
    m_Layout.m_pArcReader = &m_Reader;
    m_Layout.Build("nmbr_key.bclyt", NULL, CMD_CACHE_SIZE);
    m_Layout.m_Layer = LAYOUT_LAYER;
    m_InAnim.Initialize("nmbr_key_in.bclan", &m_Reader);
    m_OutAnim.Initialize("nmbr_key_out.bclan", &m_Reader);
    m_pBackPane = m_Layout.FindPane("N_nmBtn_B");
    SetupButtons();
    for (s32 i = 0; i < TEXT_NUM; i++) {
        m_Texts[i].SetTextBoxes(m_Layout.FindTextBox(s_TextNames[i]), NULL);
        const script::WordCPtr digit(s_DigitTexts[i], 2);
        m_Texts[i].SetText(&digit);
        m_Texts[i].CommitText();
    }
    m_Layout.Animate();
    m_Max = 0;
    m_Value = 0;
    m_DigitNum = 0;
    Start("TenkeyPad", s_StateInfos, 4);
    return true;
}

// 0x006F6674 (name is ours)
bool TenkeyPad::Finalize()
{
    m_Reader.Clear();
    m_Layout.UnbindAllAnimation();
    return true;
}

// 0x006F6694 (name is ours)
void TenkeyPad::Update()
{
    if (!m_IsDisabled) {
        if (BsMenuMgr::Get()->m_HandMode == 1) {
            if (BsMenuMgr::Get()->m_HandMode == 0) {
                BsMenuMgr::Get()->m_pBsHandCursor->Enable();
                BsMenuMgr::Get()->m_HandMode = 1;
            }
        } else if (BsMenuMgr::Get()->m_HandMode == 1) {
            BsMenuMgr::Get()->m_pBsHandCursor->Disable();
            BsMenuMgr::Get()->m_HandMode = 0;
        }
        m_Control.Update();
    }
    Call();
    m_Layout.Animate();
}

// 0x006F67CC (name is ours)
bool TenkeyPad::ReadArchive()
{
    return m_Reader.ReadArc("Layout/common/nmbr_key.arc");
}

// 0x006F67F4 (name is ours)
void TenkeyPad::SetupButtons()
{
    ButtonActionControl& control = m_Control;
    ButtonActionControl::Description desc = {
        &m_Reader,
        &m_Layout,
        NULL,
        "nmbr_key_touch.bclan",
        "nmbr_key_select.bclan",
        "nmbr_key_touch_ok.bclan",
        "nmbr_key_select_ok.bclan",
        CURSOR_TIMER,
        NULL,
    };
    control.Initialize(desc, NULL);
    SeID se = SE_SYS_SWK_KEY;
    if (m_Mode == MODE_ATM) {
        se = SE_SYS_SWK_ATM_KEY;
    }
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        ButtonActionNode::Info info;
        info.pane = m_Layout.FindPane(s_ButtonNames[i]);
        info.group = m_Layout.FindGroup(s_GroupNames[i]);
        info.pos = nn::math::VEC2(0.0f, 0.0f);
        info.input = 0;
        info.index = i;
        info.cursorCallback = NULL;
        m_Buttons[i].Initialize(info);
        m_Buttons[i].m_Se = se;
        m_Buttons[i].m_SoundEnabled = true;
        m_Buttons[i].m_SoundMode = false;
        m_Buttons[i].m_OkSoundEnabled = false;
        control.AddNode(&m_Buttons[i], true);
    }
    control.m_Flags2 &= ~(ButtonActionControl::ENABLE_CURSOR_PERMANENT | ButtonActionControl::CAN_RELEASE);
    m_Buttons[BUTTON_BACK].m_IsActive = false;
    SetFlagVisible(m_pBackPane, false);
    BsMenuMgr::Get()->m_pBsHandCursor->Disable();
}

// 0x006F69B0 window In
// (a state of the ATM menu in this file: falls into TenkeyPad::StartIn)
void BsMenuAtm::Trans_WindowIn()
{
    m_Window.StartIn();
    m_Tenkey.StartIn();
}

// 0x006F69D0 (name is ours)
void TenkeyPad::StartIn()
{
    if (IsState(&TenkeyPad::State_Wait)) {
        Change(&TenkeyPad::State_In);
    }
}

// 0x006F6A24 window Out
// (a state of the ATM menu in this file: falls into TenkeyPad::StartOut)
void BsMenuAtm::Trans_WindowOut()
{
    m_Window.StartOut();
    m_Tenkey.StartOut();
}

// 0x006F6A44 (name is ours)
void TenkeyPad::StartOut()
{
    if (IsState(&TenkeyPad::State_Wait) || IsState(&TenkeyPad::State_Select)) {
        Change(&TenkeyPad::State_Out);
    }
}

// 0x006F6B4C slot 0x00
// 0x006F6ACC (deleting dtor)
TenkeyPad::~TenkeyPad()
{
    // (only the members are destroyed)
}

// 0x00771B84
bool TenkeyPad::IsBusy() const
{
    return (GetState() == &TenkeyPad::State_Out) | (GetState() == &TenkeyPad::State_In);
}
