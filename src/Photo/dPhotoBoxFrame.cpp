#include "Photo/dPhotoBoxFrame.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

namespace {
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x2000;
// the camera z of the layout with the 3D effect
const f32 STEREO_DISTANCE = 10.0f;
} // namespace

// 0x00954F2C
const char* PhotoBoxFrame::s_CountGroups[PhotoBoxFrame::COUNT_NUM] = {"G_count_00", "G_count_01", "G_count_02"};

// 0x0023D088
// 0x0023D058 (deleting dtor)
PhotoBoxFrame::~PhotoBoxFrame()
{
    // (only the members are destroyed)
}

inline void PhotoBoxFrame::SetCountFrame(u32 index, bool isShown)
{
    m_Layout.BindAnimation(&m_Anim, m_Layout.FindGroup(s_CountGroups[index]), false);
    m_Anim.SetFrame(isShown ? 1.0f : 0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_Anim, m_Layout.FindGroup(s_CountGroups[index]), false);
}

// 0x0023CCEC (name is ours)
void PhotoBoxFrame::CountDown()
{
    const u32 count = m_Count - 1;
    if (count <= COUNT_NUM - 1) {
        m_Count = count;
        // (as SetCountFrame, but the original reads m_Count again for the group)
        m_Layout.BindAnimation(&m_Anim, m_Layout.FindGroup(s_CountGroups[m_Count]), false);
        m_Anim.SetFrame(1.0f);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_Anim, m_Layout.FindGroup(s_CountGroups[m_Count]), false);
    }
}

// 0x0023CD80 (name is ours)
void PhotoBoxFrame::StartCount()
{
    for (s32 i = 0; i < static_cast<s32>(COUNT_NUM); i++) {
        SetCountFrame(i, false);
    }
    m_Count = COUNT_NUM;
}

// 0x0023CE1C (name is ours)
void PhotoBoxFrame::Register()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, false);
}

// 0x0023CE38 (name is ours)
bool PhotoBoxFrame::Initialize()
{
    if (!m_ResAccReader.ReadArc("Layout/photoBox/photo_box.arc")) {
        return false;
    }
    m_Layout.m_pArcReader = &m_ResAccReader;
    m_Layout.Build("photo_box_00.bclyt", NULL, CMD_CACHE_SIZE);
    m_Anim.Initialize("photo_box_00_count.bclan", &m_ResAccReader);
    m_Layout.m_IsStereo = true;
    m_Layout.m_StereoDistance = STEREO_DISTANCE;
    m_Layout.Animate();
    for (s32 i = 0; i < static_cast<s32>(COUNT_NUM); i++) {
        SetCountFrame(i, true);
    }
    m_Count = COUNT_NUM;
    return true;
}

// 0x0023CF84 (name is ours)
void PhotoBoxFrame::Finalize()
{
    m_Layout.UnbindAllAnimation();
    m_ResAccReader.Clear();
}

// 0x0023CFA0 (name is ours)
void PhotoBoxFrame::Calc()
{
    m_Layout.Animate();
    m_Layout.UpdateParallax();
}

// 0x0023CFBC (name is ours)
void PhotoBoxFrame::ResetCount()
{
    for (s32 i = 0; i < static_cast<s32>(COUNT_NUM); i++) {
        SetCountFrame(i, true);
    }
    m_Count = COUNT_NUM;
}
