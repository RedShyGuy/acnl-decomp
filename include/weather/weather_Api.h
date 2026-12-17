#pragma once

#include "decomp.h"
#include "nn/fnd/fnd_DateTime.h"
#include "sead/seadColor4f.h"

class BsStrcMgr;

// The weather of the game (all names are ours; the content after animalcrossingwiki.de/acnl/wetter and Nookipedia).
//
// Each day has one of 52 patterns (Pattern): 24 hourly weathers (Weather) from 6:00 on. The town keeps the patterns of
// today and tomorrow in the save data (SvTownWeather, made once a day by ChoosePattern: random by the town ID and the date,
// weighted by the part of the year; events and the first days get PATTERN_EVENT_DAY). The island (stage::KIND_KOTOBUKI)
// takes one of three patterns by the day, the tours a pattern of the tour. In the snowfall season (column
// SEASON_COLUMN_SNOWFALL of the season table) rain becomes snow. A weather can be forced (s_ForcedWeather), e.g. during
// the demos of the boat ride.
//
// The sky events: the meteor shower (pattern 0, 19:00 to 4:00), the rainbow (patterns 19..23 for an hour in the
// afternoon, sometimes double), the aurora (on clear nights while snow covers the ground) and the cumulus clouds (some
// days of August in the town, always on the tours).
namespace weather {
// the weather of an hour
enum Weather : u8
{
    WEATHER_CLEAR = 0,
    WEATHER_LIGHT_CLOUDS = 1,
    WEATHER_CLOUDY = 2,
    WEATHER_RAIN = 3,
    WEATHER_HEAVY_RAIN = 4,
    WEATHER_SNOW = 5,       // WEATHER_RAIN in the snowfall season
    WEATHER_HEAVY_SNOW = 6, // WEATHER_HEAVY_RAIN in the snowfall season
    WEATHER_NUM = 7,
    WEATHER_NONE = 7, // s_ForcedWeather: nothing forced
};

// the weather of a day as the forecast (and the television) shows it: the weather of the day or of its first and second
// half (the TV files tv_program_<kind>: f fine, c cloudy, r rain, s snow)
enum Forecast : u8
{
    FORECAST_FINE = 0,        // ff
    FORECAST_CLOUDY = 1,      // cc
    FORECAST_RAIN = 2,        // rr
    FORECAST_FINE_CLOUDY = 3, // fc
    FORECAST_CLOUDY_FINE = 4, // cf
    FORECAST_FINE_RAIN = 5,   // fr
    FORECAST_CLOUDY_RAIN = 6, // cr
    FORECAST_RAIN_CLOUDY = 7, // rc
    FORECAST_SNOW = 8,        // ss: FORECAST_RAIN in the snowfall season
    FORECAST_CLOUDY_SNOW = 9, // cs: FORECAST_CLOUDY_RAIN in the snowfall season
    FORECAST_SNOW_CLOUDY = 10, // sc: FORECAST_RAIN_CLOUDY in the snowfall season
};

// the daily patterns (only the ones the code names; the others are plain indices)
enum Pattern : u8
{
    PATTERN_METEOR_SHOWER = 0,   // the night with the meteor shower
    PATTERN_AURORA_FIRST = 1,    // 1..4 and PATTERN_WINTER_SOLSTICE: the aurora can appear (GetAuroraStartTime)
    PATTERN_AURORA_LAST = 4,
    PATTERN_EVENT_DAY = 4,       // clear: events, the first days of the town, half of the Toy Days
    PATTERN_CUMULUS_LAST = 4,    // 0..4: cumulus clouds can appear (GetCumulusHour)
    PATTERN_RAINBOW_FIRST = 19,  // 19..23: a rainbow after the rain (GetRainbowHour)
    PATTERN_RAINBOW_LAST = 23,
    PATTERN_TOY_DAY = 28,        // the other half of the Toy Days (snow in the evening)
    PATTERN_SUMMER_SOLSTICE = 50, // the days of the summer solstice and the winter solstice (event::EVENT_ID_*_SOLSTICE)
    PATTERN_WINTER_SOLSTICE = 51,
    PATTERN_NUM = 52, // also: no pattern (SvTownWeather::Clear)
};
// the hours of a pattern from this hour on
const s32 PATTERN_HOUR_NUM = 24;
const s32 PATTERN_FIRST_HOUR = 6;

// a sky event of the current day (GetAuroraState, GetMeteorShowerState, GetRainbowState)
enum SkyEventState
{
    SKY_EVENT_BEFORE = 0,
    SKY_EVENT_ACTIVE = 1,
    SKY_EVENT_AFTER = 2,
    SKY_EVENT_NONE = 3, // no such event today
};

// the forced weather (WEATHER_NONE: none)
extern u8 s_ForcedWeather;
// the hourly weathers of the patterns (pointers into a table of 52 x 24)
extern const u8* s_Patterns[PATTERN_NUM];

// the snowfall season (column SEASON_COLUMN_SNOWFALL of the season table is 1; never on the island; ARMCC inlines it in
// this file)
bool IsSnowfallSeason(); // 0x00630944

// the weather of the current hour / of an hour (WEATHER_CLEAR on the train and the import/update stages; the forced
// weather; rain becomes snow in the snowfall season)
Weather GetCurrentWeather(); // 0x0062FB14
Weather GetWeather(const nn::fnd::DateTimeParameters& date); // 0x0062FB24
// the weather of an SvTime value of the town (time::ToParameters)
Weather GetWeatherAt(s64 time); // 0x0062FE04
// the weather of the next / previous hour
Weather GetNextHourWeather(); // 0x0062FEC8
Weather GetPrevHourWeather(); // 0x0062FF00
// the weather of the island (no snow, no stage checks) of a date / an SvTime value
Weather GetIslandWeather(const nn::fnd::DateTimeParameters& date); // 0x0062FF38
Weather GetIslandWeatherAt(s64 time); // 0x0062FF90

// the patterns of the town are made for the new day (SvTownWeather::Update)
void UpdateTownWeather(); // 0x0062FC40
// the same, but not while the save memory is locked, the clock is frozen (time::IsFrozen, time::IsFlagBit3) or a weather is
// forced (ScStage every frame)
void UpdateTownWeatherIfAllowed(); // 0x006311CC
// the current weather is forced (the modules EventDemo and Station; not on the boat back from the island in a random match)
void FreezeWeather(); // 0x0062FC5C
bool IsWeatherForced(); // 0x0062FCF0
void ClearForcedWeather(); // 0x0062FD0C

// values of the weather for the environment (0x001E7xxx: the value of this hour and the next are blended; names after the
// tables because the meaning of the fields of the environment is unknown; WEATHER_NUM or more counts as WEATHER_CLEAR)
f32 GetValue896180(Weather weather); // 0x0062FC9C 1.3, 1.2, 1, ... (field +0x74)
f32 GetValue896148(Weather weather); // 0x0062FCB8 0, 1, ... (field +0x70)
f32 GetValue896110(Weather weather); // 0x0062FCD4 always 0.5 (field +0x68)
f32 GetValue89612C(Weather weather); // 0x00630000 0, 0.2, 0.4, 1, ... (field +0x6C)
f32 GetValue8960F4(Weather weather); // 0x00630114 1, 1, 1, 2, 1.5, 2, 1.5 (field +0x64)
f32 GetValue8960BC(Weather weather); // 0x00630654 0, 0.0001, 0.0005, ... (field +0x5C)
f32 GetValue8960D8(Weather weather); // 0x00630670 0, 0.0005, 0.0008, 0.0008, 0.001, ... (field +0x60)
f32 GetValue896164(Weather weather); // 0x00630C20 1, 0.4, 0.1, 0, ...
// colors of the weather for the environment (blended into 0x009B3978 + 0x160 / 0x170 / 0x180)
const sead::Color4f& GetColor89619C(Weather weather); // 0x00630288
const sead::Color4f& GetColor89620C(Weather weather); // 0x006302A0
const sead::Color4f& GetColor89627C(Weather weather); // 0x006302B8

// the aurora: its strength now (0..1: 5 minutes to appear, 5 minutes to go after an hour), its start (true even without an
// aurora today: then the start is not set), whether today has one, its state
f32 GetAuroraIntensity(); // 0x0062FD20
bool GetAuroraStartTime(s8* hour, s8* minute); // 0x006302D0
bool IsAuroraDay(); // 0x00630510
SkyEventState GetAuroraState(); // 0x00630E3C

// the rainbow: its strength now (15 minutes to appear, 45 minutes to go), double, its hour (-1: none), whether today has
// one, its state
f32 GetRainbowIntensity(); // 0x0063001C
bool IsDoubleRainbow(); // 0x0063009C
s32 GetRainbowHour(); // 0x00630744
bool IsRainbowDay(); // 0x006308AC
SkyEventState GetRainbowState(); // 0x00631068

// the meteor shower: whether today has one, its state
bool IsMeteorShowerDay(); // 0x00630854
SkyEventState GetMeteorShowerState(); // 0x00630F84

// the cumulus clouds: their strength now (like the rainbow), their hour today (-1: none; 12 on the tours), whether today has
// them, the hour of a date (in the town only in August; -1 or 9..14)
f32 GetCumulusIntensity(); // 0x0063068C
s8 GetCumulusHour(); // 0x00630CC0
bool HasCumulusToday(); // 0x00630DCC
s32 CalcCumulusHour(const nn::fnd::DateTimeParameters& date, bool isIsland); // 0x006310F4

// the forecast of a date / today / tomorrow
Forecast GetForecast(const nn::fnd::DateTimeParameters& date); // 0x00630130
Forecast GetTodayForecast(); // 0x00630428
Forecast GetTomorrowForecast(); // 0x00630B28

// the seasons: snow covers the ground in a season part / on a date / now (column SEASON_COLUMN_GROUND is
// SEASON_GROUND_SNOW; hobj takes the textures of season09 then) / now for a manager (the parameter is not used: hobj
// passes BsStrcMgr::s_pInstance); fallen leaves (column SEASON_COLUMN_GROUND 5..7; two copies); cherry blossoms
// (column SEASON_COLUMN_BLOSSOM is 1); the cherry petals fly (April 7 to 10)
bool IsSnowCoverSeasonPart(u8 part); // 0x00630200
bool IsSnowCoverDate(const nn::fnd::DateTimeParameters& date); // 0x00630244
// (the test of the initiative LetItSnowman: a nop in front of IsSnowCoverDate, townSlot is not used; name is ours)
bool IsSnowCoverDateEntry(const nn::fnd::DateTimeParameters* date, u8 townSlot); // 0x00630240
bool IsSnowCoverSeason(); // 0x0063061C
bool IsSnowCoverSeason(const BsStrcMgr* mgr); // 0x00630618
bool IsLeafCoverSeason(); // 0x006305DC
bool IsCherryBlossomSeason(); // 0x00630AF4
bool IsCherryPetalDay(); // 0x00630C3C

// the pattern of a date: on the island GetIslandPattern, else GetTownPattern
u8 GetPattern(const nn::fnd::DateTimeParameters& date); // 0x00630978
// the pattern of today
u8 GetTodayPattern(); // 0x0063070C
// the town: the saved pattern of today or tomorrow, else ChoosePattern (in the dream suite always today's)
u8 GetTownPattern(const nn::fnd::DateTimeParameters& date); // 0x006309AC
// the island: the pattern of the tour, else one of three by the day (the day changes at 6:00)
u8 GetIslandPattern(const nn::fnd::DateTimeParameters& date); // 0x00630A64
// the pattern of a date in the town (random by the date and the town ID)
u8 ChoosePattern(const nn::fnd::DateTimeParameters& date); // 0x003187BC

// the effects of the weather (paper, cherry petals, snow) restart their particles (the module Outdoor)
void RestartWeatherEffects(); // 0x0063122C
// (empty; only reached through the branch island 0x00304FB8, which nothing calls)
void Func6311C8(); // 0x006311C8

} // namespace weather
