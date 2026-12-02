#include "Bs/dBsMenuLetterEditer.h"

#include "Bs/dBsMenuLetterMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "Bs/dBsSkb.h"
#include "Other/dProcMgr.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordPtr.h"
#include "script/dWordPtrSv.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "sys/dSwkbd.h"

extern const ProcName PROC_BS_SKB;
// (name is ours) two values of the keyboard that BsMenuMgr keeps
extern u32 g_Unknown98D508[3];

namespace {
// the layer of the layout
const u8 LAYOUT_LAYER = 150;
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x4000;
// the cursor timer of the melody button
const s32 CURSOR_TIMER = 7;
// the longest text of a letter
const u16 LETTER_LENGTH_MAX = 192;
const u32 LETTER_WORD_SIZE = 193;
// BsMenuMgr::s_Unknown950D28 after a letter was written
const u8 AFTER_LETTER = 6;
} // namespace

// 0x0084BBCC
const BsMenuLetterEditer::Info BsMenuLetterEditer::s_StateInfos[5] = {
    {"作成中", &BsMenuLetterEditer::Trans_Edit, &BsMenuLetterEditer::State_Edit},
    {"キーボード Out", &BsMenuLetterEditer::Trans_KeyboardOut, &BsMenuLetterEditer::State_KeyboardOut},
    {"メロディの生成", &BsMenuLetterEditer::Trans_OpenMelody, &BsMenuLetterEditer::State_OpenMelody},
    {"メロディ", &BsMenuLetterEditer::Trans_Melody, &BsMenuLetterEditer::State_Melody},
    {"終了", &BsMenuLetterEditer::Trans_End, &BsMenuLetterEditer::State_End},
};

// 0x002DA598 作成中
void BsMenuLetterEditer::State_Edit()
{
    if (m_pSkb == NULL) {
        m_pSkb = static_cast<BsSkb*>(ProcMgr::Create(PROC_BS_SKB, this, 0, PROC_TYPE_BASE));
        if (m_pSkb != NULL) {
            m_pSkb->m_IsResultUsed = true;
        }
        return;
    }
    UpdateMelodyButton();
    if (BsSkb::s_pInstance == NULL) {
        return;
    }
    if (m_HasMelody == true && (BsMenuTab::s_Flags & BsMenuTab::FLAG_80)) {
        // the melody button closes the keyboard
        if (m_Control.IsSelectingOk()) {
            m_pSkb->SetInputEnabled(true);
        } else if (m_Control.IsSelectOkDone()) {
            Change(&BsMenuLetterEditer::State_KeyboardOut);
        }
    }
    const u8 check = BsMenuLetterMgr::s_pInstance->m_TextCheck;
    m_TextCheck = check;
    if (check != BsSkb::TEXT_CHECK_NONE) {
        Change(&BsMenuLetterEditer::State_KeyboardOut);
    }
}

// 0x002DA6A0 作成中
void BsMenuLetterEditer::Trans_Edit()
{
    BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    BsMenuMgr::Get()->m_HandMode = 0;
    SetupKeyboard();
    m_pSkb = static_cast<BsSkb*>(ProcMgr::Create(PROC_BS_SKB, this, 0, PROC_TYPE_BASE));
    if (m_pSkb != NULL) {
        m_pSkb->m_IsResultUsed = true;
    }
    BsMenuLetterMgr::s_pInstance->m_TextCheck = BsSkb::TEXT_CHECK_NONE;
}

// 0x002DA718 (name is ours)
void BsMenuLetterEditer::SetupKeyboard()
{
    sys::KeyboardParam& param = sys::g_KeyboardParam;
    param.acceptMode = 0;
    param.flags = 0;
    param.maxLength = LETTER_LENGTH_MAX;
    sys::g_KeyboardKind = sys::KEYBOARD_KIND_LETTER;
    param.isNewlineAllowed = true;
    param._unknown0x004 = 1;
    param._unknown0x115[5] = 0;
    param._unknown0x115[7] = 1;
    g_Unknown98D508[0] = SYS_2D_UI_BUTTON_QUIT;
    g_Unknown98D508[1] = SYS_2D_UI_BUTTON_CHECK;
    BsMenuLetterMgr* mgr = BsMenuLetterMgr::s_pInstance;
    sys::g_pTextBuffer = const_cast<wchar_t*>(mgr->m_Text.getCString());
    sys::g_IsBufferOwned = false;
    // the text of the letter into the buffer
    script::WordPtr text(reinterpret_cast<char16*>(const_cast<wchar_t*>(BsMenuLetterMgr::s_pInstance->m_Text.getCString())),
                         LETTER_WORD_SIZE);
    script::WordPtrSv body = BsMenuLetterMgr::s_pInstance->m_Mail.GetBody();
    static_cast<script::IWord&>(text).Copy(body);
    sys::g_pInitialText = const_cast<wchar_t*>(BsMenuLetterMgr::s_pInstance->m_Text.getCString());
    if (m_HasMelody == true) {
        // the melody button stays out
        m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
        m_InAnim.SetFrame(0.0f);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
        m_Control.m_Flags |= ButtonActionControl::DISABLED;
        m_IsIdle = false;
    }
}

// 0x002DA8C4 終了
void BsMenuLetterEditer::State_End()
{
    // empty (in the original too)
}

// 0x002DA8C8 メロディ
void BsMenuLetterEditer::State_Melody()
{
    if (BsMenuMgr::s_Result != BsMenuMgr::RESULT_NONE) {
        Change(&BsMenuLetterEditer::State_Edit);
    }
}

// 0x002DA8F8 終了
void BsMenuLetterEditer::Trans_End()
{
    m_IsDone = true;
}

// 0x002DA904 メロディ
void BsMenuLetterEditer::Trans_Melody()
{
    // empty (in the original too)
}

// 0x002DA908 (name is ours)
void BsMenuLetterEditer::StartMelodyButtonIn()
{
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    m_InAnim.SetFrame(0.0f);
    m_Layout.Animate();
    m_Control.m_Flags |= ButtonActionControl::DISABLED;
    m_IsIdle = false;
    m_IsIn = true;
    m_IsAnimating = true;
}

// 0x002DA978 (name is ours)
void BsMenuLetterEditer::StartMelodyButtonOut()
{
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.Animate();
    m_Control.m_Flags |= ButtonActionControl::DISABLED;
    m_IsIdle = false;
    m_IsAnimating = true;
    m_IsIn = false;
}

// 0x002DA9F0 (name is ours)
void BsMenuLetterEditer::UpdateMelodyButton()
{
    if (!m_IsAnimating) {
        return;
    }
    if (m_IsIn == true) {
        if (!m_InAnim.IsDone()) {
            m_InAnim.IncreaseFrame();
            return;
        }
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    } else {
        if (!m_OutAnim.IsDone()) {
            m_OutAnim.IncreaseFrame();
            return;
        }
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
        m_Control.Reset();
        m_Control.UnselectActive();
    }
    m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
    m_IsIdle = true;
    m_IsAnimating = false;
}

// 0x002DAAE0 メロディの生成
void BsMenuLetterEditer::State_OpenMelody()
{
    if (BsMenuMgr::OpenNextMelody1()) {
        Change(&BsMenuLetterEditer::State_Melody);
    }
}

// 0x002DAB0C メロディの生成
void BsMenuLetterEditer::Trans_OpenMelody()
{
    // empty (in the original too)
}

// 0x002DAB10 キーボード Out
void BsMenuLetterEditer::State_KeyboardOut()
{
    if (m_TextCheck != BsSkb::TEXT_CHECK_OK && m_HasMelody == true && m_IsIdle == false) {
        // the melody button goes out
        if (m_OutAnim.IsDone()) {
            m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
            m_Control.Reset();
            m_Control.UnselectActive();
            m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
            m_IsIdle = true;
        } else {
            m_OutAnim.IncreaseFrame();
        }
    }
    if (BsSkb::s_pInstance != NULL || m_IsIdle != true) {
        return;
    }
    const u8 check = m_TextCheck;
    m_pSkb = NULL;
    if (check == BsSkb::TEXT_CHECK_OK) {
        BsMenuLetterMgr::s_pInstance->StoreLetter();
        BsMenuMgr::s_Unknown950D28 = AFTER_LETTER;
        Change(&BsMenuLetterEditer::State_End);
    } else if (check == BsSkb::TEXT_CHECK_NG) {
        BsMenuLetterMgr::s_pInstance->ClearText();
        Change(&BsMenuLetterEditer::State_End);
    } else {
        Change(&BsMenuLetterEditer::State_OpenMelody);
    }
}

// 0x002DAC58 キーボード Out
void BsMenuLetterEditer::Trans_KeyboardOut()
{
    if (m_TextCheck != BsSkb::TEXT_CHECK_OK) {
        static_cast<MenuBase*>(m_pSkb)->OnClose();
    } else {
        m_pSkb->Close();
    }
    m_IsIdle = true;
    if (m_TextCheck != BsSkb::TEXT_CHECK_OK && m_HasMelody == true) {
        m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
        m_OutAnim.SetFrame(0.0f);
        m_Layout.Animate();
        m_Control.m_Flags |= ButtonActionControl::DISABLED;
        m_IsIdle = false;
    }
}

// 0x002DAD18 slot 0x30
oml::framework::Result BsMenuLetterEditer::Draw()
{
    if (m_HasMelody == true) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DAD44 slot 0x0C
oml::framework::Result BsMenuLetterEditer::Initialize()
{
    if (!m_Reader.ReadArc("Layout/Letter/ltr.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    m_Layout.m_pArcReader = &m_Reader;
    m_Layout.Build("ltr_mldy.bclyt", NULL, CMD_CACHE_SIZE);
    m_InAnim.Initialize("ltr_mldy_in.bclan", &m_Reader);
    m_OutAnim.Initialize("ltr_mldy_out.bclan", &m_Reader);
    m_Layout.m_Layer = LAYOUT_LAYER;
    ButtonActionControl::Description description = {
        &m_Reader,
        &m_Layout,
        NULL,
        "ltr_mldy_touch.bclan",
        "ltr_mldy_select.bclan",
        "ltr_mldy_touch_ok.bclan",
        "ltr_mldy_select_ok.bclan",
        CURSOR_TIMER,
        NULL,
    };
    m_Control.Initialize(description, NULL);
    ButtonActionNode::Info info;
    info.pane = m_Layout.FindPane("B_mld_btn");
    info.group = m_Layout.FindGroup("G_btn");
    info.pos.x = 0.0f;
    info.pos.y = 0.0f;
    info.input = 0;
    info.index = 0;
    info.cursorCallback = NULL;
    m_MelodyButton.Initialize(info);
    m_MelodyButton.m_SeOk = SE_SYS_DECIDE_S;
    m_MelodyButton.m_OkSoundEnabled = true;
    m_Control.AddNode(&m_MelodyButton, true);
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH;
    if (BsMenuLetterMgr::s_pInstance->m_Mail.Func75910C()) {
        m_HasMelody = true;
    }
    Start("BsMenuLetterEditer", s_StateInfos, 5);
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DAFF8 slot 0x24
oml::framework::Result BsMenuLetterEditer::Calc()
{
    Call();
    if (m_HasMelody == true) {
        m_Control.ButtonActionControl::Update();
    }
    m_Layout.Animate();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DB0A0 slot 0x18
oml::framework::Result BsMenuLetterEditer::Finalize()
{
    m_Layout.UnbindAllAnimation();
    m_Reader.Clear();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DB138 slot 0x00
// 0x002DB0C0 (deleting dtor)
// 0x00777900 (thunk)
// 0x00777888 (deleting thunk)
BsMenuLetterEditer::~BsMenuLetterEditer()
{
    // (only the members are destroyed)
}

// 0x007F10A8
template oml::framework::Process* oml::framework::Process::Create<BsMenuLetterEditer>();
