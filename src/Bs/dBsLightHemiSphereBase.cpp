#include "Bs/dBsLightHemiSphereBase.h"
#include "Bs/dBsLightMgr.h"
#include "nw/ut/ut_FloatColor.h"

// 0x00325A30 (name is ours)
oml::framework::Result BsLightHemiSphereBase::Draw()
{
    BsLightBase::Draw();
    if (IsEnabled() && BsLightMgr::GetInstance()->RegisterHemiSphereLight(&m_Light)) {
        m_Light.AddToScene(m_SceneIndex);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00325A84 (name is ours)
oml::framework::Result BsLightHemiSphereBase::Initialize()
{
    BsLightBase::Initialize();
    m_SkyColor = m_Param.skyColor.ToColor4f();
    m_GroundColor = m_Param.groundColor.ToColor4f();
    m_LerpFactor = m_Param.lerpFactor;
    m_Light.Initialize(NULL);
    ApplyDirection();
    m_Light.SetGroundColor(reinterpret_cast<const nw::ut::FloatColor&>(m_GroundColor));
    m_Light.SetSkyColor(reinterpret_cast<const nw::ut::FloatColor&>(m_SkyColor));
    m_Light.SetLerpFactor(m_LerpFactor);
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00325B28 (name is ours)
oml::framework::Result BsLightHemiSphereBase::Calc()
{
    BsLightBase::Calc();
    ApplyParam();
    ApplyDirection();
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00325B64 (name is ours)
oml::framework::Result BsLightHemiSphereBase::Finalize()
{
    m_Light.Finalize();
    BsLightBase::Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00325B84 (name is ours)
void BsLightHemiSphereBase::SetEnabled(bool isEnabled)
{
    m_Light.m_ResLight.ptr()->isLightEnabled = isEnabled;
}

// 0x00325BA0 (name is ours)
BsLightHemiSphereBase::BsLightHemiSphereBase() : m_Unknown54(true), m_Unknown55(false)
{
    m_Param._unk0 = 0;
    m_Param._unk2 = 0;
    m_Param._unk3 = 0;
    m_Param.lerpFactor = 0.5f;
    m_Param._unk34 = 0;
}

// 0x00325C70
// 0x00325C4C (deleting dtor)
BsLightHemiSphereBase::~BsLightHemiSphereBase()
{
    // (only the members are destroyed)
}

// 0x004EF0D8 (name is ours)
void BsLightHemiSphereBase::ApplyParam()
{
    m_GroundColor = m_Param.groundColor.ToColor4f();
    m_SkyColor = m_Param.skyColor.ToColor4f();
    m_LerpFactor = m_Param.lerpFactor;
    m_Light.SetGroundColor(reinterpret_cast<const nw::ut::FloatColor&>(m_GroundColor));
    m_Light.SetSkyColor(reinterpret_cast<const nw::ut::FloatColor&>(m_SkyColor));
    m_Light.SetLerpFactor(m_LerpFactor);
}

// 0x0072584C (name is ours)
bool BsLightHemiSphereBase::IsEnabled()
{
    return m_Light.m_ResLight.ptr()->isLightEnabled;
}
