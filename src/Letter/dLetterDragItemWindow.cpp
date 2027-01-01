#include "Letter/dLetterDragItemWindow.h"
#include "Letter/dLetterDragPostWindow.h"

#include "Bs/dBsMenuMgr.h"
#include "Other/dFormatBuffer.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "sead/seadFixedSafeString.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

// LetterDragItemWindow and LetterDragPostWindow are one translation unit in the original: both constructors and the
// member functions of both load their member function pointer constants relative to one .constdata base (0x0087A538).
// ARMCC lays those constants out in the order of their first use, so the order of the first functions below is fixed:
// it decides the offsets the constructors use for their NULL pointers.

// 0x0087A580
const LetterDragItemWindow::Info LetterDragItemWindow::s_StateInfos[3] = {
    {"待機処理", &LetterDragItemWindow::Trans_Wait, &LetterDragItemWindow::State_Wait},
    {"手紙選択IN", &LetterDragItemWindow::Trans_Open, &LetterDragItemWindow::State_Open},
    {"手紙選択OUT", &LetterDragItemWindow::Trans_Close, &LetterDragItemWindow::State_Close},
};

// 0x0087A604
const LetterDragPostWindow::Info LetterDragPostWindow::s_StateInfos[3] = {
    {"待機処理", &LetterDragPostWindow::Trans_Wait, &LetterDragPostWindow::State_Wait},
    {"入場", &LetterDragPostWindow::Trans_In, &LetterDragPostWindow::State_In},
    {"退場", &LetterDragPostWindow::Trans_Out, &LetterDragPostWindow::State_Out},
};

// 0x0031FCD4 入場
void LetterDragPostWindow::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim);
        Change(&LetterDragPostWindow::State_Wait);
        return;
    }
    m_InAnim.IncreaseFrame();
}

// 0x0031FD54 退場
void LetterDragPostWindow::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim);
        Change(&LetterDragPostWindow::State_Wait);
        return;
    }
    m_OutAnim.IncreaseFrame();
}

// 0x0031F790 (name is ours)
void LetterDragItemWindow::RequestOpen()
{
    Change(&LetterDragItemWindow::State_Open);
}

// 0x0031F8A8 (name is ours)
void LetterDragItemWindow::RequestClose()
{
    Change(&LetterDragItemWindow::State_Close);
}

// 0x0031F84C (name is ours)
bool LetterDragItemWindow::IsBusy()
{
    return !(IsState(&LetterDragItemWindow::State_Wait));
}

// 0x0031F3B8 手紙選択IN
void LetterDragItemWindow::State_Open()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim);
        m_KindAnim.SetFrame(1.0f);
        m_Group.m_IsEnabled = true;
        m_Group.m_IsDropEnabled = true;
        // (the comma expression gets its own constant, apart from the one of IsBusy, as in the original)
        Change((0, &LetterDragItemWindow::State_Wait));
        return;
    }
    m_InAnim.IncreaseFrame();
}

// 0x0031F4A4 手紙選択OUT
void LetterDragItemWindow::State_Close()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim);
        // (the comma expression gets its own constant, apart from the one of IsBusy, as in the original)
        Change((0, &LetterDragItemWindow::State_Wait));
        return;
    }
    m_OutAnim.IncreaseFrame();
}

// 0x00320000 (name is ours)
void LetterDragPostWindow::RequestIn()
{
    Change(&LetterDragPostWindow::State_In);
}

// 0x003200E0 (name is ours)
void LetterDragPostWindow::RequestOut()
{
    Change(&LetterDragPostWindow::State_Out);
}

// 0x0031F430 手紙選択IN
void LetterDragItemWindow::Trans_Open()
{
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    m_Button.m_SeOk = SE_SYS_ITEM_LETTERBOX_SELECTED_OFF;
    m_Button.m_Input = BsMenuMgr::INPUT_B;
    m_Button.m_OkSoundEnabled = true;
    SoundMgr::PlaySound(SE_SYS_ITEM_LETTERBOX_OPEN, 0.0f);
    m_IsOpen = true;
}

// 0x0031F4F8 手紙選択OUT
void LetterDragItemWindow::Trans_Close()
{
    m_Layout.BindAnimation(&m_OutAnim);
    m_OutAnim.SetFrame(0.0f);
    m_Group.m_IsEnabled = false;
    m_Group.m_IsDropEnabled = false;
    m_Button.m_SeOk = SE_SYS_ITEM_LETTERBOX_SELECTED_ON;
    m_Button.m_Input = 0;
    m_Button.m_OkSoundEnabled = true;
    m_KindAnim.SetFrame(0.0f);
    SoundMgr::PlaySound(SE_SYS_ITEM_LETTERBOX_CLOSE, 0.0f);
    m_IsOpen = false;
}

// 0x0031F588 待機処理
void LetterDragItemWindow::State_Wait()
{
    // empty (in the original too)
}

// 0x0031F58C 待機処理
void LetterDragItemWindow::Trans_Wait()
{
    // empty (in the original too)
}

// 0x0031F590 slot 0x04 (name is ours)
bool LetterDragItemWindow::Setup(ssys::ma::lyt::ArcResAccReader* reader)
{
    if (!LetterDragWindowBase::Setup(reader)) {
        return false;
    }
    m_Group.m_IsEnabled = false;
    m_Group.m_IsDropEnabled = false;
    g_FormatBuffer.format("%s_%s.bclan", "item_scrn_ltr", "in");
    m_InAnim.Initialize(g_FormatBuffer.getCString(), reader);
    g_FormatBuffer.format("%s_%s.bclan", "item_scrn_ltr", "out");
    m_OutAnim.Initialize(g_FormatBuffer.getCString(), reader);
    g_FormatBuffer.format("%s_%s.bclan", "item_scrn_ltr", "kind");
    m_KindAnim.Initialize(g_FormatBuffer.getCString(), reader);
    m_Layout.BindAnimation(&m_KindAnim);
    m_KindAnim.SetFrame(0.0f);
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_InAnim);
    SetupButton(reader);
    Start("LetterDragItemWindow", s_StateInfos, 3);
    return true;
}

// 0x0031F7B0 slot 0x08 (name is ours)
void LetterDragItemWindow::Update()
{
    LetterDragWindowBase::Update();
    Call();
}

// 0x0031F8C8 (name is ours)
void LetterDragItemWindow::SetupButton(ssys::ma::lyt::ArcResAccReader* reader)
{
    const DragIconGroup::SetupArg arg = {
        NULL,
        &m_Layout,
        NULL,
        NULL,
        NULL,
        reader,
        "item_scrn_ltr_touch.bclan",
        "item_scrn_ltr_select.bclan",
        "item_scrn_ltr_touch_ok.bclan",
        "item_scrn_ltr_select_ok.bclan",
        NULL,
    };
    m_ButtonGroup.Setup(arg);
    m_ButtonGroup.m_IsDragEnabled = false;
    ButtonActionNode::Info info = {0};
    info.index = BUTTON_SLOT;
    info.pane = m_Layout.FindPane("B_btn");
    info.pos.x = 0.0f;
    info.pos.y = 0.0f;
    m_Button.Initialize(info);
    m_ButtonGroup.AddNode(&m_Button, NULL);
    m_Button.m_SeOk = SE_SYS_ITEM_LETTERBOX_SELECTED_ON;
    m_Button.m_OkSoundEnabled = true;
    m_Button.m_Se = SE_SYS_ITEM_LETTERBOX_ACTIVE;
    m_Button.m_SoundEnabled = true;
    m_Button.m_SoundMode = true;
    m_ButtonGroup.m_IsDropEnabled = false;
}

// 0x0031F9D4 (name is ours)
void LetterDragItemWindow::ShowOpen()
{
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(m_InAnim.m_FrameCount - 1.0f);
    m_KindAnim.SetFrame(1.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_InAnim);
    m_Button.m_SeOk = SE_SYS_ITEM_LETTERBOX_SELECTED_OFF;
    m_Button.m_Input = BsMenuMgr::INPUT_B;
    m_Button.m_OkSoundEnabled = true;
    m_IsOpen = true;
    m_Group.m_IsEnabled = true;
    m_Group.m_IsDropEnabled = true;
}

// 0x0031FA6C (name after the RTTI)
LetterDragItemWindow::LetterDragItemWindow() : m_IsOpen(false)
{
    m_pLayoutName = "item_scrn_ltr";
    m_pButtonName = "P_ltr";
    m_FirstSlot = 20;
}

// 0x00320A18 slot 0x10 (name is ours; armlink removed the tail call: falls into LetterDragWindowBase::Finalize)
void LetterDragItemWindow::Finalize()
{
    m_Layout.UnbindAnimation(&m_KindAnim);
    LetterDragWindowBase::Finalize();
}

// 0x0031FC88 (name is ours)
void LetterDragPostWindow::SetLetterVisible(u32 slot, bool visible)
{
    m_Nodes[GetLetterIndex(slot)].SetIconVisible(visible);
    m_Nodes[GetLetterIndex(slot)].m_IsActive = visible;
}

// 0x0031FD28 入場
void LetterDragPostWindow::Trans_In()
{
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
}

// 0x0031FDA8 退場
void LetterDragPostWindow::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim);
    m_OutAnim.SetFrame(0.0f);
}

// 0x0031FDD4 待機処理
void LetterDragPostWindow::State_Wait()
{
    // empty (in the original too)
}

// 0x0031FDD8 待機処理
void LetterDragPostWindow::Trans_Wait()
{
    // empty (in the original too)
}

// 0x0031FDDC slot 0x0C (name is ours)
void LetterDragPostWindow::Draw()
{
    m_Layout.Animate();
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x0031FE00 slot 0x14 (name is ours)
bool LetterDragPostWindow::Setup(ssys::ma::lyt::ArcResAccReader* reader, u32 kind)
{
    if (!ReadArchive()) {
        return false;
    }
    if (!LetterDragWindowBase::Setup(reader)) {
        return false;
    }
    const char* in;
    const char* out;
    if (kind == KIND_SENT) {
        in = "in_sent";
        out = "out_sent";
    } else if (kind == KIND_TITLE) {
        in = "in_title";
        out = "out_title";
    } else {
        in = "in";
        out = "out";
    }
    g_FormatBuffer.format("%s_%s.bclan", "ltr_win", in);
    m_InAnim.Initialize(g_FormatBuffer.getCString(), reader);
    g_FormatBuffer.format("%s_%s.bclan", "ltr_win", out);
    m_OutAnim.Initialize(g_FormatBuffer.getCString(), reader);
    for (u32 i = 0; i < LETTER_NUM; i++) {
        m_Nodes[i].m_IsAlwaysDropTarget = true;
        m_Nodes[i].m_IsDropTarget = true;
    }
    Start("LetterDragPostWindow", s_StateInfos, 3);
    return true;
}

// 0x00320020 slot 0x10 (name is ours)
void LetterDragPostWindow::Finalize()
{
    LetterDragWindowBase::Finalize();
}

// 0x00320024 slot 0x08 (name is ours)
void LetterDragPostWindow::Update()
{
    LetterDragWindowBase::Update();
    Call();
}

// 0x00320100 (name after the RTTI)
LetterDragPostWindow::LetterDragPostWindow()
{
    m_pLayoutName = "ltr_win";
    m_pButtonName = "B_ltr";
    m_FirstSlot = 0;
}
