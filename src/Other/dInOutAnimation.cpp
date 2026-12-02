#include "Other/dInOutAnimation.h"

#include "Other/dFormatBuffer.h"
#include "sead/seadSafeStringBase.h"
#include "ssys/ma/lyt/dLayout.h"

// 0x002B8054 (name is ours)
void InOutAnimation::Initialize(const Description& desc, ssys::ma::lyt::Layout* layout)
{
    m_pLayout = layout;
    g_FormatBuffer.format("%s_%s.bclan", desc.name, "in_s");
    m_InAnim.Initialize(g_FormatBuffer.getCString(), desc.resAcc);
    g_FormatBuffer.format("%s_%s.bclan", desc.name, "out_s");
    m_OutAnim.Initialize(g_FormatBuffer.getCString(), desc.resAcc);
    m_pGroup = layout->FindGroup("G_inout_00");
}

// 0x002B8110 (name is ours)
bool InOutAnimation::Update()
{
    if (m_State == STATE_NONE) {
        return true;
    }
    ssys::ma::lyt::Animation* anim = m_State == STATE_IN ? &m_InAnim : &m_OutAnim;
    if (anim->m_IsBound == 0) {
        m_pLayout->BindAnimation(anim, m_pGroup, false);
        anim->SetFrame(0.0f);
        m_pLayout->Animate();
        return false;
    }
    if (anim->IsDone()) {
        m_pLayout->UnbindAnimation(anim, m_pGroup, false);
        m_State = STATE_NONE;
        return true;
    }
    anim->IncreaseFrame();
    m_pLayout->Animate();
    return false;
}

// 0x002B81D8 (name is ours)
void InOutAnimation::SetInEnd()
{
    nw::lyt::Group* group = m_pGroup;
    m_pLayout->BindAnimation(&m_InAnim, group, false);
    m_InAnim.SetLastFrame();
    m_pLayout->Animate();
    m_pLayout->UnbindAnimation(&m_InAnim, group, false);
}

// 0x002B822C (name is ours)
void InOutAnimation::SetState(u8 state)
{
    m_State = state;
}

// 0x002B8234 (name is ours)
InOutAnimation::InOutAnimation() : m_pLayout(NULL), m_pGroup(NULL), m_State(STATE_NONE)
{
}

// 0x002B8260 (name is ours)
InOutAnimation::~InOutAnimation()
{
    // (only the members are destroyed)
}
