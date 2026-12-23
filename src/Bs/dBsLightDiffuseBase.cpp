#include "Bs/dBsLightDiffuseBase.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsLightExtern.h"
#include "Bs/dBsLightMgr.h"
#include "Camera/dCameraBase.h"
#include "Human/human_Extern.h"
#include "nw/ut/ut_FloatColor.h"
#include "ssys/ma/ma_Math.h"
#include "time/time_Api.h"

// 0x00848240
const s16 BsLightDiffuseBase::s_RotationYA[4] = {-12000, -12000, -7868, -12000};
// 0x00848248
const s16 BsLightDiffuseBase::s_RotationYB[4] = {-2000, -12000, -7868, -12000};
// 0x00848250
const BsLightFixParamData BsLightDiffuseBase::s_DefaultParam = {
    {0, 0}, 255, 0, {1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, 0x8000, 0, {0, 0, 0, 0},
};

namespace {

// a color of the parameters for the g3d light (a copy)
inline nw::ut::FloatColor ToFloatColor(const BsLightColor& color)
{
    return nw::ut::FloatColor(color.r, color.g, color.b, color.a);
}

// the value of table for the time of the day, blended between the four values at 0, 6, 12 and 18 o'clock
inline s16 GetRotationOfTime(const s16* table)
{
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    s32 index = now->hour / 6;
    s32 next = (index + 1) % 4;
    s32 seconds = ((now->hour - index * 6) * 60 + now->minute) * 60 + now->second;
    s32 from = table[index];
    s32 to = table[next];
    return static_cast<s16>(static_cast<f32>(from) + static_cast<f32>(to - from) * (static_cast<f32>(seconds) * (1.0f / 21600.0f)));
}

} // namespace

// 0x002D7194 (name is ours)
void BsLightDiffuseBase::UpdateDirection()
{
    s16 rotationX = m_Param.rotationX;
    if (BsCamera::s_pInstance != NULL) {
        rotationX += Func52E760(&BsCamera::s_pInstance->m_pCamera->m_Target);
    }
    // a turn a day
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    s32 seconds = (now->hour * 60 + now->minute) * 60 + now->second;
    s16 angle = static_cast<s16>(static_cast<s32>(static_cast<f32>(seconds) * (1.0f / 86400.0f) * 65536.0f));
    nn::math::VEC3 direction = m_Direction;
    ssys::ma::RotateX(&direction, math::Angle16::Make(static_cast<u16>(m_Param.rotationY)));
    ssys::ma::RotateY(&direction, math::Angle16::Make(static_cast<u16>(angle)));
    ssys::ma::RotateX(&direction, math::Angle16::Make(static_cast<u16>(rotationX)));
    ssys::ma::NormalizeIfPossible(&direction);
    m_Light.SetDirection(direction);
}

// 0x002D728C (name is ours)
void BsLightDiffuseBase::vf_0x54()
{
    // empty (in the original too)
}

// 0x002D7290 (name is ours)
void BsLightDiffuseBase::UpdateRotationYA()
{
    m_Param.rotationY = GetRotationOfTime(s_RotationYA);
}

// 0x002D7344 (name is ours)
void BsLightDiffuseBase::UpdateRotationYB()
{
    m_Param.rotationY = GetRotationOfTime(s_RotationYB);
}

// 0x002D73F8 (name is ours)
void BsLightDiffuseBase::SetLightEnabled(bool isEnabled)
{
    m_Light.GetResLight().ptr()->isLightEnabled = isEnabled;
}

// 0x002D7414 (name is ours)
oml::framework::Result BsLightDiffuseBase::Draw()
{
    BsLightBase::Draw();
    if (IsLightEnabled() && BsLightMgr::GetInstance()->RegisterFragmentLight(&m_Light)) {
        m_Light.AddToScene(m_SceneIndex);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002D7460 (name is ours)
oml::framework::Result BsLightDiffuseBase::Initialize()
{
    BsLightBase::Initialize();
    m_Light.Initialize(NULL);
    m_Param.rotationX = 0x8000;
    m_Param.rotationY = 0xEAAB;
    m_Direction = nn::math::VEC3(0.0f, 1.0f, 0.0f);
    ssys::ma::NormalizeIfPossible(&m_Direction);
    m_Light.SetDirection(m_Direction);
    UpdateRotation();
    UpdateColors();
    vf_0x54();
    UpdateDirection();
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002D750C (name is ours)
oml::framework::Result BsLightDiffuseBase::Calc()
{
    if (env::IsPaused() && m_IsCalculated) {
        return oml::framework::RESULT_SUCCESS;
    }
    m_IsCalculated = true;
    BsLightBase::Calc();
    vf_0x54();
    UpdateRotation();
    UpdateColors();
    UpdateDirection();
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002D758C (name is ours)
oml::framework::Result BsLightDiffuseBase::Finalize()
{
    m_Light.Finalize();
    BsLightBase::Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002D75AC (name is ours)
void BsLightDiffuseBase::SetColors(const BsLightColor& diffuse, const BsLightColor& specular, const BsLightColor& ambient)
{
    m_Param.diffuse = diffuse;
    m_Param.specular = specular;
    m_Param.ambient = ambient;
    m_Light.SetDiffuse(ToFloatColor(m_Param.diffuse));
    m_Light.SetSpecular0(ToFloatColor(m_Param.specular));
    m_Light.SetSpecular1(ToFloatColor(m_Param.specular));
    m_Light.SetAmbient(ToFloatColor(m_Param.ambient));
}

// 0x002D7678 (name is ours)
void BsLightDiffuseBase::SetEnabled(bool isEnabled)
{
    SetLightEnabled(isEnabled);
}

// 0x002D7684 (name is ours)
BsLightDiffuseBase::BsLightDiffuseBase()
    : m_Unknown28(0), m_Unknown2A(0), m_Unknown2B(0), m_Unknown5C(0), m_Unknown5E(0), m_Unknown60(0), m_Unknown64(0),
      m_Unknown68(false), m_Unknown69(false), m_Unknown6A(true), m_Unknown6B(false), m_Param(s_DefaultParam),
      m_IsCalculated(false)
{
}

// 0x002D7744
// 0x002D7720 (deleting dtor)
BsLightDiffuseBase::~BsLightDiffuseBase()
{
    // (only the members are destroyed)
}

// 0x007210D4 (name is ours)
bool BsLightDiffuseBase::IsLightEnabled()
{
    return m_Light.GetResLight().ptr()->isLightEnabled;
}

// 0x007210F4 (name is ours)
bool BsLightDiffuseBase::IsEnabled()
{
    return IsLightEnabled();
}
