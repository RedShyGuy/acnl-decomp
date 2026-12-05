#include "Bs/dBsLightHemiSphereFixDemo.h"
#include "Bs/dBsLightExtern.h"
#include "Bs/dBsLightMgr.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"
#include "stage/stage_Api.h"

// 0x00950594
const char* BsLightHemiSphereFixDemo::s_Name = "半球ライト（固定ライトデモありステージ用）";
// 0x00950598
BsLightHemiSphereFixDemo* BsLightHemiSphereFixDemo::s_pInstance;
// 0x008484F8
const BsLightHemiSphereParam BsLightHemiSphereFixDemo::s_DemoDefaultParam = {
    0, 0, 0, {0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f, 1.0f}, 0.5f, {0.0f, 1.0f, 0.0f}, 0,
};

// 0x003364A8 (name is ours)
BsLightHemiSphereFixDemo* BsLightHemiSphereFixDemo::GetInstance()
{
    return s_pInstance;
}

// 0x003364B8 (name is ours)
void BsLightHemiSphereFixDemo::FadeOut(s32 frames)
{
    if (frames <= 0) {
        m_FadeSpeed = -1.0f;
    } else {
        m_FadeSpeed = -1.0f / static_cast<f32>(frames);
    }
}

// 0x003364E0 (name is ours)
void BsLightHemiSphereFixDemo::FadeIn(s32 frames, s32 swingFrames)
{
    if (frames <= 0) {
        m_FadeSpeed = 1.0f;
    } else {
        m_FadeSpeed = 1.0f / static_cast<f32>(frames);
    }
    m_FadeRate = 0.0f;
    if (swingFrames <= 0) {
        m_SwingSpeed = 1.0f;
    } else {
        m_SwingSpeed = 1.0f / static_cast<f32>(swingFrames);
    }
    m_SwingPhase = 0.0f;
}

// 0x00336534 (name is ours)
void BsLightHemiSphereFixDemo::ApplyAmiiboCameraLight()
{
    LerpLightParam(&m_Param, &m_From, &m_Params[GetAmiiboCameraLight()], 1.0f);
}

// 0x00336564 (name is ours)
oml::framework::Result BsLightHemiSphereFixDemo::Initialize()
{
    s_pInstance = this;
    m_FadeRate = 0.0f;
    m_FadeSpeed = 0.0f;
    m_SwingPhase = 0.0f;
    m_SwingSpeed = 0.0f;
    m_IsAmiiboApplied = false;
    m_Param = s_DemoDefaultParam;
    if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        for (s32 i = 1; i < 3; i++) {
            sead::FixedSafeString<256> path;
            sead::StringFormatter formatter(&path);
            formatter.append("Light/%s_demo%d.bltph")
                .append(BsLightMgr::GetLightFileName(stage::NAME_CURRENT))
                .appendValue(i)
                .flush();
            LoadLightParam(&m_Params[i], path);
        }
    } else {
        sead::FixedSafeString<256> path;
        sead::StringFormatter formatter(&path);
        formatter.append("Light/%s_demo.bltph").append(BsLightMgr::GetLightFileName(stage::NAME_CURRENT)).flush();
        LoadLightParam(&m_Params[0], path);
    }
    if (stage::GetCurrent() == stage::NAME_RESET_MONITORING_CENTER) {
        sead::FixedSafeString<256> path;
        sead::StringFormatter formatter(&path);
        formatter.append("Light/%s_demo2.bltph").append(BsLightMgr::GetLightFileName(stage::NAME_CURRENT)).flush();
        LoadLightParam(&m_Params[1], path);
    }
    oml::framework::Result result = BsLightHemiSphereFix::Initialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    m_From = m_Param;
    if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        m_Params[0] = m_Param;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00336908 (name is ours)
oml::framework::Result BsLightHemiSphereFixDemo::Calc()
{
    if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        if (!m_IsAmiiboApplied) {
            m_IsAmiiboApplied = true;
            LerpLightParam(&m_Param, &m_From, &m_Params[GetAmiiboCameraLight()], 1.0f);
        }
    } else {
        f32 rate = m_FadeRate + m_FadeSpeed;
        m_FadeRate = rate;
        if (rate > 1.0f) {
            rate = 1.0f;
        } else if (!(0.0f < rate)) {
            rate = 0.0f;
        }
        m_FadeRate = rate;
        if (stage::GetCurrent() == stage::NAME_RESET_MONITORING_CENTER && m_FadeRate > 0.0f) {
            f32 phase = m_SwingPhase + m_SwingSpeed;
            m_SwingPhase = phase;
            if (phase > 2.0f) {
                phase -= 2.0f;
                m_SwingPhase = phase;
            }
            if (phase >= 1.0f) {
                phase = 2.0f - phase;
            }
            BsLightHemiSphereParam swing;
            LerpLightParam(&swing, &m_Params[0], &m_Params[1], phase);
            LerpLightParam(&m_Param, &m_From, &swing, m_FadeRate);
        } else {
            LerpLightParam(&m_Param, &m_From, &m_Params[0], m_FadeRate);
        }
    }
    return BsLightHemiSphereFix::Calc();
}

// 0x00336A5C (name is ours)
const char* BsLightHemiSphereFixDemo::GetName()
{
    return s_Name;
}

// 0x00336A6C (name is ours)
oml::framework::Result BsLightHemiSphereFixDemo::Finalize()
{
    s_pInstance = NULL;
    return BsLightHemiSphereBase::Finalize();
}

// 0x00336AA4
// 0x00336A80 (deleting dtor)
BsLightHemiSphereFixDemo::~BsLightHemiSphereFixDemo()
{
    // (only the members are destroyed)
}

// 0x007F28F8
template oml::framework::Process* oml::framework::Process::Create<BsLightHemiSphereFixDemo>();
