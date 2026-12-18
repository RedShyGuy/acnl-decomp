#include "Other/dFade.h"

#include <new>

#include "Other/dPaneVisible.h"
#include "Other/dWipe.h"
#include "sead/seadNew.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"

namespace {
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x1000;
// the layer of the fade (in front of everything)
const u8 LAYOUT_LAYER = 255;
} // namespace

// 0x0085FDDC
const Fade::Info Fade::s_StateInfos[5] = {
    {"待機", &Fade::Trans_Wait, &Fade::State_Wait},
    {"Fade IN", &Fade::Trans_In, &Fade::State_In},
    {"Fade IN Low", &Fade::Trans_InLow, &Fade::State_InLow},
    {"Fade OUT", &Fade::Trans_Out, &Fade::State_Out},
    {"Fade OUT Low", &Fade::Trans_OutLow, &Fade::State_OutLow},
};

// 0x00953648
Fade* Fade::s_pInstances[2];

// 0x0052A4A8 待機
void Fade::State_Wait()
{
    // empty (in the original too)
}

// 0x0052A4AC 待機
void Fade::Trans_Wait()
{
    // empty (in the original too)
}

// 0x0052A4B0 Fade IN
void Fade::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("A00_Fade"), false);
        Change(&Fade::State_Wait);
    } else {
        m_InAnim.IncreaseFrame();
    }
    m_Layout.Animate();
}

// 0x0052A524 Fade IN
void Fade::Trans_In()
{
    if (m_IsBottomScreen) {
        Wipe::s_pInstances[1]->Hide();
    } else {
        Wipe::s_pInstances[0]->Hide();
    }
    SetFlagVisible(m_Layout.FindPane("N_fade_00"), true);
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("A00_Fade"), false);
    m_InAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x0052A5D8 Fade OUT
void Fade::State_Out()
{
    if (m_OutAnim.IsDone()) {
        SetFlagVisible(m_Layout.FindPane("N_fade_00"), false);
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("A00_Fade"), false);
        Change(&Fade::State_Wait);
    } else {
        m_OutAnim.IncreaseFrame();
    }
    m_Layout.Animate();
}

// 0x0052A670 Fade OUT
void Fade::Trans_Out()
{
    if (m_IsBottomScreen) {
        Wipe::s_pInstances[1]->Hide();
    } else {
        Wipe::s_pInstances[0]->Hide();
    }
    SetFlagVisible(m_Layout.FindPane("N_fade_00"), true);
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("A00_Fade"), false);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x0052A724 Fade IN Low
void Fade::State_InLow()
{
    if (m_InLowAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InLowAnim, m_Layout.FindGroup("A00_Fade"), false);
        Change(&Fade::State_Wait);
    } else {
        m_InLowAnim.IncreaseFrame();
    }
    m_Layout.Animate();
}

// 0x0052A7A0 Fade IN Low
void Fade::Trans_InLow()
{
    if (m_IsBottomScreen) {
        Wipe::s_pInstances[1]->Hide();
    } else {
        Wipe::s_pInstances[0]->Hide();
    }
    SetFlagVisible(m_Layout.FindPane("N_fade_00"), true);
    m_Layout.BindAnimation(&m_InLowAnim, m_Layout.FindGroup("A00_Fade"), false);
    m_InLowAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x0052A85C Fade OUT Low
void Fade::State_OutLow()
{
    if (m_OutLowAnim.IsDone()) {
        SetFlagVisible(m_Layout.FindPane("N_fade_00"), false);
        m_Layout.UnbindAnimation(&m_OutLowAnim, m_Layout.FindGroup("A00_Fade"), false);
        Change(&Fade::State_Wait);
    } else {
        m_OutLowAnim.IncreaseFrame();
    }
    m_Layout.Animate();
}

// 0x0052A8F4 Fade OUT Low
void Fade::Trans_OutLow()
{
    if (m_IsBottomScreen) {
        Wipe::s_pInstances[1]->Hide();
    } else {
        Wipe::s_pInstances[0]->Hide();
    }
    SetFlagVisible(m_Layout.FindPane("N_fade_00"), true);
    m_Layout.BindAnimation(&m_OutLowAnim, m_Layout.FindGroup("A00_Fade"), false);
    m_OutLowAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x0052A9A8 (name is ours)
void Fade::Calc()
{
    Call();
    if (m_IsBottomScreen) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    } else {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, false);
    }
}

// 0x0052AA64 (name is ours)
void Fade::Create()
{
    ssys::ma::Allocator* allocator = ssys::ma::lyt::GetAllocator();
    s_pInstances[0] = new (allocator->m_pHeap, 4) Fade();
    s_pInstances[0]->Setup(false);
    s_pInstances[1] = new (allocator->m_pHeap, 4) Fade();
    s_pInstances[1]->Setup(true);
}

// 0x0052ABB4 (name is ours)
void Fade::Hide()
{
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("A00_Fade"), false);
    m_InAnim.SetFrame(0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("A00_Fade"), false);
    SetFlagVisible(m_Layout.FindPane("N_fade_00"), false);
    m_Layout.Animate();
}

// 0x0052AC58 (name is ours)
bool Fade::Setup(bool isBottomScreen)
{
    m_ResAcc.LoadArc("Layout/Wipe/fade.arc");
    m_Layout.m_pArcReader = &m_ResAcc;
    m_Layout.Build("fade.bclyt", NULL, CMD_CACHE_SIZE);
    m_InAnim.Initialize("fade_In_Fade.bclan", &m_ResAcc);
    m_OutAnim.Initialize("fade_Out_Fade.bclan", &m_ResAcc);
    m_KindAnim.Initialize("fade_kind.bclan", &m_ResAcc);
    m_InLowAnim.Initialize("fade_in_L.bclan", &m_ResAcc);
    m_OutLowAnim.Initialize("fade_out_L.bclan", &m_ResAcc);
    SetFlagVisible(m_Layout.FindPane("N_fade_00"), false);
    m_Layout.m_Layer = LAYOUT_LAYER;
    m_IsBottomScreen = isBottomScreen;
    Start("Fade", s_StateInfos, 5);
    return true;
}

// 0x0052AE10 (name is ours)
void Fade::StartIn(u32 kind, u32 isLow)
{
    if (GetState() != &Fade::State_Wait) {
        return;
    }
    m_Layout.BindAnimation(&m_KindAnim, m_Layout.FindGroup("A00_Fade"), false);
    m_KindAnim.SetFrame(kind == KIND_WHITE ? 1.0f : 0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_KindAnim, m_Layout.FindGroup("A00_Fade"), false);
    if (isLow == 1) {
        Change(&Fade::State_InLow);
    } else {
        Change(&Fade::State_In);
    }
}

// 0x0052AF1C (name is ours)
bool Fade::IsFading() const
{
    return GetState() == &Fade::State_Out || GetState() == &Fade::State_In;
}

// 0x0052AFB8 (name is ours)
void Fade::StartOut(u32 kind, u32 isLow)
{
    if (GetState() != &Fade::State_Wait) {
        return;
    }
    m_Layout.BindAnimation(&m_KindAnim, m_Layout.FindGroup("A00_Fade"), false);
    m_KindAnim.SetFrame(kind == KIND_WHITE ? 1.0f : 0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_KindAnim, m_Layout.FindGroup("A00_Fade"), false);
    if (isLow == 1) {
        Change(&Fade::State_OutLow);
    } else {
        Change(&Fade::State_Out);
    }
}

// 0x0052B114
// 0x0052B0C4 (deleting dtor)
Fade::~Fade()
{
    // (only the members are destroyed)
}

// the copy of Change for Fade
// 0x0081BDE8
template void state::Mode<Fade>::Change(Func func);
