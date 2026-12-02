#include "Other/dWaitIcon.h"

#include "Bs/dBsSvMgr.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dPaneVisible.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

namespace {
// the size of the command cache of the layout
const u32 CMD_CACHE_SIZE = 2128;
// the offset of the shared archive in the object of g_pUnknown94F4C8
const u32 SHARED_ARC_OFFSET = 0x34;
} // namespace

// 0x0095EF9F
u8 g_IsWaitIconShown;

// 0x00896014
const WaitIcon::Info WaitIcon::s_StateInfos[4] = {
    {"待機", &WaitIcon::Trans_Idle, &WaitIcon::State_Idle},
    {"In", &WaitIcon::Trans_In, &WaitIcon::State_In},
    {"Wait", &WaitIcon::Trans_Wait, &WaitIcon::State_Wait},
    {"Out", &WaitIcon::Trans_Out, &WaitIcon::State_Out},
};

// 0x006C9CA4 slot 0x00
// 0x006C9C64 (deleting dtor)
WaitIcon::~WaitIcon()
{
    // (only the members are destroyed)
}

// 0x0082D470 slot 0x08
const char* WaitIcon::GetName(Func func) const
{
    return FindName(func);
}

// 0x006C9488 (name is ours)
void WaitIcon::SetParent(nw::lyt::Pane* parent)
{
    nw::lyt::Pane* root = m_Layout.GetRootPane();
    if (root->m_pParent != NULL) {
        root->m_pParent->RemoveChild(root);
        m_IsAttached = 0;
    }
    if (parent != NULL) {
        parent->AppendChild(m_Layout.GetRootPane());
        m_IsAttached = 1;
    }
}

// 0x006C94D0 待機
void WaitIcon::State_Idle()
{
    // empty (in the original too)
}

// 0x006C94D4 待機
void WaitIcon::Trans_Idle()
{
    // empty (in the original too)
}

// 0x006C94D8 In
void WaitIcon::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
        m_Frame = 0.0f;
        Change(&WaitIcon::State_Wait);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x006C9558 In
void WaitIcon::Trans_In()
{
    m_IsActive = 1;
    g_IsWaitIconShown = 1;
    SetFlagVisible(m_Layout.FindPane("N_All"), true);
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    m_InAnim.SetFrame(m_Frame);
    m_Layout.Animate();
}

// 0x006C95E0 Out
void WaitIcon::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
        SetFlagVisible(m_Layout.FindPane("N_All"), false);
        m_Layout.Animate();
        m_IsActive = 0;
        g_IsWaitIconShown = 0;
        m_Frame = 0.0f;
        Change(&WaitIcon::State_Idle);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x006C96A4 Out
void WaitIcon::Trans_Out()
{
    m_Layout.UnbindAnimation(&m_WaitAnim, m_Layout.FindGroup("G_icon_00"), false);
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
    m_OutAnim.SetFrame(m_Frame);
    m_Layout.Animate();
}

// 0x006C972C Wait
void WaitIcon::State_Wait()
{
    m_WaitAnim.IncreaseFrame();
    m_Layout.Animate();
    SoundMgr::SSetHeldSoundPan(m_Sound, 0.0f);
}

// 0x006C9758 Wait
void WaitIcon::Trans_Wait()
{
    m_Layout.BindAnimation(&m_WaitAnim, m_Layout.FindGroup("G_icon_00"), false);
    m_WaitAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x006C97D0 (name is ours)
void WaitIcon::Draw()
{
    if (!m_IsAttached && m_IsActive == 1) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, false);
    }
}

// 0x006C9808 (name is ours)
bool WaitIcon::Initialize()
{
    m_ResAccReader.ShareArc(
        reinterpret_cast<const ssys::ma::lyt::ArcResAccReader*>(g_pUnknown94F4C8 + SHARED_ARC_OFFSET));
    m_Layout.m_pArcReader = &m_ResAccReader;
    m_Layout.Build("save_wait.bclyt", NULL, CMD_CACHE_SIZE);
    m_InAnim.Initialize("save_wait_in.bclan", &m_ResAccReader);
    m_OutAnim.Initialize("save_wait_out.bclan", &m_ResAccReader);
    m_WaitAnim.Initialize("save_wait_wait_save.bclan", &m_ResAccReader);
    SetFlagVisible(m_Layout.FindPane("N_All"), false);
    m_Layout.Animate();
    m_Sound = SE_SYS_WAITING_SAVE;
    Start("WaitIcon", s_StateInfos, 4);
    return true;
}

// 0x006C9980 (name is ours)
void WaitIcon::Show()
{
    if (GetState() == &WaitIcon::State_Idle) {
        m_Frame = 0.0f;
        Change(&WaitIcon::State_In);
    } else if (GetState() == &WaitIcon::State_Out) {
        // (the original subtracts the frame of In, not of Out)
        m_Frame = m_OutAnim.GetFrameCount() - 1.0f - m_InAnim.GetFrame();
        m_Frame = m_Frame > 0.0f ? m_Frame : 0.0f;
        Change(&WaitIcon::State_In);
    }
}

// 0x006C9A40 (name is ours)
bool WaitIcon::Finalize()
{
    nw::lyt::Pane* root = m_Layout.GetRootPane();
    if (root->m_pParent != NULL) {
        root->m_pParent->RemoveChild(root);
        m_IsAttached = 0;
    }
    m_Layout.UnbindAllAnimation();
    g_IsWaitIconShown = 0;
    return true;
}

// 0x006C9B18 (name is ours)
void WaitIcon::Calc()
{
    Call();
}

// 0x006C9BA0 (name is ours)
void WaitIcon::Hide()
{
    if (GetState() == &WaitIcon::State_Wait) {
        m_Frame = 0.0f;
        Change(&WaitIcon::State_Out);
    } else if (GetState() == &WaitIcon::State_In) {
        m_Frame = m_InAnim.GetFrameCount() - 1.0f - m_OutAnim.GetFrame();
        m_Frame = m_Frame > 0.0f ? m_Frame : 0.0f;
        Change(&WaitIcon::State_Out);
    }
}
