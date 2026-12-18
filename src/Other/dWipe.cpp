#include "Other/dWipe.h"

#include <new>

#include "Other/dFade.h"
#include "Other/dPaneVisible.h"
#include "sead/seadNew.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"

namespace {
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x1000;
// the layer of the wipe (in front of everything)
const u8 LAYOUT_LAYER = 255;
} // namespace

// 0x00896BC8
const Wipe::Info Wipe::s_StateInfos[3] = {
    {"待機", &Wipe::Trans_Wait, &Wipe::State_Wait},
    {"Wipe IN", &Wipe::Trans_In, &Wipe::State_In},
    {"Wipe OUT", &Wipe::Trans_Out, &Wipe::State_Out},
};

// 0x0095F0D4
Wipe* Wipe::s_pInstances[2];

// 0x0052BB8C 待機
void Wipe::State_Wait()
{
    // empty (in the original too)
}

// 0x0052BB90 待機
void Wipe::Trans_Wait()
{
    // empty (in the original too)
}

// 0x0052BB94 Wipe IN
void Wipe::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("A00_Wipe"), false);
        Change(&Wipe::State_Wait);
    } else {
        m_InAnim.IncreaseFrame();
    }
    m_Layout.Animate();
}

// 0x0052BC08 Wipe IN
void Wipe::Trans_In()
{
    if (m_IsBottomScreen) {
        Fade::s_pInstances[1]->Hide();
    } else {
        Fade::s_pInstances[0]->Hide();
    }
    SetFlagVisible(m_Layout.FindPane("N_wipe_00"), true);
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("A00_Wipe"), false);
    m_InAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x0052BCBC Wipe OUT
void Wipe::State_Out()
{
    if (m_OutAnim.IsDone()) {
        SetFlagVisible(m_Layout.FindPane("N_wipe_00"), false);
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("A00_Wipe"), false);
        Change(&Wipe::State_Wait);
    } else {
        m_OutAnim.IncreaseFrame();
    }
    m_Layout.Animate();
}

// 0x0052BD54 Wipe OUT
void Wipe::Trans_Out()
{
    if (m_IsBottomScreen) {
        Fade::s_pInstances[1]->Hide();
    } else {
        Fade::s_pInstances[0]->Hide();
    }
    SetFlagVisible(m_Layout.FindPane("N_wipe_00"), true);
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("A00_Wipe"), false);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x0052BE08 (name is ours)
void Wipe::Calc()
{
    Call();
    if (m_IsBottomScreen) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    } else {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, false);
    }
}

// 0x0052BEC4 (name is ours)
void Wipe::Create()
{
    ssys::ma::Allocator* allocator = ssys::ma::lyt::GetAllocator();
    s_pInstances[0] = new (allocator->m_pHeap, 4) Wipe();
    s_pInstances[0]->Setup(false);
    s_pInstances[1] = new (allocator->m_pHeap, 4) Wipe();
    s_pInstances[1]->Setup(true);
}

// 0x0052BFF4 (name is ours)
void Wipe::Hide()
{
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("A00_Wipe"), false);
    m_InAnim.SetFrame(0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("A00_Wipe"), false);
    SetFlagVisible(m_Layout.FindPane("N_wipe_00"), false);
    m_Layout.Animate();
}

// 0x0052C098 (name is ours)
bool Wipe::Setup(bool isBottomScreen)
{
    m_ResAcc.LoadArc("Layout/Wipe/wipe_circle.arc");
    m_Layout.m_pArcReader = &m_ResAcc;
    m_Layout.Build("wipe_circle.bclyt", NULL, CMD_CACHE_SIZE);
    m_InAnim.Initialize("wipe_circle_In_Wipe.bclan", &m_ResAcc);
    m_OutAnim.Initialize("wipe_circle_Out_Wipe.bclan", &m_ResAcc);
    m_KindAnim.Initialize("wipe_circle_kind.bclan", &m_ResAcc);
    SetFlagVisible(m_Layout.FindPane("N_wipe_00"), false);
    m_Layout.m_Layer = LAYOUT_LAYER;
    m_IsBottomScreen = isBottomScreen;
    Start("Wipe", s_StateInfos, 3);
    return true;
}

// 0x0052C1B8 (name is ours)
bool Wipe::IsWiping() const
{
    return GetState() == &Wipe::State_Out || GetState() == &Wipe::State_In;
}

// 0x0052C254 (name is ours)
void Wipe::StartIn(u32 kind)
{
    if (GetState() != &Wipe::State_Wait) {
        return;
    }
    m_Layout.BindAnimation(&m_KindAnim, m_Layout.FindGroup("A00_Wipe"), false);
    m_KindAnim.SetFrame(kind == 1 ? 1.0f : 0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_KindAnim, m_Layout.FindGroup("A00_Wipe"), false);
    Change(&Wipe::State_In);
}

// 0x0052C338 (name is ours)
void Wipe::StartOut(u32 kind)
{
    if (GetState() != &Wipe::State_Wait) {
        return;
    }
    m_Layout.BindAnimation(&m_KindAnim, m_Layout.FindGroup("A00_Wipe"), false);
    m_KindAnim.SetFrame(kind == 1 ? 1.0f : 0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_KindAnim, m_Layout.FindGroup("A00_Wipe"), false);
    Change(&Wipe::State_Out);
}

// 0x0052C45C
// 0x0052C41C (deleting dtor)
Wipe::~Wipe()
{
    // (only the members are destroyed)
}

// the copy of Change for Wipe
// 0x0081BEF0
template void state::Mode<Wipe>::Change(Func func);
