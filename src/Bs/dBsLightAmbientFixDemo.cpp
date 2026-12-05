#include "Bs/dBsLightAmbientFixDemo.h"
#include "Bs/dBsLightExtern.h"
#include "Bs/dBsLightMgr.h"
#include "nw/ut/ut_FloatColor.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"
#include "stage/stage_Api.h"

// 0x0095056C
const char* BsLightAmbientFixDemo::s_Name = "アンビエントライト（固定ライトデモありステージ用）";
// 0x00950570
BsLightAmbientFixDemo* BsLightAmbientFixDemo::s_pInstance;
// 0x00848228
const BsLightAmbientParam BsLightAmbientFixDemo::s_DemoDefaultParam = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 1.0f}, {0, 0, 0, 0}};

// 0x003253B8 (name is ours)
BsLightAmbientFixDemo* BsLightAmbientFixDemo::GetInstance()
{
    return s_pInstance;
}

// 0x003253C8 (name is ours)
void BsLightAmbientFixDemo::FadeOut(s32 frames)
{
    if (frames <= 0) {
        m_FadeSpeed = -1.0f;
    } else {
        m_FadeSpeed = -1.0f / static_cast<f32>(frames);
    }
}

// 0x003253F0 (name is ours)
void BsLightAmbientFixDemo::FadeIn(s32 frames, s32 swingFrames)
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

// 0x00325444 (name is ours)
void BsLightAmbientFixDemo::ApplyAmiiboCameraLight()
{
    LerpLightParam(&m_Param, &m_From, &m_Params[GetAmiiboCameraLight()], 1.0f);
}

// 0x00325474 (name is ours)
oml::framework::Result BsLightAmbientFixDemo::Initialize()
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
            formatter.append("Light/%s_demo%d.bltpa")
                .append(BsLightMgr::GetLightFileName(stage::NAME_CURRENT))
                .appendValue(i)
                .flush();
            LoadLightParam(&m_Params[i], path);
        }
    } else {
        sead::FixedSafeString<256> path;
        sead::StringFormatter formatter(&path);
        formatter.append("Light/%s_demo.bltpa").append(BsLightMgr::GetLightFileName(stage::NAME_CURRENT)).flush();
        LoadLightParam(&m_Params[0], path);
    }
    if (stage::GetCurrent() == stage::NAME_RESET_MONITORING_CENTER) {
        sead::FixedSafeString<256> path;
        sead::StringFormatter formatter(&path);
        formatter.append("Light/%s_demo2.bltpa").append(BsLightMgr::GetLightFileName(stage::NAME_CURRENT)).flush();
        LoadLightParam(&m_Params[1], path);
    }
    oml::framework::Result result = BsLightAmbientFix::Initialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    m_From = m_Param;
    if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        m_Params[0] = m_Param;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00325740 (name is ours)
oml::framework::Result BsLightAmbientFixDemo::Calc()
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
            BsLightAmbientParam swing;
            LerpLightParam(&swing, &m_Params[0], &m_Params[1], phase);
            LerpLightParam(&m_Param, &m_From, &swing, m_FadeRate);
        } else {
            LerpLightParam(&m_Param, &m_From, &m_Params[0], m_FadeRate);
        }
        nw::ut::FloatColor color(m_Param.color.r, m_Param.color.g, m_Param.color.b, m_Param.color.a);
        m_Light.SetColor(color);
    }
    return BsLightAmbientFix::Calc();
}

// 0x003258AC (name is ours)
const char* BsLightAmbientFixDemo::GetName()
{
    return s_Name;
}

// 0x003258BC (name is ours)
oml::framework::Result BsLightAmbientFixDemo::Finalize()
{
    s_pInstance = NULL;
    BsLightAmbientFix::Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00325900
// 0x003258DC (deleting dtor)
BsLightAmbientFixDemo::~BsLightAmbientFixDemo()
{
    // (only the members are destroyed)
}

// 0x007F221C
template oml::framework::Process* oml::framework::Process::Create<BsLightAmbientFixDemo>();
