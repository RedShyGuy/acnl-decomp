#include "Letter/dLetterDragPostWindow.h"

#include "Other/dFormatBuffer.h"
#include "sead/seadFixedSafeString.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

// 0x0087A604
const LetterDragPostWindow::Info LetterDragPostWindow::s_StateInfos[3] = {
    {"待機処理", &LetterDragPostWindow::Trans_Wait, &LetterDragPostWindow::State_Wait},
    {"入場", &LetterDragPostWindow::Trans_In, &LetterDragPostWindow::State_In},
    {"退場", &LetterDragPostWindow::Trans_Out, &LetterDragPostWindow::State_Out},
};

// 0x0031FC88 (name is ours)
void LetterDragPostWindow::SetLetterVisible(u32 slot, bool visible)
{
    m_Nodes[GetLetterIndex(slot)].SetIconVisible(visible);
    m_Nodes[GetLetterIndex(slot)].m_IsActive = visible;
}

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

// 0x0031FD28 入場
void LetterDragPostWindow::Trans_In()
{
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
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

// 0x00320000 (name is ours)
void LetterDragPostWindow::RequestIn()
{
    Change(&LetterDragPostWindow::State_In);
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

// 0x003200E0 (name is ours)
void LetterDragPostWindow::RequestOut()
{
    Change(&LetterDragPostWindow::State_Out);
}

// 0x00320100 (name after the RTTI)
LetterDragPostWindow::LetterDragPostWindow()
{
    m_pLayoutName = "ltr_win";
    m_pButtonName = "B_ltr";
    m_FirstSlot = 0;
}

// 0x003201B8 slot 0x18
// 0x003201A8 (deleting dtor)
// 0x00778C94 (thunk)
// 0x00778C7C (deleting thunk)
LetterDragPostWindow::~LetterDragPostWindow()
{
    // (only the members are destroyed)
}
