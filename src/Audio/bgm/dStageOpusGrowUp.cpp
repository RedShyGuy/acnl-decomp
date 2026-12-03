#include "Audio/bgm/dStageOpusGrowUp.h"
#include "weather/weather_Api.h"
#include "Audio/bgm/dBgmMgr.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sound/sound_Extern.h"
#include "time/time_Api.h"

// 0x0058713C
void audio::bgm::StageOpusGrowUp::Setup(stage::Name)
{
    if (static_cast<u32>(time::GetCurrentDate()->hour - 6) < 12) {
        u8 current = weather::GetCurrentWeather();
        if (current != weather::WEATHER_RAIN && current != weather::WEATHER_HEAVY_RAIN) {
            m_HasBirds = 1;
        }
    }
    s_ClockState.isShop = 0;
}

// 0x00587180
void audio::bgm::StageOpusGrowUp::Update()
{
    if (m_HasBirds) {
        SoundMgr::SSetHeldSoundPan(SE_ENV_MORNING_BIRD, 0.0f);
    }
}

// 0x005871A8
// 0x005871A4 (deleting dtor)
audio::bgm::StageOpusGrowUp::~StageOpusGrowUp()
{
    // empty (in the original too)
}
