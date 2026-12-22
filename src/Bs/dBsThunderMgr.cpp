#include "Bs/dBsThunderMgr.h"
#include "Bs/dBsLightExtern.h"
#include "Bs/dBsThunderMgrHioNode.h"
#include "sead/seadRandom.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "stage/stage_Api.h"
#include "time/time_Api.h"
#include "weather/weather_Api.h"
#include "weather/weather_MinuteSeed.h"
#include <string.h>

// 0x00951708 (name is ours)
BsThunderMgr* BsThunderMgr::s_pInstance = NULL;
// 0x0095170C (name is ours)
s32 BsThunderMgr::s_IntervalMin = 3;
// 0x00951710 (name is ours)
s32 BsThunderMgr::s_IntervalMax = 10;

namespace {
// 0x00951714
BsThunderMgrHioNode s_ThunderMgrHioNode;
} // namespace

// the node
// 0x00797210 (static initializer)

namespace {
// the stages without thunder (kinds without a name yet)
const stage::Kind KIND_NO_THUNDER_A = static_cast<stage::Kind>(1 << 11);
const stage::Kind KIND_NO_THUNDER_B = static_cast<stage::Kind>(1 << 21);
// the flash of the light (env::StartFlash)
const s32 FLASH_KIND = 1;
const s32 FLASH_FRAMES = 10;
const s32 FLASH_STRENGTH = 100;
} // namespace

// 0x001FECD4 (name is ours)
void BsThunderMgr::ChooseThunderSeconds()
{
    std::memset(m_IsThunderSecond, 0, sizeof(m_IsThunderSecond));
    if (weather::GetCurrentWeather() == weather::WEATHER_HEAVY_RAIN) {
        sead::Random random;
        random.init(weather::GetMinuteSeed());
        s32 wait = 0;
        for (s32 i = 0; i < SECONDS_PER_MINUTE; i++) {
            m_IsThunderSecond[i] = false;
            if (wait > 0) {
                wait--;
            } else {
                m_IsThunderSecond[i] = true;
                wait = random.getU32(s_IntervalMax - s_IntervalMin) + s_IntervalMin;
            }
        }
    }
    m_Date = *time::GetCurrentDate();
}

// 0x001FEDF0 (name is ours)
oml::framework::Result BsThunderMgr::Draw()
{
    return Base::Draw();
}

// 0x001FEDF4 (name is ours)
oml::framework::Result BsThunderMgr::Initialize()
{
    if (stage::IsKind(KIND_NO_THUNDER_A, stage::GetCurrent()) || stage::IsKind(KIND_NO_THUNDER_B, stage::GetCurrent())) {
        return oml::framework::RESULT_FAIL;
    }
    const oml::framework::Result result = Base::Initialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (s_pInstance != NULL) {
        return oml::framework::RESULT_FAIL;
    }
    s_pInstance = this;
    ChooseThunderSeconds();
    return result;
}

// 0x001FEE70 (name is ours)
oml::framework::Result BsThunderMgr::Calc()
{
    if (!time::IsFrozen()) {
        if (m_Date.hour != time::GetCurrentDate()->hour || m_Date.minute != time::GetCurrentDate()->minute) {
            ChooseThunderSeconds();
        }
        const s8 second = time::GetCurrentDate()->second;
        if (m_IsThunderRequested) {
            m_IsThunderSecond[second] = true;
            m_IsThunderRequested = false;
        }
        if (m_IsThunderSecond[second]) {
            m_IsThunderSecond[second] = false;
            env::StartFlash(FLASH_KIND, 0, FLASH_FRAMES, FLASH_STRENGTH);
            if (SoundMgr::SIsRainAudible()) {
                SoundMgr::PlaySound(stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) ? SE_ENV_THUNDER_OUTDOOR
                                                                                             : SE_ENV_THUNDER_INDOOR,
                                    0.0f);
            }
        }
    }
    return Base::Calc();
}

// 0x001FEF5C (name is ours)
oml::framework::Result BsThunderMgr::Finalize()
{
    if (s_pInstance == NULL) {
        return oml::framework::RESULT_SUCCESS;
    }
    s_pInstance = NULL;
    return Base::Finalize();
}

// 0x001FEF84 (name is ours)
BsThunderMgr::BsThunderMgr() : m_Unknown5C(0), m_IsThunderRequested(false)
{
}

// 0x001FEFB8 slot 0x00
// 0x001FEFA8 (deleting dtor)
BsThunderMgr::~BsThunderMgr()
{
    // empty (in the original too)
}
