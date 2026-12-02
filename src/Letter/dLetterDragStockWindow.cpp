#include "Letter/dLetterDragStockWindow.h"

#include "Other/dFormatBuffer.h"
#include "sead/seadFixedSafeString.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

// 0x0084BD48
const LetterDragStockWindow::Info LetterDragStockWindow::s_StateInfos[3] = {
    {"何もしない", &LetterDragStockWindow::Trans_None, &LetterDragStockWindow::State_None},
    {"入場", &LetterDragStockWindow::Trans_In, &LetterDragStockWindow::State_In},
    {"退場", &LetterDragStockWindow::Trans_Out, &LetterDragStockWindow::State_Out},
};

// 0x00328B2C 入場
void LetterDragStockWindow::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim);
        Change(&LetterDragStockWindow::State_None);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x00328B88 入場
void LetterDragStockWindow::Trans_In()
{
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
}

// 0x00328BC0 退場
void LetterDragStockWindow::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim);
        Change(&LetterDragStockWindow::State_None);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x00328C1C 退場
void LetterDragStockWindow::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
}

// 0x00328C54 何もしない
void LetterDragStockWindow::State_None()
{
    // empty (in the original too)
}

// 0x00328C58 何もしない
void LetterDragStockWindow::Trans_None()
{
    // empty (in the original too)
}

// 0x00328C5C slot 0x0C (name is ours)
void LetterDragStockWindow::Draw()
{
    LetterDragWindowBase::Draw();
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x00328C7C slot 0x04 (name is ours)
bool LetterDragStockWindow::Setup(ssys::ma::lyt::ArcResAccReader* reader)
{
    for (u32 i = 0; i < LETTER_NUM; i++) {
        m_Nodes[i].m_IsAlwaysDropTarget = true;
    }
    if (!LetterDragWindowBase::Setup(reader)) {
        return false;
    }
    g_FormatBuffer.format("%s_%s.bclan", "ltr_win", "in");
    m_InAnim.Initialize(g_FormatBuffer.getCString(), reader);
    g_FormatBuffer.format("%s_%s.bclan", "ltr_win", "out");
    m_OutAnim.Initialize(g_FormatBuffer.getCString(), reader);
    Start("LetterDragStockWindow", s_StateInfos, 3);
    return true;
}

// 0x00328DE4 slot 0x08 (name is ours)
void LetterDragStockWindow::Update()
{
    LetterDragWindowBase::Update();
    Call();
}

// 0x00328E90 slot 0x14
// 0x00328E80 (deleting dtor)
// 0x00778CC0 (thunk)
// 0x00778CA8 (deleting thunk)
LetterDragStockWindow::~LetterDragStockWindow()
{
    // (only the members are destroyed)
}
