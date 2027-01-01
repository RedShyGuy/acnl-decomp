#include "Other/dInOutWindow.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "Other/dFormatBuffer.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

// 0x001CBA2C slot 0x30
void InOutWindow::OnSetup()
{
    // empty (in the original too)
}

// 0x001CBA30 (name is ours)
bool InOutWindow::UpdateAnimation()
{
    if (m_pCurrentAnim == NULL) {
        return true;
    }
    if (m_pCurrentAnim->IsDone()) {
        if (m_pCurrentAnim->m_IsBound) {
            m_Layout.UnbindAnimation(m_pCurrentAnim, m_pCurrentGroup, false);
        }
        m_pCurrentAnim = NULL;
        m_pCurrentGroup = NULL;
        return true;
    }
    m_pCurrentAnim->IncreaseFrame();
    m_Layout.Animate();
    return false;
}

// 0x001CBAA4 slot 0x2C
void InOutWindow::SetupExtra(const InitArg&)
{
    // empty (in the original too)
}

// 0x001CBAA8 slot 0x28
void InOutWindow::Setup(const InitArg& arg)
{
    const char* name = arg.name;
    ssys::ma::lyt::ArcResAccReader* reader = arg.reader;
    m_Layout.m_pArcReader = reader;
    g_FormatBuffer.format("%s.bclyt", name);
    m_Layout.Build(g_FormatBuffer.getCString(), NULL, arg.cmdCacheSize);
    g_FormatBuffer.format("%s_%s.bclan", name, "in");
    m_InAnim.Initialize(g_FormatBuffer.getCString(), reader);
    g_FormatBuffer.format("%s_%s.bclan", name, "out");
    m_OutAnim.Initialize(g_FormatBuffer.getCString(), reader);
    m_pGroup = m_Layout.FindGroup("G_inout_00", false);
    if (m_pGroup == NULL) {
        m_pGroup = m_Layout.FindGroup("G_inout");
    }
    SetupExtra(arg);
}

// 0x001CBBC4 slot 0x20
ssys::ma::lyt::ArcResAccReader* InOutWindow::GetReader()
{
    return NULL;
}

// 0x001CBBCC slot 0x1C
bool InOutWindow::ReadArchive()
{
    return true;
}

// 0x001CBBD4 (name is ours)
void InOutWindow::ResetToOut()
{
    ssys::ma::lyt::Animation* anim = &m_InAnim;
    nw::lyt::Group* group = m_pGroup;
    m_Layout.BindAnimation(anim, group, false);
    anim->SetFrame(0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(anim, group, false);
}

// 0x00569420 (name is ours)
// (its code lies in front of ssys::ma::lyt::Layout::UnbindAnimation and falls into it)
void InOutWindow::SetInEnd()
{
    ssys::ma::lyt::Animation* anim = &m_InAnim;
    nw::lyt::Group* group = m_pGroup;
    m_Layout.BindAnimation(anim, group, false);
    anim->SetLastFrame();
    m_Layout.Animate();
    m_Layout.UnbindAnimation(anim, group, false);
}

// 0x001CBC4C slot 0x14
void InOutWindow::Draw()
{
    if (m_IsUpper) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, false);
    } else {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    }
}

// 0x001CBC8C slot 0x0C
bool InOutWindow::Initialize(InitArg& arg)
{
    if (m_IsInitialized) {
        return true;
    }
    if (arg.reader == NULL) {
        // (the original masks the result with 1, as after &= of two bools)
        bool isRead = true;
        isRead &= ReadArchive();
        if (!isRead) {
            return false;
        }
        arg.reader = GetReader();
    }
    Setup(arg);
    OnSetup();
    m_IsUpper = arg.isUpper;
    m_IsInitialized = true;
    return true;
}

// 0x001CBD18 slot 0x08
bool InOutWindow::vf_0x08()
{
    return true;
}

// 0x001CBD20 slot 0x10
void InOutWindow::Update()
{
    // empty (in the original too)
}

// 0x001CBD48 slot 0x18
bool InOutWindow::Finalize()
{
    m_Layout.UnbindAllAnimation();
    m_IsInitialized = false;
    BsMenuMgr::Get()->m_pBsHandCursor->Disable();
    return true;
}

// 0x001CBDA8 (name is ours)
void InOutWindow::StartAnimation(s32 kind)
{
    if (m_pCurrentAnim != NULL && m_pCurrentAnim->m_IsBound) {
        m_Layout.UnbindAnimation(m_pCurrentAnim, m_pCurrentGroup, false);
    }
    switch (kind) {
    case ANIM_IN:
        m_pCurrentGroup = m_pGroup;
        m_pCurrentAnim = &m_InAnim;
        break;
    case ANIM_OUT:
        m_pCurrentGroup = m_pGroup;
        m_pCurrentAnim = &m_OutAnim;
        break;
    }
    m_Layout.BindAnimation(m_pCurrentAnim, m_pCurrentGroup, false);
    m_pCurrentAnim->SetFrame(0.0f);
}

// 0x001CBE40
InOutWindow::InOutWindow()
    : m_pCurrentAnim(NULL), m_pGroup(NULL), m_pCurrentGroup(NULL), m_IsInitialized(false), m_IsUpper(true)
{
}

// 0x001CBEB8 slot 0x00
// 0x001CBE88 (deleting dtor)
InOutWindow::~InOutWindow()
{
    // (only the members are destroyed)
}

// 0x0070EF58 slot 0x24
bool InOutWindow::vf_0x24()
{
    return false;
}
