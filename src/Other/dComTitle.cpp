#include "Other/dComTitle.h"

#include "Bs/dBsMenuNumberInput.h"
#include "event/dEventBase.h"

#include "font/dMgr.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dPaneVisible.h"
#include "Other/dRegion.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordCPtr.h"
#include "script/dWordFix.h"
#include "script/dWordNumDigit.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

namespace {
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x4800;
// the layer of the window
const u8 LAYOUT_LAYER = 153;
} // namespace

// 0x00858B58
const ComTitle::Info ComTitle::s_StateInfos[3] = {
    {"待機", &ComTitle::Trans_Wait, &ComTitle::State_Wait},
    {"Title IN", &ComTitle::Trans_In, &ComTitle::State_In},
    {"Title OUT", &ComTitle::Trans_Out, &ComTitle::State_Out},
};

// 0x006A377C (name is ours)
void ComTitle::SetText(s32 label)
{
    script::WordFix<64> word;
    script::UiMgr* ui = script::UiMgr::s_pInstance;
    ui->Begin(NULL);
    ui->ReadWord(&word, "SYS_2D_UI", label, 0);
    ui->End();
    m_Title.SetText(&word);
    m_Title.CommitText();
}

// 0x006A3860 待機
void ComTitle::State_Wait()
{
    // empty (in the original too)
}

// 0x006A3864 待機
void ComTitle::Trans_Wait()
{
    // empty (in the original too)
}

// 0x006A3868 (name is ours)
void ComTitle::SetNumber(s64 value, s32 decimals)
{
    if (value == m_Value && m_Decimals == decimals) {
        return;
    }
    ::Layout* layout = &m_Layout;
    if (m_IsTurnips == 1) {
        SetFlagVisible(layout->FindTextBox("T_2_keta"), value != 0);
    }
    script::WordNumDigit number;
    if (m_IsBells == 1) {
        number.Func312CD4(static_cast<s32>(value), 7, 5, GetRegion() == event::REGION_EUROPE_GERMAN ? 1 : 4);
        m_Main.SetText(&number);
        m_Main.CommitText();
    } else {
        const u64 tenfold = static_cast<u64>(value) * 10;
        if (m_IsTurnips == 1) {
            // the number with one more digit, the last one cut off
            number.Func312CD4(static_cast<s32>(tenfold), 10, 10, 4);
            const u32 length = number.GetLength();
            static_cast<script::IWord&>(number).GetWord()[length - 1] = 0;
            m_Main.SetText(&number);
            m_Main.CommitText();
        } else if (!m_IsAddress) {
            if (decimals > 0) {
                // only the first digits of the PIN
                char16 pin[4];
                pin[0] = L'0';
                pin[1] = L'0';
                pin[2] = L'0';
                pin[3] = L'0';
                pin[decimals] = 0;
                const script::WordCPtr word(pin, 5);
                m_Main.SetText(&word);
            } else {
                m_Main.SetText(&number);
            }
            m_Main.CommitText();
        } else {
            // the address: three groups of four digits, the missing digits blank
            u64 rest = static_cast<u64>(value);
            for (s32 i = 12 - decimals; i > 0; i--) {
                rest *= 10;
            }
            script::WordFix<16> empty;
            u64 divisor = 100000000;
            s32 left = decimals;
            for (s32 i = 0; i < 3; i++) {
                s32 group = static_cast<s32>(rest / divisor);
                rest %= divisor;
                s32 digits;
                if (left >= 4) {
                    digits = 4;
                    left -= 4;
                } else {
                    for (s32 k = 4 - left; k > 0; k--) {
                        group /= 10;
                    }
                    digits = left;
                    left = 0;
                }
                if (digits > 0) {
                    number.Func312CD4(group, digits, 6, 4);
                    m_pLines[i]->SetText(&number);
                } else {
                    m_pLines[i]->SetText(&empty);
                }
                m_pLines[i]->CommitText();
                divisor /= 10000;
            }
        }
    }
    layout->Animate();
    m_Decimals = decimals;
    m_Value = value;
}

// 0x006A3C90 Title IN
void ComTitle::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("A00_win_msg"), false);
        m_Layout.Animate();
        Change(&ComTitle::State_Wait);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x006A3D1C Title IN
void ComTitle::Trans_In()
{
    SetFlagVisible(m_Layout.FindPane("N_all"), true);
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("A00_win_msg"), false);
    m_InAnim.SetFrame(0.0f);
}

// 0x006A3D9C (name is ours)
void ComTitle::Set(s32 kind, s32 iconFrame, s32 label)
{
    ::Layout* layout = &m_Layout;
    layout->BindAnimation(&m_IconAnim, layout->FindGroup("B00_icn"), false);
    m_IconAnim.SetFrame(static_cast<f32>(iconFrame));
    layout->Animate();
    layout->UnbindAnimation(&m_IconAnim, layout->FindGroup("B00_icn"), false);
    SetText(label);
    f32 msgPos = 0.0f;
    script::WordNumDigit number;
    script::WordFix<16> word;
    script::UiMgr* ui = script::UiMgr::s_pInstance;
    switch (kind) {
    case KIND_TURNIPS: {
        msgPos = 1.0f;
        m_IsTurnips = true;
        SetFlagVisible(layout->FindPane("N_kabu"), true);
        m_Number.SetTextBoxes(layout->FindTextBox("T_zero"), NULL);
        number.Func312CD4(static_cast<s32>(m_Value), 10, 10, 4);
        m_Number.SetText(&number);
        m_Number.CommitText();
        nw::lyt::TextBox* digits = layout->FindTextBox("T_2_keta");
        m_Main.SetTextBoxes(digits, NULL);
        m_Main.SetText(&number);
        m_Main.CommitText();
        SetFlagVisible(digits, false);
        m_Unit.SetTextBoxes(layout->FindTextBox("T_kabu"), layout->FindTextBox("S_kabu"));
        ui->Begin(NULL);
        ui->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_UNIT_TURNIPS, 0);
        ui->End();
        m_Unit.SetText(&word);
        m_Unit.CommitText();
        break;
    }
    case KIND_BELLS:
    case KIND_BELLS_2:
        msgPos = 1.0f;
        m_IsBells = true;
        SetFlagVisible(layout->FindPane("N_bel"), true);
        m_Main.SetTextBoxes(layout->FindTextBox("T_count_00"), NULL);
        number.Func5E3D70(static_cast<s32>(m_Value), 10);
        m_Main.SetText(&number);
        m_Main.CommitText();
        m_Unit.SetTextBoxes(layout->FindTextBox("T_bel"), layout->FindTextBox("S_bel"));
        ui->Begin(NULL);
        ui->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_UNIT_BELLS, 0);
        ui->End();
        m_Unit.SetText(&word);
        m_Unit.CommitText();
        break;
    case KIND_PIN:
        msgPos = 1.0f;
        SetFlagVisible(layout->FindPane("N_pin4"), true);
        m_Main.SetTextBoxes(layout->FindTextBox("T_pin4"), NULL);
        m_Main.SetText(&word);
        m_Main.CommitText();
        break;
    case KIND_ADDRESS:
        msgPos = 1.0f;
        m_IsAddress = true;
        SetFlagVisible(layout->FindPane("N_address"), true);
        m_Main.SetTextBoxes(layout->FindTextBox("T_address_00"), NULL);
        m_Main.SetText(&word);
        m_Main.CommitText();
        m_Line1.SetTextBoxes(layout->FindTextBox("T_address_01"), NULL);
        m_Line1.SetText(&word);
        m_Line1.CommitText();
        m_Line2.SetTextBoxes(layout->FindTextBox("T_address_02"), NULL);
        m_Line2.SetText(&word);
        m_Line2.CommitText();
        m_pLines[0] = &m_Main;
        m_pLines[1] = &m_Line1;
        m_pLines[2] = &m_Line2;
        break;
    default:
        break;
    }
    layout->BindAnimation(&m_MsgPosAnim, layout->FindGroup("G_msg"), false);
    m_MsgPosAnim.SetFrame(msgPos);
    layout->Animate();
    layout->UnbindAnimation(&m_MsgPosAnim, layout->FindGroup("G_msg"), false);
    layout->Animate();
}

// 0x006A4388 Title OUT
void ComTitle::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("A00_win_msg"), false);
        m_Layout.Animate();
        Change(&ComTitle::State_Wait);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x006A440C Title OUT
void ComTitle::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("A00_win_msg"), false);
    m_OutAnim.SetFrame(0.0f);
}

// 0x006A4460 (name is ours)
void ComTitle::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x006A4480 (name is ours)
bool ComTitle::Setup()
{
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                    fonts->GetFont(font::GARDEN_MSG_16));
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_RUBY)->getCString(),
                                                    fonts->GetFont(font::GARDEN_RUBY));
    m_Layout.m_pArcReader = &m_Reader;
    m_Layout.Build("cmn_title_win.bclyt", NULL, CMD_CACHE_SIZE);
    m_Layout.m_Layer = LAYOUT_LAYER;
    m_InAnim.Initialize("cmn_title_win_In_msg_win.bclan", &m_Reader);
    m_OutAnim.Initialize("cmn_title_win_Out_msg_win.bclan", &m_Reader);
    m_IconAnim.Initialize("cmn_title_win_Pattern_chara_icon.bclan", &m_Reader);
    m_MsgPosAnim.Initialize("cmn_title_win_msg_pos.bclan", &m_Reader);
    ResetPanes();
    Start("ComTitle", s_StateInfos, 3);
    return true;
}

// 0x006A46AC (name is ours)
bool ComTitle::Finalize()
{
    m_Reader.Clear();
    m_Layout.UnbindAllAnimation();
    m_Title.Clear();
    m_Number.Clear();
    m_Main.Clear();
    m_Line1.Clear();
    m_Line2.Clear();
    m_Unit.Clear();
    return true;
}

// 0x006A4704 (name is ours)
void ComTitle::Update()
{
    Call();
}

// 0x006A478C (name is ours)
bool ComTitle::ReadArchive()
{
    return m_Reader.ReadArc("Layout/common/cmn_title_win.arc");
}

// 0x006A47B8 window In
// (a state of the number input in this file: falls into ComTitle::StartIn)
void BsMenuNumberInput::Trans_WindowIn()
{
    m_Tenkey.StartIn();
    m_Title.StartIn();
}

// 0x006A47D8 (name is ours)
void ComTitle::StartIn()
{
    if (GetState() == &ComTitle::State_Wait) {
        Change(&ComTitle::State_In);
    }
}

// 0x006A482C (name is ours)
void ComTitle::ResetPanes()
{
    ::Layout* layout = &m_Layout;
    SetFlagVisible(layout->FindPane("N_all"), false);
    SetFlagVisible(layout->FindPane("N_text4"), false);
    SetFlagVisible(layout->FindPane("N_text6"), false);
    SetFlagVisible(layout->FindPane("N_text10"), false);
    SetFlagVisible(layout->FindPane("N_text12"), false);
    SetFlagVisible(layout->FindPane("N_text13"), false);
    SetFlagVisible(layout->FindPane("N_pin4"), false);
    SetFlagVisible(layout->FindPane("N_address"), false);
    SetFlagVisible(layout->FindPane("N_kabu"), false);
    SetFlagVisible(layout->FindPane("N_bel"), false);
    if (GetRegion() != event::REGION_JAPAN) {
        // without the ruby lines
        nw::lyt::TextBox* text = layout->FindTextBox("T_msg_00_W");
        SetFlagVisible(text, true);
        nw::lyt::TextBox* shadow = layout->FindTextBox("S_msg_00_W");
        SetFlagVisible(shadow, true);
        m_Title.SetTextBoxes(text, NULL, shadow, NULL);
        SetFlagVisible(layout->FindTextBox("T_msg_00"), false);
        SetFlagVisible(layout->FindTextBox("RT_msg_00"), false);
        SetFlagVisible(layout->FindTextBox("S_msg_00"), false);
        SetFlagVisible(layout->FindTextBox("RS_msg_00"), false);
    } else {
        nw::lyt::TextBox* text = layout->FindTextBox("T_msg_00");
        SetFlagVisible(text, true);
        nw::lyt::TextBox* ruby = layout->FindTextBox("RT_msg_00");
        SetFlagVisible(ruby, true);
        nw::lyt::TextBox* shadow = layout->FindTextBox("S_msg_00");
        SetFlagVisible(shadow, true);
        nw::lyt::TextBox* shadowRuby = layout->FindTextBox("RS_msg_00");
        SetFlagVisible(shadowRuby, true);
        m_Title.SetTextBoxes(text, ruby, shadow, shadowRuby);
        SetFlagVisible(layout->FindTextBox("T_msg_00_W"), false);
        SetFlagVisible(layout->FindTextBox("S_msg_00_W"), false);
    }
    m_Value = 0;
    layout->Animate();
}

// 0x006A4B80 window Out
// (a state of the number input in this file: falls into ComTitle::StartOut)
void BsMenuNumberInput::Trans_WindowOut()
{
    m_Tenkey.StartOut();
    m_Title.StartOut();
}

// 0x006A4BA0 (name is ours)
void ComTitle::StartOut()
{
    if (GetState() == &ComTitle::State_Wait) {
        Change(&ComTitle::State_Out);
    }
}

// 0x006A4C6C slot 0x00
// 0x006A4BF4 (deleting dtor)
ComTitle::~ComTitle()
{
    // (only the members are destroyed)
}

// 0x0076718C (name is ours)
bool ComTitle::IsBusy() const
{
    return GetState() == &ComTitle::State_Out || GetState() == &ComTitle::State_In;
}
