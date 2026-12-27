#include "Camera/dCameraShutter.h"
#include "Other/dHomeBtnProhibition.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

namespace {
// the offset of the archive reader in HomeBtnProhibition (the class is not decompiled yet)
const u32 HOME_BTN_ARC_READER_OFFSET = 0x27C;
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x500;
// the shutter is drawn above the other layouts
const u8 SHUTTER_LAYER = 140;
} // namespace

// 0x0022C210
// 0x0022C1E0 (deleting dtor)
CameraShutter::~CameraShutter()
{
    // (only the members are destroyed)
}

// 0x0022C080 (name is ours)
void CameraShutter::Stop()
{
    m_Layout.UnbindAnimation(&m_Anim, m_Layout.FindGroup("G_shut_00"), false);
}

// 0x0022C0BC (name is ours)
void CameraShutter::Register()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, false);
}

// 0x0022C0D8 (name is ours)
void CameraShutter::Initialize()
{
    m_ResAccReader.ShareArc(reinterpret_cast<const ssys::ma::lyt::ArcResAccReader*>(
        reinterpret_cast<const u8*>(HomeBtnProhibition::s_pInstance) + HOME_BTN_ARC_READER_OFFSET));
    m_Layout.m_pArcReader = &m_ResAccReader;
    m_Layout.Build("cmr_shutter.bclyt", NULL, CMD_CACHE_SIZE);
    m_Layout.SetLayer(SHUTTER_LAYER);
    m_Anim.Initialize("cmr_shutter_shutter.bclan", &m_ResAccReader);
}

// 0x0022C160 (name is ours)
void CameraShutter::UnbindAllAnimation()
{
    m_Layout.UnbindAllAnimation();
}

// 0x0022C168 (name is ours)
void CameraShutter::Start()
{
    if (m_Anim.IsUnbound()) {
        m_Layout.BindAnimation(&m_Anim, m_Layout.FindGroup("G_shut_00"), false);
        m_Anim.SetFrame(0.0f);
    }
}

// 0x0022C1C4 (name is ours)
void CameraShutter::Calc()
{
    m_Anim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x00750DE4
bool CameraShutter::IsDone() const
{
    return m_Anim.IsDone();
}

// 0x00714324
bool CameraShutter::IsActive() const
{
    return m_Anim.m_IsBound;
}
