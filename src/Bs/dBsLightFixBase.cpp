#include "Bs/dBsLightFixBase.h"
#include "Bs/dBsLightExtern.h"
#include "Bs/dBsLightMgr.h"
#include "nw/ut/ut_FloatColor.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"

// 0x0095057C
const char* BsLightFixBase::s_Name = "固定ライト";
// 0x0084836C
const BsLightFixParamData BsLightFixBase::s_DefaultParam = {
    {0, 0}, 255, 0, {0.5f, 0.4f, 0.3f, 1.0f}, {0.375f, 0.3f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f, 1.0f}, 0, 0, {0, 0, 0, 0},
};

namespace {
// a color of the parameters for the g3d light (a copy)
inline nw::ut::FloatColor ToFloatColor(const BsLightColor& color)
{
    return nw::ut::FloatColor(color.r, color.g, color.b, color.a);
}
} // namespace

// the direction of the parameters (name is ours; inline)
inline void BsLightFixBase::SetupDirection()
{
    m_Direction = nn::math::VEC3(0.0f, -1.0f, 0.0f);
    ssys::ma::RotateX(&m_Direction, math::Angle16::Make(static_cast<u16>(m_Param.rotationX)));
    ssys::ma::RotateY(&m_Direction, math::Angle16::Make(static_cast<u16>(m_Param.rotationY)));
    ssys::ma::NormalizeIfPossible(&m_Direction);
    m_Light.SetDirection(m_Direction);
}

// 0x00256850 (name is ours)
void BsLightFixBase::ApplyValue()
{
    if (m_SceneIndex == 0) {
        env::SetShadowAlpha(m_Param.value);
    }
}

// 0x00256868 (name is ours)
void BsLightFixBase::ApplyParam()
{
    m_Light.SetDiffuse(ToFloatColor(m_Param.diffuse));
    m_Light.SetSpecular0(ToFloatColor(m_Param.specular));
    m_Light.SetSpecular1(ToFloatColor(m_Param.specular));
    m_Light.SetAmbient(ToFloatColor(m_Param.ambient));
    SetupDirection();
    ApplyValue();
}

// 0x00256948 (name is ours)
oml::framework::Result BsLightFixBase::Draw()
{
    BsLightBase::Draw();
    if (IsEnabled() && BsLightMgr::GetInstance()->RegisterFragmentLight(&m_Light)) {
        m_Light.AddToScene(m_SceneIndex);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00256994 (name is ours)
oml::framework::Result BsLightFixBase::Initialize()
{
    BsLightBase::Initialize();
    if (!m_Light.Initialize(NULL)) {
        return oml::framework::RESULT_FAIL;
    }
    SetupDirection();
    m_Light.SetDiffuse(ToFloatColor(m_Param.diffuse));
    m_Light.SetSpecular0(ToFloatColor(m_Param.specular));
    m_Light.SetSpecular1(ToFloatColor(m_Param.specular));
    m_Light.SetAmbient(ToFloatColor(m_Param.ambient));
    ApplyValue();
    // the light sets: the second light of the fish room only the first set
    if (stage::GetLightKind(stage::GetCurrent()) != stage::LIGHT_KIND_MUSEUM_FISH) {
        m_Light.m_Index = 11;
    } else {
        m_Light.m_Index = m_Arg == 1 ? 1 : 10;
    }
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00256ACC (name is ours)
oml::framework::Result BsLightFixBase::Calc()
{
    BsLightBase::Calc();
    ApplyParam();
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00256AF8 (name is ours)
const char* BsLightFixBase::GetName()
{
    return s_Name;
}

// 0x00256B08 (name is ours)
oml::framework::Result BsLightFixBase::Finalize()
{
    m_Light.Finalize();
    BsLightBase::Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00256B28 (name is ours)
void BsLightFixBase::SetEnabled(bool isEnabled)
{
    m_Light.GetResLight().ptr()->isLightEnabled = isEnabled;
}

// 0x00719264 (name is ours)
bool BsLightFixBase::IsEnabled()
{
    return m_Light.GetResLight().ptr()->isLightEnabled;
}

// 0x00256B44 (name is ours)
BsLightFixBase::BsLightFixBase()
    : m_Unknown1C(0), m_Unknown1E(0), m_Unknown1F(0), m_Unknown50(0), m_Unknown52(0), m_Unknown54(0), m_Unknown58(true),
      m_Unknown59(false), m_Param(s_DefaultParam)
{
}

// 0x00256BF0
// 0x00256BCC (deleting dtor)
BsLightFixBase::~BsLightFixBase()
{
    // (only the members are destroyed)
}
