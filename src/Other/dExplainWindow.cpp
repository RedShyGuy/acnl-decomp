#include "Other/dExplainWindow.h"

#include "Other/dFormatBuffer.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

namespace {
// the layer of the layout and the camera distance of its 3D effect
const u8 LAYOUT_LAYER = 129;
const f32 STEREO_DISTANCE = 10.0f;
} // namespace

// 0x0022CBE8 slot 0x28
void ExplainWindow::Setup(const InitArg& arg)
{
    InOutWindow::Setup(arg);
    m_Layout.m_Layer = LAYOUT_LAYER;
    m_Layout.m_IsStereo = true;
    m_Layout.m_StereoDistance = STEREO_DISTANCE;
    const char* name = arg.name;
    ssys::ma::lyt::ArcResAccReader* reader = arg.reader;
    g_FormatBuffer.format("%s_%s.bclan", name, "fade_in");
    m_FadeInAnim.Initialize(g_FormatBuffer.getCString(), reader);
    g_FormatBuffer.format("%s_%s.bclan", name, "fade_out");
    m_FadeOutAnim.Initialize(g_FormatBuffer.getCString(), reader);
    m_pFadeGroup = m_Layout.FindGroup("G_fade_00");
}

// 0x0022CCDC (name is ours)
void ExplainWindow::StartAnimation(s32 kind)
{
    switch (kind) {
    case ANIM_IN:
        m_pCurrentGroup = m_pGroup;
        m_pCurrentAnim = &m_InAnim;
        break;
    case ANIM_OUT:
        m_pCurrentGroup = m_pGroup;
        m_pCurrentAnim = &m_OutAnim;
        break;
    case ANIM_FADE_IN:
        m_pCurrentGroup = m_pFadeGroup;
        m_pCurrentAnim = &m_FadeInAnim;
        break;
    case ANIM_FADE_OUT:
        m_pCurrentGroup = m_pFadeGroup;
        m_pCurrentAnim = &m_FadeOutAnim;
        break;
    }
    m_Layout.BindAnimation(m_pCurrentAnim, m_pCurrentGroup, false);
    m_pCurrentAnim->SetFrame(0.0f);
}

// 0x0022CD84
ExplainWindow::ExplainWindow() : m_pFadeGroup(NULL)
{
}

// 0x0022CE38 slot 0x00
// 0x0022CDEC (deleting dtor)
ExplainWindow::~ExplainWindow()
{
    // (only the members are destroyed)
}

// 0x00569170 slot 0x10
void ExplainWindow::Update()
{
    m_Layout.UpdateParallax();
}
