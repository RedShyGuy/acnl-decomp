#include "Bs/dBsLightPointBase.h"
#include "Bs/dBsLightExtern.h"
#include "Bs/dBsLightMgr.h"
#include "Other/dHeapInit.h"
#include "Other/dWorldCurve.h"
#include "sead/seadExpHeap.h"
#include "nw/ut/ut_FloatColor.h"
#include "stage/stage_Api.h"

// 0x009506A0
const char* BsLightPointBase::s_FileName = "Environment/PointLight.bcres";
// 0x009506A4
BsLightPointBase* BsLightPointBase::s_pInstance;
// 0x009506A8
f32 BsLightPointBase::s_GrowSpeed = 10.0f;
// 0x009506AC
f32 BsLightPointBase::s_ShrinkSpeed = 10.0f;
// 0x009506B0
f32 BsLightPointBase::s_FortuneFlickerSpeed = 3.05f;
// 0x009506B4
f32 BsLightPointBase::s_FortuneFlickerHeight = 21.8f;
// 0x009506B8
f32 BsLightPointBase::s_CampFlickerSpeed = 2.5f;
// 0x009506BC
f32 BsLightPointBase::s_CampFlickerHeight = 30.0f;
// 0x009506C0
f32 BsLightPointBase::s_FirePitFlickerSpeed = 3.0f;
// 0x009506C4
f32 BsLightPointBase::s_FirePitFlickerHeight = 30.0f;

namespace {

// a color of the parameters for the g3d light (a copy)
inline nw::ut::FloatColor ToFloatColor(const BsLightColor& color)
{
    return nw::ut::FloatColor(color.r, color.g, color.b, color.a);
}

// the next end of the distance attenuation: it grows to end, then goes up by speed to end + height and starts again at
// end; the result is a triangle wave between end and end + height / 2
DECOMP_ALWAYS_INLINE f32 Flicker(f32* current, f32 end, f32 speed, f32 height)
{
    *current += *current < end ? BsLightPointBase::s_GrowSpeed : speed;
    if (*current >= end + height) {
        *current = end;
    }
    if (end + height * 0.5f > *current) {
        return *current;
    }
    return height + end * 2.0f - *current;
}

} // namespace

// 0x002ADF84 (name is ours)
void BsLightPointBase::ApplyParam()
{
    m_Light.SetDiffuse(ToFloatColor(m_Param.diffuse));
    m_Light.SetSpecular0(ToFloatColor(m_Param.specular));
    m_Light.SetSpecular1(ToFloatColor(m_Param.specular));
    m_Light.SetAmbient(ToFloatColor(m_Param.ambient));
    nn::math::VEC3 position(m_Param.position.x, m_Param.position.y, m_Param.position.z);
    if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        GetWorldCurvePosition(&position, position);
    } else {
        GetWorldCurvePositionFromCamera(&position, position);
    }
    m_Position = position;
    m_Light.SetPosition(m_Position);
    m_Light.SetDistanceAttenuationStart(m_Param.distanceAttenuationStart);
    m_Light.SetDistanceAttenuationEnd(m_Param.distanceAttenuationEnd);
    m_Light.m_Index = m_Param.lightSets;
}

// 0x002AE078 (name is ours)
oml::framework::Result BsLightPointBase::Draw()
{
    BsLightBase::Draw();
    // (IsEnabled twice, as in the original)
    if (IsEnabled() && IsEnabled() && BsLightMgr::GetInstance()->RegisterFragmentLight(&m_Light)) {
        m_Light.AddToScene(m_SceneIndex);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AE0DC (name is ours)
oml::framework::Result BsLightPointBase::Initialize()
{
    s_pInstance = this;
    BsLightBase::Initialize();
    if (!m_Allocator.CreateExpHeap(0x2800, HeapInit::s_pStageHeap, sead::SafeStringBase<char>("BsLightPointBase"),
                                   sead::Heap::HEAP_DIRECTION_FORWARD, false)) {
        return oml::framework::RESULT_FAIL;
    }
    if (!m_Light.Load(sead::SafeStringBase<char>(s_FileName), &m_Allocator)) {
        return oml::framework::RESULT_FAIL;
    }
    m_Light.Initialize(&m_Allocator);
    m_HioParam = m_Param;
    m_AttenuationEnd = m_Param.distanceAttenuationEnd;
    m_IsOn = true;
    ApplyParam();
    m_Light.m_Index = m_Param.lightSets;
    m_Allocator.Adjust();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AE1D8 (name is ours)
oml::framework::Result BsLightPointBase::Calc()
{
    BsLightBase::Calc();
    ApplyParam();
    if (m_IsOn) {
        const f32 end = m_Param.distanceAttenuationEnd;
        if (stage::GetCurrent() == stage::NAME_FORTUNE || stage::GetCurrent() == stage::NAME_FORTUNE_TENT) {
            m_Light.SetDistanceAttenuationEnd(Flicker(&m_AttenuationEnd, end, s_FortuneFlickerSpeed, s_FortuneFlickerHeight));
        } else if (stage::GetCurrent() == stage::NAME_CAMP_NPC) {
            m_Light.SetDistanceAttenuationEnd(Flicker(&m_AttenuationEnd, end, s_CampFlickerSpeed, s_CampFlickerHeight));
        } else if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
            f32 factor = Func6CCB3C();
            m_Light.SetDistanceAttenuationEnd(
                Flicker(&m_AttenuationEnd, end, s_FirePitFlickerSpeed, s_FirePitFlickerHeight) * factor);
        } else {
            f32 value = m_AttenuationEnd + s_GrowSpeed;
            m_AttenuationEnd = value;
            if (value > end) {
                value = end;
            }
            m_AttenuationEnd = value;
            m_Light.SetDistanceAttenuationEnd(value);
        }
    } else {
        f32 value = m_AttenuationEnd - s_ShrinkSpeed;
        m_AttenuationEnd = value;
        if (!(value > 0.0f)) {
            value = 0.0f;
        }
        m_AttenuationEnd = value;
        m_Light.SetDistanceAttenuationEnd(value);
    }
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AE414 (name is ours)
oml::framework::Result BsLightPointBase::Finalize()
{
    m_Light.Finalize();
    BsLightBase::Finalize();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AE444 (name is ours)
void BsLightPointBase::SetEnabled(bool isEnabled)
{
    m_Light.GetResLight().ptr()->isLightEnabled = isEnabled;
}

// 0x002AE48C
// 0x002AE460 (deleting dtor)
BsLightPointBase::~BsLightPointBase()
{
    // (only the members are destroyed)
}

// 0x0071D8E4 (name is ours)
bool BsLightPointBase::IsEnabled()
{
    return m_Light.GetResLight().ptr()->isLightEnabled;
}
