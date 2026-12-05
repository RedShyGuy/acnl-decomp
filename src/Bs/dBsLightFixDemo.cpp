#include "Bs/dBsLightFixDemo.h"
#include "Bs/dBsLightExtern.h"
#include "Bs/dBsLightMgr.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"
#include "stage/stage_Api.h"

// 0x00950580
const char* BsLightFixDemo::s_Name = "フラグメントライト（固定ライトデモありステージ用）";
// 0x00950584
BsLightFixDemo* BsLightFixDemo::s_pInstance;

// 0x00256C10 (name is ours)
BsLightFixDemo* BsLightFixDemo::GetInstance()
{
    return s_pInstance;
}

// 0x00256C20 (name is ours)
void BsLightFixDemo::FadeOut(s32 frames)
{
    if (frames <= 0) {
        m_FadeSpeed = -1.0f;
    } else {
        m_FadeSpeed = -1.0f / static_cast<f32>(frames);
    }
}

// 0x00256C48 (name is ours)
void BsLightFixDemo::FadeIn(s32 frames, s32 swingFrames)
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

// 0x00256C9C (name is ours)
void BsLightFixDemo::ApplyAmiiboCameraLight()
{
    LerpLightParam(&m_Param, &m_From, &m_Params[GetAmiiboCameraLight()], 1.0f);
    m_Param.rotationX = m_Params[GetAmiiboCameraLight()].rotationX;
    m_Param.rotationY = m_Params[GetAmiiboCameraLight()].rotationY;
}

// 0x00256D10 (name is ours)
oml::framework::Result BsLightFixDemo::Initialize()
{
    s_pInstance = this;
    m_FadeRate = 0.0f;
    m_FadeSpeed = 0.0f;
    m_SwingPhase = 0.0f;
    m_SwingSpeed = 0.0f;
    m_IsAmiiboApplied = false;
    if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        for (s32 i = 1; i < 3; i++) {
            sead::FixedSafeString<256> path;
            sead::StringFormatter formatter(&path);
            formatter.append("Light/%s_demo%d.bltpf")
                .append(BsLightMgr::GetLightFileName(stage::NAME_CURRENT))
                .appendValue(i)
                .flush();
            LoadLightParam(&m_Params[i], path);
        }
    } else {
        sead::FixedSafeString<256> path;
        sead::StringFormatter formatter(&path);
        formatter.append("Light/%s_demo.bltpf").append(BsLightMgr::GetLightFileName(stage::NAME_CURRENT)).flush();
        LoadLightParam(&m_Params[0], path);
    }
    if (stage::GetCurrent() == stage::NAME_RESET_MONITORING_CENTER) {
        sead::FixedSafeString<256> path;
        sead::StringFormatter formatter(&path);
        formatter.append("Light/%s_demo2.bltpf").append(BsLightMgr::GetLightFileName(stage::NAME_CURRENT)).flush();
        LoadLightParam(&m_Params[1], path);
    }
    oml::framework::Result result = BsLightFixParam::Initialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    m_From = m_Param;
    if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        m_Params[0] = m_Param;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00257080 (name is ours)
oml::framework::Result BsLightFixDemo::Calc()
{
    if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        if (!m_IsAmiiboApplied) {
            m_IsAmiiboApplied = true;
            ApplyAmiiboCameraLight();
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
            BsLightFixParamData swing;
            LerpLightParam(&swing, &m_Params[0], &m_Params[1], phase);
            LerpLightParam(&m_Param, &m_From, &swing, m_FadeRate);
        } else {
            LerpLightParam(&m_Param, &m_From, &m_Params[0], m_FadeRate);
        }
    }
    return BsLightFixBase::Calc();
}

// 0x00257204 (name is ours)
const char* BsLightFixDemo::GetName()
{
    return s_Name;
}

// 0x00257214 (name is ours)
oml::framework::Result BsLightFixDemo::Finalize()
{
    s_pInstance = NULL;
    BsLightFixBase::Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00257258
// 0x00257234 (deleting dtor)
BsLightFixDemo::~BsLightFixDemo()
{
    // (only the members are destroyed)
}

// 0x007EEA40
template oml::framework::Process* oml::framework::Process::Create<BsLightFixDemo>();
