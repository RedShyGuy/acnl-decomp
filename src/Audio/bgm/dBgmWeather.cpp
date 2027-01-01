#include "Audio/bgm/dBgmMgr.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "Sound/dSoundMgr.h"
#include "time/time_Api.h"
#include "weather/weather_Api.h"

// The weather of the music (a file of its own: its globals have a block of their own).

namespace audio {
namespace bgm {

// the tables of dBgmConstants.cpp
extern const u8 s_WeatherStatesFromDry[7];
extern const u8 s_WeatherStates[7];

// 0x0094F498
BgmWeather s_BgmWeather;
// the date of the last weather check
// 0x0098B068
nn::fnd::DateTimeParameters s_WeatherDate;

} // namespace bgm
} // namespace audio

// 0x0058D480
void audio::bgm::StartWeather()
{
    s_WeatherDate = *time::GetCurrentDate();
    u8 current = weather::GetCurrentWeather();
    s_BgmWeather.weather = current;
    s_BgmWeather.state = s_WeatherStates[current];
    SoundMgr::SSetRainState(s_BgmWeather.state);
    s_BgmWeather.isActive = 1;
}

// 0x0058D4C8
void audio::bgm::RefreshWeather()
{
    s_BgmWeather.isActive = 1;
    u8 current = weather::GetCurrentWeather();
    if (s_BgmWeather.weather == current) {
        return;
    }
    s_BgmWeather.weather = current;
    s_WeatherDate = *time::GetCurrentDate();
    s_BgmWeather.state = s_WeatherStates[s_BgmWeather.weather];
    SoundMgr::SSetRainState(s_BgmWeather.state);
}

// 0x0058D524
void audio::bgm::StopWeather()
{
    s_BgmWeather.isActive = 0;
}

// 0x0058D538
void audio::bgm::UpdateWeather()
{
    if (!s_BgmWeather.isActive) {
        return;
    }
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    if (date.hour == s_WeatherDate.hour && date.day == s_WeatherDate.day && date.month == s_WeatherDate.month &&
        date.year == s_WeatherDate.year) {
        return;
    }
    u8 current = weather::GetCurrentWeather();
    if (current != s_BgmWeather.weather) {
        const u8* states = s_BgmWeather.weather < weather::WEATHER_RAIN ? s_WeatherStatesFromDry : s_WeatherStates;
        s_BgmWeather.state = states[current];
        s_BgmWeather.weather = current;
        SoundMgr::SSetRainState(s_BgmWeather.state);
    }
    s_WeatherDate = date;
}
