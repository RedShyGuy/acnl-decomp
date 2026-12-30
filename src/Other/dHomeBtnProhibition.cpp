#include "Other/dHomeBtnProhibition.h"
#include "Other/dHomeBtnProhibition_SingletonDisposer_.h"
#include "sead/seadNew.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

#include <stddef.h>

namespace {
// the command caches of the layouts
const u32 CMD_CACHE_SIZE = 0x1000;
// the layers of the layouts (above everything else on the bottom screen)
const u8 HOME_LAYER = 255;
const u8 CAMERA_LAYER = 142;
// the archives are loaded with this alignment
const u32 ARC_ALIGNMENT = 128;
} // namespace

// 0x00953CD0
HomeBtnProhibition* HomeBtnProhibition::s_pInstance = NULL;
// 0x00953CD4
HomeBtnProhibition::SingletonDisposer_* HomeBtnProhibition::s_pSingletonDisposer = NULL;

// (the original's copy lies with the createInstance functions of the other singletons of the start of the game)
// 0x0011DD40 (name after sead)
HomeBtnProhibition* HomeBtnProhibition::createInstance(sead::Heap* heap)
{
    if (s_pInstance == NULL) {
        u8* buffer = new (heap, 4) u8[sizeof(HomeBtnProhibition)];
        s_pSingletonDisposer = new (buffer + offsetof(HomeBtnProhibition, m_SingletonDisposerBuf)) SingletonDisposer_(heap);
        s_pInstance = buffer != NULL ? new (buffer) HomeBtnProhibition() : NULL;
    }
    return s_pInstance;
}

// 0x002E32A0 slot 0x00 (name after sead)
// 0x002E3248 (deleting dtor)
HomeBtnProhibition::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pSingletonDisposer) {
        s_pSingletonDisposer = NULL;
        s_pInstance->~HomeBtnProhibition();
        s_pInstance = NULL;
    }
}

// 0x002E32F0
void HomeBtnProhibition::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_HomeLayout, true);
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_CameraLayout, false);
}

// 0x002E3320
void HomeBtnProhibition::UpdateNotices()
{
    if (m_Flags == 0) {
        return;
    }
    if (m_Flags & FLAG_HOME_IN) {
        if (m_HomeInAnim.IsDone()) {
            m_HomeLayout.UnbindAnimation(&m_HomeInAnim, m_HomeLayout.FindGroup("G_inout"), false);
            m_HomeTimer = SHOW_FRAMES;
            m_Flags = (m_Flags ^ FLAG_HOME_IN) | FLAG_HOME_SHOWN;
        } else {
            m_HomeInAnim.IncreaseFrame();
        }
    } else if (m_Flags & FLAG_HOME_SHOWN) {
        if (--m_HomeTimer == 0) {
            m_Flags = (m_Flags ^ FLAG_HOME_SHOWN) | FLAG_HOME_OUT;
            m_HomeLayout.BindAnimation(&m_HomeOutAnim, m_HomeLayout.FindGroup("G_inout"), false);
            m_HomeOutAnim.SetFrame(0.0f);
            m_HomeLayout.Animate();
        }
    } else if (m_Flags & FLAG_HOME_OUT) {
        if (m_HomeOutAnim.IsDone()) {
            m_HomeLayout.UnbindAnimation(&m_HomeOutAnim, m_HomeLayout.FindGroup("G_inout"), false);
            m_IsHomeVisible = false;
            m_Flags ^= FLAG_HOME_OUT;
        } else {
            m_HomeOutAnim.IncreaseFrame();
        }
    }
    if (m_Flags & FLAG_CAMERA_IN) {
        if (m_CameraInAnim.IsDone()) {
            m_CameraLayout.UnbindAnimation(&m_CameraInAnim, m_CameraLayout.FindGroup("G_inout"), false);
            m_CameraTimer = SHOW_FRAMES;
            m_Flags = (m_Flags ^ FLAG_CAMERA_IN) | FLAG_CAMERA_SHOWN;
        } else {
            m_CameraInAnim.IncreaseFrame();
        }
    } else if (m_Flags & FLAG_CAMERA_SHOWN) {
        if (--m_CameraTimer == 0) {
            m_Flags = (m_Flags ^ FLAG_CAMERA_SHOWN) | FLAG_CAMERA_OUT;
            m_CameraLayout.BindAnimation(&m_CameraOutAnim, m_CameraLayout.FindGroup("G_inout"), false);
            m_CameraOutAnim.SetFrame(0.0f);
            m_CameraLayout.Animate();
        }
    } else if (m_Flags & FLAG_CAMERA_OUT) {
        if (m_CameraOutAnim.IsDone()) {
            m_CameraLayout.UnbindAnimation(&m_CameraOutAnim, m_CameraLayout.FindGroup("G_inout"), false);
            m_IsCameraVisible = false;
            m_Flags ^= FLAG_CAMERA_OUT;
        } else {
            m_CameraOutAnim.IncreaseFrame();
        }
    }
}

// 0x002E35D4
void HomeBtnProhibition::Initialize()
{
    m_HomeArcReader.LoadArc("Layout/common/ng_home.arc", ARC_ALIGNMENT);
    m_CameraArcReader.LoadArc("Layout/camera/cmr_shutter.arc", ARC_ALIGNMENT);
    m_CameraLayout.SetArcResAccReader(&m_CameraArcReader);
    m_HomeLayout.SetArcResAccReader(&m_HomeArcReader);
    m_HomeLayout.Build("ng_home.bclyt", NULL, CMD_CACHE_SIZE);
    m_CameraLayout.Build("cmr_ng.bclyt", NULL, CMD_CACHE_SIZE);
    m_HomeLayout.SetLayer(HOME_LAYER);
    m_CameraLayout.SetLayer(CAMERA_LAYER);
    m_HomeInAnim.Initialize("ng_home_in.bclan", &m_HomeArcReader);
    m_HomeOutAnim.Initialize("ng_home_out.bclan", &m_HomeArcReader);
    m_CameraInAnim.Initialize("cmr_ng_in.bclan", &m_CameraArcReader);
    m_CameraOutAnim.Initialize("cmr_ng_out.bclan", &m_CameraArcReader);
    // (both notices start at frame 0 of their in-animation: out of the screen)
    m_HomeLayout.BindAnimation(&m_HomeInAnim, m_HomeLayout.FindGroup("G_inout"), false);
    m_HomeInAnim.SetFrame(0.0f);
    m_HomeLayout.Animate();
    m_HomeLayout.UnbindAnimation(&m_HomeInAnim, m_HomeLayout.FindGroup("G_inout"), false);
    m_CameraLayout.BindAnimation(&m_CameraInAnim, m_CameraLayout.FindGroup("G_inout"), false);
    m_CameraInAnim.SetFrame(0.0f);
    m_CameraLayout.Animate();
    m_CameraLayout.UnbindAnimation(&m_CameraInAnim, m_CameraLayout.FindGroup("G_inout"), false);
    m_Flags = 0;
}

// 0x002E3838
void HomeBtnProhibition::Calc()
{
    UpdateNotices();
    m_HomeLayout.Animate();
    m_CameraLayout.Animate();
}

// 0x002E38B4 slot 0x00
// 0x002E385C slot 0x04 (deleting dtor)
HomeBtnProhibition::~HomeBtnProhibition()
{
    // (only the members are destroyed)
}
